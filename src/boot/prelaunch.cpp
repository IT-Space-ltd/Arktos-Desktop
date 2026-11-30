#if defined(Q_OS_WIN)
#include <windows.h>
#endif

#include "prelaunch.h"

#include "adblock/adblockresourcehandler.h"
#include "adblock/adblockschemeaccesshandler.h"
#include "browserapplication.h"
#include "browserpaths.h"
#include "browserprofile.h"
#include "utils/crashreporter.h"
#include "downloadworker.h"
#include "pdfworker.h"
#include "profilemenuactions.h"
#include "sandbox/sandboxmanager.h"
#include "network/schemeaccesshandler.h"
#include "startupprofile.h"

#include <QCoreApplication>
#include <QFileInfo>
#include <QGuiApplication>
#include <QSettings>
#if defined(Q_OS_WIN)
#include <stdio.h>
#endif

namespace boot {

int prelaunch(int argc, char **argv)
{
#if defined(Q_OS_WIN)
// CA12/W6: a Release build links /SUBSYSTEM:WINDOWS — the
// --*-smoke legs, --help and --version all report on stdout, so a
// console-flagged invocation reattaches to the parent console
// (the smoke run still creates no window of its own; allocation
// is the fallback for a console-less launch).
for (int i = 1; i < argc; ++i) {
    const QByteArray arg(argv[i]);
    if ((arg.startsWith("--") && arg.endsWith("-smoke"))
            || arg == "--help" || arg == "--version") {
        if (AttachConsole(ATTACH_PARENT_PROCESS)
                || AllocConsole()) {
            // The GUI-subsystem CRT starts with null std handles —
            // rebind them or qInfo/qWarning still write nowhere.
            freopen("CONIN$", "r", stdin);
            freopen("CONOUT$", "w", stdout);
            freopen("CONOUT$", "w", stderr);
        }
        break;
    }
}
#endif

// SAND01: a browsing launch re-execs itself inside the filesystem
// sandbox before anything else happens.  Dev/utility runs (any
// --flag except --tor) pass through unwrapped so the harnesses keep
// their deterministic environments; --no-sandbox,
// ARKTOS_NO_SANDBOX=1 and the sandbox/enabled settings key are the
// escape hatches, and a missing backend degrades to a warning.
SandboxManager::maybeReexec(argc, argv);

#ifdef ARKTOS_RUSTDL
// SAND02: `arktos --download-worker` is the confined download
// subprocess RustDownloadEngine spawns under bwrap.  It never
// builds the GUI app or touches the profile — dispatch before
// anything global exists.  (maybeReexec already passed: a
// non-browsing flag never re-wraps, and a wrapped worker carries
// ARKTOS_SANDBOXED so it is idempotent either way.)
for (int i = 1; i < argc; ++i) {
    if (qstrcmp(argv[i], "--download-worker") == 0)
        return downloadWorkerMain();
}
#endif

// PDF02: `arktos --pdf-worker` is the confined rasterization
// subprocess PdfDocumentClient spawns under bwrap — same
// early-dispatch discipline as --download-worker: no GUI app, no
// profile, just the stdio protocol in pdfworker.h.
for (int i = 1; i < argc; ++i) {
    if (qstrcmp(argv[i], "--pdf-worker") == 0)
        return pdfWorkerMain();
}

// PERF03: --profile-startup / ARKTOS_PROFILE_STARTUP=1 timeline —
// marks print "profile-startup: <ms> <stage>" on stderr.
StartupProfile::start();


// Custom URL schemes must be registered before the application
// exists: arktos-file:// directory listings (MIG04), abp:subscribe
// adblock links (MIG09), arktos-resource:// bundled $redirect= stubs
// (ADB01).  Apart from this constraint Qt6 WebEngineWidgets needs
// no explicit initialize() call — QtWebEngineQuick::initialize()
// is for the Quick module only; the engine spins up lazily with
// the first page.
SchemeAccessHandler::registerUrlSchemes();
AdBlockSchemeAccessHandler::registerUrlScheme();
AdBlockResourceHandler::registerUrlScheme();
// --profile-startup enables the startup timeline instrumentation;
// scanned pre-constructor because the constructor itself is timed.
for (int i = 1; i < argc; ++i) {
    if (QByteArray(argv[i]) == "--profile-startup") {
        StartupProfile::enable();
        break;
    }
}
// QSettings resolution needs the application identity; the
// BrowserApplication constructor sets the same values again.
QCoreApplication::setOrganizationName(QLatin1String("Arktos"));
QCoreApplication::setApplicationName(QLatin1String("Arktos"));
// CA12 (audit W1/M5): pin every plain QSettings() to the ini
// backend on ALL platforms.  NativeFormat is already ini on
// Linux, but on Windows it is the registry and on macOS the
// CFPreferences plist — while the codebase assumes ini semantics
// (browserpaths identity migration moves QSettings().fileName(),
// profile wipe removes it, importLegacyIni feeds it to the Rust
// ini parser, and neither registry nor CFPreferences honors
// QSettings::setPath, which would break smoke-store isolation).
// Must run before the first QSettings is constructed anywhere.
QSettings::setDefaultFormat(QSettings::IniFormat);
// PKG02: the desktop entry name is the Wayland app_id — the
// compositor resolves the running window's taskbar/dock icon by
// matching it against the installed .desktop files.  Unset, Qt
// falls back to applicationName ("Arktos", capital A), which
// matches neither arktos.desktop nor the reverse-DNS alias — a
// deb/rpm install on Wayland then shows the generic missing-icon
// placeholder for every window.  Pin the reverse-DNS id
// unconditionally; inside flatpak the id comes from flatpak's own
// /.flatpak-info ([Application] name=) so the engine flavors
// (com.arktos_browser.ArktosNoServo) pick up their renamed
// desktop file too.
QString desktopFileName = QLatin1String("com.arktos_browser.Arktos");
if (QFileInfo::exists(QLatin1String("/.flatpak-info"))) {
    QString flatpakAppId = QSettings(QLatin1String("/.flatpak-info"),
                                     QSettings::IniFormat)
        .value(QLatin1String("Application/name")).toString();
    if (!flatpakAppId.isEmpty())
        desktopFileName = flatpakAppId;
}
QGuiApplication::setDesktopFileName(desktopFileName);

// BRAND01: move the pre-rebrand (Arora) data/config/cache roots
// under the new Arktos identity BEFORE anything resolves a store
// path — a renamed-in-place tree is then picked up by every later
// boot step (wipe marker, layout migrations, profile factories)
// as if it had always lived there.  Same loud-failure contract:
// qCritical + migration-brand.failed, boot continues, nothing was
// deleted and the next run retries.
{
    QString brandError;
    if (!BrowserPaths::migrateLegacyIdentity(&brandError))
        qCritical() << "main:" << brandError;
}

// PROF03: a 'Delete Profile' request survives the requested
// process exit as arktos-profile-wipe.pending in the data dir.
// Apply it HERE — before the application object exists, so before
// any settings read, before the named QtWebEngine profile and
// before the first WebContents.  The wiping process is waited out
// (the marker carries its pid) so teardown writes cannot land in
// the fresh tree; then data + cache roots, the settings file and
// the marker itself are removed and the boot continues clean.
// Downloads (user files), packages and the system tor binary are
// outside those roots and never touched.
ProfileMenuActions::applyPendingProfileWipe();

// CRASH02: install the crash reporter as early as the data dir
// resolves (smoke runs land it in their isolated store).  A fatal
// signal or std::terminate now leaves marker + backtrace in
// crashreport.log and on stderr instead of a silent exit.
CrashReporter::install(BrowserPaths::globalDataFilePath(
    QLatin1String("crashreport.log")));

// MPROF01: first-boot profile layout.  Runs before the application
// object — hence before any manager resolves a store path — so the
// migration is deterministic rather than triggered lazily by the
// first dataFilePath() call.  On failure ensureDataLayout reports
// loudly (qCritical + migration-v1.failed at the data root); the
// boot continues since nothing was deleted and the next run
// retries, but a colliding payload is never silently split.
BrowserPaths::ensureDataLayout();

// VSEC02: relocate the pre-change engine store — <data root>/
// QtWebEngine/arktos[-<id>] — into the persona trees (or the
// vault's engine-hold for a sealed profile) BEFORE any named
// QWebEngineProfile exists: a profile that already opened its
// storage cannot be re-pointed.  Same loud-failure contract as
// the layout migration — qCritical + migration-v2.failed at the
// data root, boot continues, nothing was deleted unsafely.
// Idempotent: re-runs every boot until no root engine dirs
// remain, and also fires lazily from the profile factories in
// test harnesses that skip this line.
{
    QString engineError;
    if (!BrowserPaths::ensureEngineStorageLayout(&engineError))
        qCritical() << "main:" << engineError;
}
// SEC20: tor mode is normally discovered in the BrowserApplication
// constructor's argv scan — too late for applyChromiumFlags, which
// must know it to keep the DnsOverHttps feature switch unarmed for
// a tor process.  Decide it from argv here; the constructor's own
// scan sets the same flag again (idempotent).
for (int i = 1; i < argc; ++i) {
    const QByteArray arg(argv[i]);
    if (arg == "--tor" || arg == "--tor-window-smoke"
        || arg == "--tor-newtab-smoke"
        || arg == "--tor-firstsearch-smoke") {
        BrowserApplication::setTorMode(true);
        break;
    }
}


// PRIV02: the UTC-timezone normalization is process environment
// (TZ) and must be in place before ANY engine initialization —
// the BrowserApplication constructor already brings the browsing
// profile up, so this runs even earlier.
BrowserProfile::applyFingerprintEnvironment();

// PRIV01 + TELEM01: the Chromium switches — WebRTC IP handling,
// DoH auto-upgrade, and the background-traffic kill-list — are
// appended to QTWEBENGINE_CHROMIUM_FLAGS, which the engine latches
// when its context first spins up.  The application constructor
// already builds the browsing profile, so this must run before it.
BrowserProfile::applyChromiumFlags();
    return -1;
}

} // namespace boot
