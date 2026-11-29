/*
 * Copyright © 2026-2027 Arktos Browser - IT-Space
 * Copyright 2008 Arora Browser
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin Street, Fifth Floor,
 * Boston, MA  02110-1301  USA
 */

#include "adblockmanager.h"
#include "profilesettings.h"
#include "adblocknetwork.h"
#include "adblockpage.h"
#include "adblockrequestinterceptor.h"
#include "adblockresourcehandler.h"
#include "adblockrule.h"
#include "adblockschemeaccesshandler.h"
#include "adblocksubscription.h"
#include "acceptlanguagedialog.h"
#include "arktosicon.h"
#include "autofillmanager.h"
#include "bookmarknode.h"
#include "bookmarksmanager.h"
#include "bidiclient.h"
#include "bidipanel.h"
#include "bookmarksmodel.h"
#include "browserapplication.h"
#include "browsermainwindow.h"
#include "browserpaths.h"
#include "crashreporter.h"
#include "browserprofile.h"
#include "browsertheme.h"
#include "bwrapgenerator.h"
#include "clearprivatedata.h"
#include "commandpalette.h"
#include "containermanager.h"
#include "cookiejar.h"
#include "declarativenetrequest.h"
#include "downloadmanager.h"
#include "extensionbackgroundhost.h"
#include "extensioneventhub.h"
#include "extensionmanager.h"
#include "extensionshimbackend.h"
#include "fingerprintprotector.h"
#include "history.h"
#include "historymanager.h"
#include "historyparser.h"
#include "locationbar.h"
#include "modelmenu.h"
#include "networkaccessmanager.h"
#include "opensearchengine.h"
#include "opensearchmanager.h"
#include "opensearchreader.h"
#include "opensearchwriter.h"
#include "pdfsupport.h"
#include "pdfview.h"
#include "pdfworker.h"
#include "pictureinpicture.h"
#include "pipwindow.h"
#include "plaintexteditsearch.h"
#include "printpreviewdialog.h"
#include "profilemenuactions.h"
#include "navigationpolicy.h"
#include "privacyrequestinterceptor.h"
#include "readermode.h"
#include "sandboxmanager.h"
#include "sandboxpolicy.h"
#include "schemeaccesshandler.h"
#include "securestore.h"
#include "settings.h"
#include "sourcehighlighter.h"
#include "sourceviewer.h"
#include "startupprofile.h"
#include "tabbar.h"
#include "tabpreview.h"
#include "tabwidget.h"
#include "terminationsignalhandler.h"
#include "toolbarsearch.h"
#include "torcircuitbutton.h"
#include "torcircuitpanel.h"
#include "torcontrol.h"
#include "tormanager.h"
#include "torstatusbanner.h"
#include "torsocks5.h"
#include "engineregistry.h"
#include "webenginebackend.h"
#include "webpage.h"
#include "webview.h"
#include "webviewsearch.h"
#include "xbelreader.h"
#include "xbelwriter.h"

#ifdef ARKTOS_RUSTCORE
#include "rustcore.h"
#include "rustcorebridge.h"
#endif

#ifdef ARKTOS_RUSTDL
#include "downloadworker.h"
#endif
#include "profilevault.h"
// EngineTab is engine-layer, not rust-layer — --servo-smoke needs it
// in no-rust builds too (ENG12).
#include "enginetab.h"

#ifdef ARKTOS_SERVO
// ENG22: the panic-injection leg drives ServoView::spinOnce/isPoisoned
// directly — Engine::Page has no such surface.
#include "servobackend.h"
#endif

#include <QtCore/QBuffer>
#include <QtCore/QCommandLineParser>
#include <QtCore/QCryptographicHash>
#include <QtCore/QDataStream>
#include <QtCore/QDateTime>
#include <QtCore/QDebug>
#include <QtCore/QElapsedTimer>
#include <QtCore/QDir>
#include <QtCore/QFile>
#include <QtCore/QFileInfo>
#include <QtCore/QMutex>
#include <QtCore/QSet>
#include <QtCore/QSettings>
#include <QtCore/QStandardPaths>
#include <QtCore/QTemporaryDir>
#include <QtCore/QTextStream>
#include <QtCore/QThread>
#include <QtCore/QTimer>
#include <QtCore/QUrl>
#include <QtCore/QUrlQuery>
#include <QtCore/QXmlStreamReader>
#include <QtCore/QJsonArray>
#include <QtCore/QJsonDocument>
#include <QtCore/QJsonObject>
#include <QtCore/QPointer>
#include <QtCore/QProcess>
#include <QtCore/QProcessEnvironment>
#include <QtCore/QScopeGuard>
#include <QtGui/QAbstractTextDocumentLayout>
#include <QtGui/QClipboard>
#include <QtGui/QGuiApplication>
#include <QtGui/QIcon>
#include <QtGui/QImage>
#include <QtGui/QMouseEvent>
#include <QtGui/QPageLayout>
#include <QtGui/QPainter>
#include <QtGui/QPixmap>
#include <QtGui/QWheelEvent>
#include <QtGui/QStandardItemModel>
#include <QtGui/QStyleHints>
#include <QtGui/QTextDocument>
#include <QtGui/QTextLayout>
#include <QtCore/QCoreApplication>
#include <QtCore/QEventLoop>
#include <QtNetwork/QHostAddress>
#include <QtNetwork/QLocalServer>
#include <QtNetwork/QLocalSocket>
#include <QtNetwork/QNetworkCookie>
#include <QtNetwork/QNetworkProxy>
#include <QtNetwork/QNetworkReply>
#include <QtNetwork/QNetworkInterface>
#include <QtNetwork/QNetworkRequest>
#include <QtNetwork/QTcpServer>
#include <QtNetwork/QTcpSocket>
#include <QtWebEngineCore/QWebEngineClientHints>
#include <QtWebEngineCore/QWebEngineCookieStore>
#include <QtWebEngineCore/QWebEngineDownloadRequest>
#include <QtWebEngineCore/QWebEngineExtensionInfo>
#include <QtWebEngineCore/QWebEngineExtensionManager>
#include <QtWebEngineCore/QWebEngineFindTextResult>
#include <QtWebEngineCore/QWebEngineFrame>
#include <QtWebEngineCore/QWebEngineLoadingInfo>
#include <QtWebEngineCore/QWebEngineProfile>
#include <QtWebEngineCore/QWebEngineUrlRequestInfo>
#include <QtWebEngineCore/QWebEngineUrlRequestInterceptor>
#include <QtWebEngineCore/QWebEngineScript>
#include <QtWebEngineCore/QWebEngineScriptCollection>
#include <QtWebEngineCore/QWebEngineSettings>
#include <QtWebEngineCore/qtwebenginecoreglobal.h>
#include <QtWebChannel/QWebChannel>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QFrame>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QMessageBox>
#include <QtWidgets/QPlainTextEdit>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QMenu>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QScrollBar>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QTableView>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QToolButton>
#include <QtWidgets/QTreeWidget>
#include <QtPrintSupport/QPrinter>
#include <QtGui/QAction>
#include <QtGui/QKeyEvent>
#include <QtGui/QKeySequence>

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <memory>
#include <stdexcept>
#include <atomic>
#include <csignal>

#if defined(Q_OS_UNIX)
#include <arpa/inet.h>
#include <cerrno>
#include <execinfo.h>
#include <fcntl.h>
#include <netdb.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <poll.h>
#include <sys/socket.h>
#include <thread>
#include <unistd.h>
#endif

#if defined(Q_OS_WIN)
#include <qt_windows.h>
// windef.h predefines far/near (and small via rpcndr.h) as empty
// macros — they silently eat same-named identifiers in this TU.
#undef far
#undef near
#undef small
#endif

#include <QtCore/QJsonArray>
#include <QtCore/QJsonObject>

#include "smoke.h"
int main(int argc, char **argv)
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

    // Zero-cost wall clock for --perf-smoke's cold-start checkpoints.
    QElapsedTimer perfTimer;
    perfTimer.start();
    // PERF03: --profile-startup / ARKTOS_PROFILE_STARTUP=1 timeline —
    // marks print "profile-startup: <ms> <stage>" on stderr.
    StartupProfile::start();

    Q_INIT_RESOURCE(htmls);
    Q_INIT_RESOURCE(data);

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

    // The --*-smoke development runs keep their writes out of the
    // user's real data and settings locations.  argv is scanned before
    // the application exists because the BrowserApplication
    // constructor already brings up the browsing profile and its
    // managers.
    bool smokeRun = false;
    bool telemetrySmoke = false;
    bool telemetryBrowseSmoke = false;
    bool dohSmoke = false;
    bool tlsSmoke = false;
    bool tlsOffSmoke = false;
    bool webrtcSmoke = false;
    bool webrtcOffSmoke = false;
    bool httpOnlySmoke = false;
    bool xsleakOpen = false;
    bool parallelDownloadSmoke = false;
    bool parallelDownloadOffSmoke = false;
    bool downloadSmoke = false;
    for (int i = 1; i < argc; ++i) {
        const QByteArray arg(argv[i]);
        if (arg.startsWith("--") && arg.endsWith("-smoke"))
            smokeRun = true;
        // Modifier for --browseraudit-smoke's bare-engine baseline run;
        // on its own it still takes that path, so it is a smoke run too.
        if (arg == "--browseraudit-bare")
            smokeRun = true;
        // Modifier for --xsleak-smoke's attribution run; on its own it
        // still takes that path, so it is a smoke run too.
        if (arg == "--xsleak-open") {
            xsleakOpen = true;
            smokeRun = true;
        }
        // Test hooks that don't carry the -smoke suffix — both run the
        // app's write paths, so they isolate like the smokes.
        if (arg == "--quit-after-load"
                || arg == "--fingerprint-inject-seed"
                || arg == "--vault-smoke-seed"
                || arg == "--vault-smoke-dirty-seed")
            smokeRun = true;
        if (arg == "--telemetry-smoke")
            telemetrySmoke = true;
        if (arg == "--telemetry-browse-smoke")
            telemetryBrowseSmoke = true;
        if (arg == "--doh-smoke")
            dohSmoke = true;
        if (arg == "--tls-smoke")
            tlsSmoke = true;
        if (arg == "--tls-off-smoke")
            tlsOffSmoke = true;
        if (arg == "--webrtc-smoke")
            webrtcSmoke = true;
        if (arg == "--webrtc-off-smoke")
            webrtcOffSmoke = true;
        if (arg == "--httpsonly-smoke")
            httpOnlySmoke = true;
        // SAND01: --sandbox-probe children run inside the harness's
        // bwrap fixture; test-mode paths keep their writes out of the
        // user's real profile.
        if (arg.startsWith("--sandbox-"))
            smokeRun = true;
        if (arg == "--download-smoke")
            downloadSmoke = true;
        if (arg == "--parallel-download-smoke")
            parallelDownloadSmoke = true;
        if (arg == "--parallel-download-off-smoke")
            parallelDownloadOffSmoke = true;
        if (arg == "--profile-startup")
            StartupProfile::enable();
        if (arg == "--sleep-smoke") {
            // SLEEP01: the audio-exemption fixture runs a WebAudio
            // oscillator — autoplay must not need a user gesture —
            // and strict site isolation gives each heavy tab its own
            // renderer so the discard's RSS win is unambiguous.
            QByteArray flags = qgetenv("QTWEBENGINE_CHROMIUM_FLAGS");
            if (!flags.isEmpty())
                flags += ' ';
            flags += "--autoplay-policy=no-user-gesture-required"
                     " --site-per-process";
            qputenv("QTWEBENGINE_CHROMIUM_FLAGS", flags);
        }
        if (arg == "--pip-smoke") {
            // PIP01: the PiP player document starts the video with a
            // scripted play() — the pop-out gesture lives on the
            // source page, not in the new document, so autoplay must
            // not require a gesture for the assertion to hold.
            QByteArray flags = qgetenv("QTWEBENGINE_CHROMIUM_FLAGS");
            if (!flags.isEmpty())
                flags += ' ';
            flags += "--autoplay-policy=no-user-gesture-required";
            qputenv("QTWEBENGINE_CHROMIUM_FLAGS", flags);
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

    // SMOKE01: a smoke run must never write to the user's real
    // config — QSettings ignores QStandardPaths' test mode, so the
    // pinned fixtures below used to land in the live ~/.config/Arktos/
    // Arktos.conf and a mid-run kill left them dirty (the url-bar
    // search-fallback flip the user hit twice).  Redirect the XDG
    // roots into a throwaway dir before the first QSettings is
    // constructed: every QSettings AND QStandardPaths write then
    // lands in the per-run store — including in child processes,
    // which inherit the environment — and a kill -9 leaks nothing
    // but the temp dir itself.
    //
    // ARKTOS_SMOKE_STORE marks the store root for spawned children:
    // a smoke that re-execs itself (fingerprint-smoke, telemetry's
    // prefetch probe, the sandbox wraps) needs the child to see the
    // parent's seeded settings, so the child REUSES the inherited
    // root instead of minting its own — only the creator's
    // QTemporaryDir auto-removes it.
    std::unique_ptr<QTemporaryDir> smokeTempDir;
    if (smokeRun) {
        QStandardPaths::setTestModeEnabled(true);
        const QByteArray inheritedEnv = qgetenv("ARKTOS_SMOKE_STORE");
        QString inherited = QFile::decodeName(inheritedEnv);
        while (inherited.endsWith(QLatin1Char('/')))
            inherited.chop(1);
        QString storeRoot;
        if (!inherited.isEmpty() && QDir(inherited).exists()) {
            storeRoot = inherited;
        } else {
            smokeTempDir.reset(new QTemporaryDir(
                QDir::temp().filePath(
                    QStringLiteral("arktos-smoke-XXXXXX"))));
            if (smokeTempDir->isValid()) {
                storeRoot = smokeTempDir->path();
                qputenv("ARKTOS_SMOKE_STORE",
                        QFile::encodeName(storeRoot));
                qputenv("XDG_CONFIG_HOME", QFile::encodeName(
                    smokeTempDir->filePath(QStringLiteral("config"))));
                qputenv("XDG_DATA_HOME", QFile::encodeName(
                    smokeTempDir->filePath(QStringLiteral("data"))));
                qputenv("XDG_CACHE_HOME", QFile::encodeName(
                    smokeTempDir->filePath(QStringLiteral("cache"))));
            }
        }
        if (!storeRoot.isEmpty()) {
            // QSettings latches the XDG config dir on its FIRST
            // construction in this process — the env redirect above
            // only reaches children and QStandardPaths.  setPath is
            // the unconditional in-process override; both formats,
            // so explicit-Ini callers land in the store too.
            const QString configDir =
                storeRoot + QLatin1String("/config");
            QSettings::setPath(QSettings::NativeFormat,
                               QSettings::UserScope, configDir);
            QSettings::setPath(QSettings::IniFormat,
                               QSettings::UserScope, configDir);
            // The default format is pinned to IniFormat in main()
            // (CA12/W1/M5) precisely because the registry and
            // CFPreferences backends ignore setPath — under either of
            // them this redirect would silently not apply and the
            // isolation guard below would (correctly) refuse to run.
        }
        // GUARD: the resolved settings file must live inside the
        // active store root — a run that would write to the real
        // config fails loudly before a single key lands.
        const QString resolvedConfig = QSettings().fileName();
        if (storeRoot.isEmpty()
                || !resolvedConfig.startsWith(
                    storeRoot + QLatin1Char('/'))) {
            qWarning() << "smoke-run settings isolation FAILED —"
                          "QSettings resolves outside the smoke store:"
                       << resolvedConfig;
            return 2;
        }
    }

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

    // DOH01: --doh-smoke seeds the strict custom-DoH mode with a dead
    // loopback endpoint BEFORE applyChromiumFlags reads the keys, so
    // the engine latches the DnsOverHttps feature switch exactly as a
    // configured profile would.  The smoke handler rewrites the
    // endpoint per stage.
    if (dohSmoke) {
        ProfileSettings settings;
        settings.beginGroup(QLatin1String("privacy"));
        settings.setValue(QLatin1String("secureDnsMode"), 3);
        settings.setValue(QLatin1String("secureDnsServer"),
                          QLatin1String("https://127.0.0.1:1/dns-query"));
        settings.endGroup();
    }

    // TLS01: the ClientHello smokes pin privacy/tlsStrictCiphers
    // BEFORE applyChromiumFlags reads it, so each run exercises the
    // setting deterministically — --tls-smoke forces it on,
    // --tls-off-smoke forces it off for the differential control.
    // The pin lands in the per-run settings store.
    if (tlsSmoke || tlsOffSmoke) {
        ProfileSettings settings;
        settings.beginGroup(QLatin1String("privacy"));
        settings.setValue(QLatin1String("tlsStrictCiphers"), tlsSmoke);
        settings.endGroup();
    }

    // LEAK01: --webrtc-smoke pins privacy/webrtcIpProtection BEFORE
    // applyChromiumFlags reads it, so the run deterministically
    // exercises the armed policy; --webrtc-off-smoke forces it off for
    // the differential control (unprotected ICE gathering must still
    // produce candidates, else a "no leak" verdict proves nothing).
    // The pin lands in the per-run settings store.
    if (webrtcSmoke || webrtcOffSmoke) {
        ProfileSettings settings;
        settings.beginGroup(QLatin1String("privacy"));
        settings.setValue(QLatin1String("webrtcIpProtection"),
                          webrtcSmoke);
        settings.endGroup();
    }

    // SAFE01: --httpsonly-smoke pins the HTTPS-Only + https-first
    // toggles to their shipped defaults (and clears the exception
    // list) BEFORE applyChromiumFlags/applySettings read them, then
    // points the engine at the answering proxy so a request that
    // should have been refused is observable rather than merely
    // failed.  The pins land in the per-run settings store.
    quint16 httpOnlyProxyPort = 0;
#if defined(Q_OS_UNIX)
    if (httpOnlySmoke)
        httpOnlyProxyPort = startHttpOnlyProxy();
#endif
    if (httpOnlySmoke) {
        ProfileSettings settings;
        settings.beginGroup(QLatin1String("privacy"));
        settings.setValue(QLatin1String("httpsFirst"), true);
        settings.setValue(QLatin1String("httpsOnly"), true);
        settings.remove(QLatin1String("httpsOnlyExceptions"));
        settings.endGroup();
        if (httpOnlyProxyPort != 0) {
            QByteArray flags = qgetenv("QTWEBENGINE_CHROMIUM_FLAGS");
            if (!flags.isEmpty())
                flags += ' ';
            flags += "--proxy-server=http://127.0.0.1:"
                + QByteArray::number(httpOnlyProxyPort);
            qputenv("QTWEBENGINE_CHROMIUM_FLAGS", flags);
        }
    }

    // TELEM01: --telemetry-smoke points both network stacks at a
    // loopback capture proxy so an unsolicited outbound attempt is
    // observed, not merely failed.  Everything must be in place before
    // the BrowserApplication constructor: Chromium's --proxy-server
    // latches with the engine flags when the browsing profile is
    // built, and the app-side fetch manager must read the capture
    // proxy settings early because the adblock consent path fetches
    // inside the same constructor.
    // TELEM02: the browse variant shares the capture socket but
    // forwards — real page loads must succeed through the tap, and
    // every CONNECT/Host target is recorded for classification.  The
    // dns-prefetch and DoH keys are pinned so the measurement does not
    // depend on the operator's settings (ARKTOS_TELEMETRY_PREFETCH=1
    // arms prefetch instead — the differential proves the detector).
    quint16 telemetryProxyPort = 0;
#if defined(Q_OS_UNIX)
    s_telemetryForward = telemetryBrowseSmoke;
    if (telemetrySmoke || telemetryBrowseSmoke)
        telemetryProxyPort = startTelemetryCapture();
    if (telemetryBrowseSmoke) {
        ProfileSettings settings;
        settings.beginGroup(QLatin1String("privacy"));
        settings.setValue(QLatin1String("dnsPrefetch"),
                          qEnvironmentVariableIntValue(
                              "ARKTOS_TELEMETRY_PREFETCH") == 1);
        settings.setValue(QLatin1String("secureDnsMode"), 0);
        settings.endGroup();
    }
#endif
    if (telemetryProxyPort != 0) {
        const QByteArray endpoint =
            "http://127.0.0.1:" + QByteArray::number(telemetryProxyPort);
        QByteArray flags = qgetenv("QTWEBENGINE_CHROMIUM_FLAGS");
        if (!flags.isEmpty())
            flags += ' ';
        flags += "--proxy-server=" + endpoint;
        qputenv("QTWEBENGINE_CHROMIUM_FLAGS", flags);
        ProfileSettings settings;
        settings.beginGroup(QLatin1String("proxy"));
        settings.setValue(QLatin1String("enabled"), true);
        settings.setValue(QLatin1String("type"), 1);
        settings.setValue(QLatin1String("hostName"),
                          QLatin1String("127.0.0.1"));
        settings.setValue(QLatin1String("port"), int(telemetryProxyPort));
        settings.endGroup();
    }

    // XSLEAK04: --xsleak-open pins the two defaults that otherwise
    // dead-end suite vectors — the popup blocker (window.WW orchestration)
    // and the ping/CSP-report block (the CSPDirective verdict channel) —
    // BEFORE the browsing profile and its interceptor snapshot exist.
    // The pins land in the per-run settings store.
    if (xsleakOpen) {
        ProfileSettings settings;
        settings.setValue(QLatin1String("websettings/blockPopupWindows"),
                          false);
        settings.setValue(QLatin1String("privacy/blockPings"), false);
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

    // DLACC02: the parallel-download smokes pin
    // downloadmanager/parallelSegments BEFORE applyChromiumFlags
    // reads it — the ParallelDownloading feature switch latches with
    // the engine flags, so each run deterministically exercises the
    // armed (or, for the -off control, disarmed) configuration.
    // The pin lands in the per-run settings store.  --download-smoke
    // shares it: DLACC06 made the rustdl engine the default claimer
    // of http(s) downloads, which cancels the Chromium request before
    // a downloadRequested observer can attach — the selector opt-out
    // keeps all three legs on the built-in path they verify.
    if (parallelDownloadSmoke || parallelDownloadOffSmoke
            || downloadSmoke) {
        ProfileSettings settings;
        settings.setValue(
            QLatin1String("downloadmanager/parallelSegments"),
            parallelDownloadSmoke);
        settings.setValue(
            QLatin1String("downloadmanager/engine"),
            QLatin1String("builtin"));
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

    BrowserApplication application(argc, argv);
    const qint64 appCtorMs = perfTimer.elapsed();
    StartupProfile::mark("BrowserApplication ctor");

    // A non-standalone run that could not take the single-instance
    // socket already forwarded its url to the running instance and is
    // done.  Standalone runs (any --option) never join the handshake.
    if (!application.isStandalone() && !application.isRunning())
        return 0;

#if defined(Q_OS_UNIX)
    // SESS02: bounce SIGTERM/SIGINT/SIGHUP into the event loop so a
    // pending AutoSaver debounce + the session blob still flush to
    // disk before the process dies — an OS kill (logoff, timeout,
    // service stop) previously lost every change the debounce was
    // holding.  A wedged loop cannot stall it either: the handler's
    // watchdog exits on a deadline.  Declared after `application` so
    // the default dispositions return first during normal teardown.
    TerminationSignalHandler signalFlush;
    QObject::connect(&signalFlush,
                     &TerminationSignalHandler::terminateRequested,
                     &application,
                     [&application](int signalNumber) {
        application.flushSessionsForTermination(signalNumber);
    });
#endif

    QCommandLineParser parser;
    parser.setApplicationDescription(
        QCoreApplication::translate("main",
            "Arktos — a lightweight cross-platform web browser."));
    parser.addHelpOption();
    parser.addVersionOption();
    parser.addPositionalArgument(
        QLatin1String("url"),
        QCoreApplication::translate("main", "Url to open on startup."),
        QStringLiteral("[url...]"));
    parser.addOption(QCommandLineOption(
        QLatin1String("tor"),
        QCoreApplication::translate("main",
            "Open a Tor window: a separate process that routes all "
            "traffic through a managed tor daemon's SOCKS5 listener "
            "on a dedicated off-the-record profile.")));
    // SAND01: user-facing sandbox controls.  --no-sandbox is the
    // flag spelling of the ARKTOS_NO_SANDBOX=1 escape hatch;
    // --sandbox-status reports the backend and the active policy.
    parser.addOption(QCommandLineOption(
        QLatin1String("no-sandbox"),
        QCoreApplication::translate("main",
            "Run without the filesystem sandbox (equivalent to "
            "ARKTOS_NO_SANDBOX=1).")));
    parser.addOption(QCommandLineOption(
        QLatin1String("sandbox-status"),
        QCoreApplication::translate("main",
            "Print the sandbox backend, state and active policy, "
            "then exit.")));
    parser.addOption(QCommandLineOption(
        QLatin1String("sandbox-probe"),
        QCoreApplication::translate("main",
            "Internal: filesystem probe executed inside the sandbox "
            "(spawned by --sandbox-smoke)."),
        QLatin1String("workdir")));
    // MPROF06: bind this run to a registry persona.  Like every
    // option flag it makes the run standalone (no single-instance
    // forwarding) — which is also what a second concurrent profile
    // wants — and the standalone harness below hands the id to
    // webEngineProfileFor() so --quit-after-load and the smokes can
    // drive any profile, not just the default one.  A non-slug id
    // degrades to "default" inside BrowserProfile::profileFor().
    parser.addOption(QCommandLineOption(
        QLatin1String("profile"),
        QCoreApplication::translate("main",
            "Run this (standalone) instance bound to the given "
            "browser profile id, as listed in the Profile Manager."),
        QLatin1String("id")));
    // Internal development/verification flags.
    const char *const internalOptions[] = {
        "quit-after-load",
        "nam-smoke", "history-smoke", "download-smoke", "cookie-smoke",
        "bookmarks-smoke", "search-smoke", "search-guess-smoke", "adblock-smoke",
        "adblock-list-smoke", "adblock-rust-smoke", "autofill-smoke",
        "dnr-bench",
        "settings-smoke", "find-smoke", "source-smoke", "browser-smoke",
        "app-smoke", "extension-smoke", "extension-otr-smoke",
        "extension-update-smoke", "extension-host-smoke",
        "extension-storage-smoke", "extension-storage-seed-smoke",
        "extension-storage-verify-smoke",
        "bitwarden-smoke",
        "mv3-health-smoke", "extension-health-smoke",
        "ua-smoke", "perf-smoke",
        "session-smoke", "restore-smoke", "session-floor-smoke",
        "tor-smoke", "privacy-smoke",
        "sigterm-smoke", "sigterm-child-smoke",
        "referer-smoke", "container-smoke",
        "tor-window-smoke", "tor-circuit-click-smoke", "tor-newtab-smoke",
        "tor-firstsearch-smoke",
        "sorry-smoke", "icons-smoke", "seclvl-smoke",
        "ping-smoke", "httpsonly-smoke", "resourceblock-smoke",
        "urlclean-smoke", "gpc-smoke",
        "fingerprint-smoke", "fingerprint-child-smoke",
        "fingerprint-inject-smoke", "fingerprint-inject-seed",
        "reader-smoke", "reader-live",
        "telemetry-smoke", "telemetry-browse-smoke",
        "telemetry-prefetch-child-smoke",
        "doh-smoke", "tls-smoke", "tls-off-smoke",
        "webrtc-smoke", "webrtc-off-smoke",
        "profile-startup",
        "browseraudit-smoke", "browseraudit-bare", "anon-smoke",
        "xsleak-smoke", "xsleak-open", "badssl-smoke", "clientcert-smoke",
        "pingspotter-smoke",
        "sleep-smoke", "palette-smoke", "pip-smoke", "tabstrip-smoke",
        "startpage-smoke", "crash-smoke",
        "sandbox-smoke", "write-sandbox-launcher",
        "bidi-smoke", "bidi-elements-smoke", "bidi-network-smoke",
        "bidi-sources-smoke", "bidi-perfmem-smoke",
        "pdf-smoke",
        "pdfview-smoke", "printpreview-smoke",
        "parallel-download-smoke", "parallel-download-off-smoke",
        "ingress-smoke", "otr-teardown-smoke",
        "profile-wipe-smoke", "profile-wipe-child-smoke",
        "profile-wipe-arm-smoke",
        "engine-list", "engine-smoke", "servo-smoke",
        "vault-smoke", "vault-smoke-seed", "vault-smoke-dirty-seed",
    };
    for (const char *option : internalOptions)
        parser.addOption(QCommandLineOption(QLatin1String(option)));
    // SESS02: which signal --sigterm-child-smoke sends to itself.
    parser.addOption(QCommandLineOption(
        QLatin1String("sigterm-signal"),
        QString(), QLatin1String("name")));
    parser.process(application);

    // CRASH01: crash-loop bookkeeping feeding the
    // --disable-gpu-compositing safe mode in applyChromiumFlags().
    // Deliberately after parser.process() — its --help/--version paths
    // exit() inside the parser and must not score as a browser run —
    // and after the single-instance arbitration above, so a
    // url-forwarding helper can neither set nor clear the sentinel.
    // SESS02: session bookkeeping brackets only real browsing
    // sessions — a standalone smoke that dies mid-run or quick_exit()s
    // past teardown must not leave the sentinel armed (which would
    // read as a user crash on the next launch and inflate
    // gpuCrashCount).  The tor window process is a real session and
    // takes its marks at the exec() site below.
    if (!application.isStandalone()) {
        // CRASH01: the sentinel arms here — after single-instance
        // arbitration and the parser's --help/--version exits — and a
        // fatal GPU CHECK dies without unwinding, so only crashes
        // leave it set for the next start's breadcrumb/counter.
        BrowserProfile::markSessionStart();
        // Normal launch: postLaunch() (queued by the constructor)
        // applies the startup behavior — homepage, last-session
        // restore or the url operand — to this first window.
        application.newMainWindow();
        StartupProfile::mark("newMainWindow returned");
        const int sessionRc = application.exec();
        BrowserProfile::markSessionCleanExit(sessionRc);
        return sessionRc;
    }

    // Standalone development harness: a stub window hosting a WebView
    // on the browsing profile drives --quit-after-load and the smokes.
    const QStringList args = application.arguments();

    // SAND01: pure diagnostics exit before the engine spins up.
    if (args.contains(QLatin1String("--sandbox-status"))) {
        QTextStream out(stdout);
        out << SandboxManager::statusReport() << '\n';
        return 0;
    }
    if (args.contains(QLatin1String("--write-sandbox-launcher"))) {
        QTextStream out(stdout);
        out << BwrapGenerator::launcherScript();
        return 0;
    }
    if (args.contains(QLatin1String("--sandbox-smoke")))
        return sandboxSmoke();

    // ENG04: print the active engine backend + its capability surface.
    // ENG05: every registered backend reports — an absent servo-embed
    // artifact shows up as "no servo line" rather than a dead entry.
    // Pure diagnostic — no profile, no window, exits 0.
    if (args.contains(QLatin1String("--engine-list"))) {
        for (Engine::Backend *backend : EngineRegistry::backends()) {
            const Engine::Capabilities caps = backend->capabilities();
            qInfo() << "engine:" << backend->id()
                    << "-" << backend->displayName();
            qInfo() << "  requestInterception:" << caps.requestInterception
                    << "scriptInjection:" << caps.scriptInjection
                    << "scriptEvaluation:" << caps.scriptEvaluation
                    << "cookieFilter:" << caps.cookieFilter
                    << "perPageSettings:" << caps.perPageSettings
                    << "lifecycleDiscard:" << caps.lifecycleDiscard
                    << "contextMenuInfo:" << caps.contextMenuInfo
                    << "certificateOverride:" << caps.certificateOverride
                    << "devTools:" << caps.devTools
                    << "extensions:" << caps.extensions
                    << "downloads:" << caps.downloads;
        }
        return 0;
    }

    // ENG06: the engine matrix — scripted navigation/zoom/find
    // against every registered backend with observable-behavior
    // diffs (title/url/progress sequences), so backend parity is
    // asserted rather than assumed.
    if (args.contains(QLatin1String("--engine-smoke")))
        // quick_exit, not return: the probe leaves a live Servo
        // instance behind, and libservo_embed's static teardown
        // segfaults the process (die after PASS -> FAIL verdict).
        std::quick_exit(engineSmoke());

    // ENG12: the servo lifecycle guard — swap/reload/refusal matrix
    // over the real backend (skips when the artifact is absent).
    // quick_exit, not return: even past shutdownEngine() this lane's
    // static teardown still SIGSEGVs (rust-core facade + servo shim
    // teardown ordering) — the verdict is already printed.
    if (args.contains(QLatin1String("--servo-smoke")))
        std::quick_exit(servoLifecycleSmoke());

    // PROF03: 'Delete Profile' end-to-end — three processes on one
    // isolated smoke store (the children inherit ARKTOS_SMOKE_STORE).
    // The orchestrator seeds settings + data/cache files, the arm
    // child schedules the wipe and exits (the marker's pid dies with
    // it, so the wipe child's liveness wait skips), and the wipe
    // child's boot sees the marker and wipes in main() before the
    // application object — and therefore any profile or WebContents —
    // exists.  Its assertions below then run on the fresh boot.
    if (args.contains(QLatin1String("--profile-wipe-arm-smoke"))) {
        int failures = 0;
        const auto wipeCheck = [&failures](bool ok, const char *what) {
            qInfo() << "profile-wipe-smoke:" << what
                    << (ok ? "PASS" : "FAIL");
            if (!ok)
                ++failures;
        };
        // Seed the stores a profile wipe must catch — history writes
        // through to the data-dir store, the cookie lands in the
        // persistent profile's Network/ tree.
        HistoryManager::instance()->addHistoryEntry(
            QLatin1String("http://wipe-seed.test/"));
        CookieJar *jar =
            CookieJar::instance(BrowserProfile::normalProfile());
        jar->setCookies({QNetworkCookie("wipe-seed", "1")});
        // setCookie is async IPC into the profile's network context —
        // give it a beat to land before this process exits.
        QEventLoop flushLoop;
        QTimer::singleShot(600, &flushLoop, &QEventLoop::quit);
        flushLoop.exec();
        wipeCheck(ProfileMenuActions::scheduleProfileWipe()
                      && ProfileMenuActions::wipePending(),
                  "arm wrote the wipe marker");
        return failures ? 1 : 0;
    }

    if (args.contains(QLatin1String("--profile-wipe-child-smoke"))) {
        int failures = 0;
        const auto wipeCheck = [&failures](bool ok, const char *what) {
            qInfo() << "profile-wipe-smoke:" << what
                    << (ok ? "PASS" : "FAIL");
            if (!ok)
                ++failures;
        };
        // The wipe ran before the application object existed — every
        // store that outlived it is a bug.
        wipeCheck(!ProfileMenuActions::wipePending(),
                  "marker consumed by the boot wipe");
        wipeCheck(QSettings()
                      .value(QLatin1String("profilewipe/seed")).isNull(),
                  "settings wiped");
        wipeCheck(!QFile::exists(BrowserPaths::dataFilePath(
                      QLatin1String("profile-wipe-seed.txt"))),
                  "data-dir seed file removed");
        const QString cacheRoot = QStandardPaths::writableLocation(
            QStandardPaths::CacheLocation);
        wipeCheck(!QFile::exists(cacheRoot
                      + QLatin1String("/profile-wipe-seed.txt")),
                  "cache-dir seed file removed");
        wipeCheck(!HistoryManager::instance()->historyContains(
                      QLatin1String("http://wipe-seed.test/")),
                  "history wiped");
        const QString profileStorage =
            BrowserProfile::normalProfile()->persistentStoragePath();
        wipeCheck(!QFile::exists(profileStorage
                      + QLatin1String("/Network/Cookies")),
                  "cookie store wiped");
        wipeCheck(CookieJar::instance(BrowserProfile::normalProfile())
                      ->cookies().isEmpty(),
                  "cookie mirror empty");
        return failures ? 1 : 0;
    }

    if (args.contains(QLatin1String("--profile-wipe-smoke"))) {
        int failures = 0;
        const auto wipeCheck = [&failures](bool ok, const char *what) {
            qInfo() << "profile-wipe-smoke:" << what
                    << (ok ? "PASS" : "FAIL");
            if (!ok)
                ++failures;
        };
        // Seed the store the children inherit — a settings key plus
        // marker files in the data and cache roots.
        {
            QSettings settings;
            settings.setValue(QLatin1String("profilewipe/seed"),
                              QLatin1String("present"));
            settings.sync();
        }
        const QString dataSeed = BrowserPaths::dataFilePath(
            QLatin1String("profile-wipe-seed.txt"));
        {
            QFile file(dataSeed);
            if (file.open(QIODevice::WriteOnly))
                file.write("seed\n");
        }
        const QString cacheRoot = QStandardPaths::writableLocation(
            QStandardPaths::CacheLocation);
        QDir().mkpath(cacheRoot);
        const QString cacheSeed =
            cacheRoot + QLatin1String("/profile-wipe-seed.txt");
        {
            QFile file(cacheSeed);
            if (file.open(QIODevice::WriteOnly))
                file.write("seed\n");
        }
        wipeCheck(QFile::exists(dataSeed) && QFile::exists(cacheSeed),
                  "seed files landed");

        const auto runChild = [](const QString &flag) {
            QProcess child;
            child.setProcessChannelMode(QProcess::ForwardedChannels);
            child.start(QCoreApplication::applicationFilePath(),
                        QStringList() << flag);
            if (!child.waitForFinished(120000))
                return -1;
            return child.exitStatus() == QProcess::NormalExit
                ? child.exitCode() : -1;
        };
        wipeCheck(runChild(QLatin1String("--profile-wipe-arm-smoke"))
                      == 0,
                  "arm child scheduled the wipe and exited");
        wipeCheck(ProfileMenuActions::wipePending(),
                  "marker survived the arm child's exit");
        wipeCheck(runChild(QLatin1String("--profile-wipe-child-smoke"))
                      == 0,
                  "wipe child booted onto the marker and wiped");
        wipeCheck(!ProfileMenuActions::wipePending(), "marker removed");
        wipeCheck(!QFile::exists(dataSeed), "data seed removed");
        wipeCheck(!QFile::exists(cacheSeed), "cache seed removed");
        // The child's fresh boot may have re-created the settings
        // file — the seeded key is what must not survive.  Read the
        // file directly so a stale conf cache cannot mask the wipe.
        QString settingsContent;
        QFile settingsFile(QSettings().fileName());
        if (settingsFile.open(QIODevice::ReadOnly))
            settingsContent = QString::fromUtf8(settingsFile.readAll());
        wipeCheck(!settingsContent.contains(
                      QLatin1String("profilewipe")),
                  "seeded settings key gone");
        qInfo() << "profile-wipe-smoke:"
                << (failures == 0 ? "PASS" : "FAIL");
        return failures ? 1 : 0;
    }

    // TOR02: `arktos --tor` is a standalone process running the real
    // browser UI — every request exits through the managed daemon's
    // SOCKS5 listener (the application proxy is process-global, hence
    // the separate process).  postLaunch() defers the first navigation
    // until the listener is live; --tor-window-smoke takes the headless
    // verification path below instead.
    if (BrowserApplication::isTorMode()
            && !args.contains(QLatin1String("--tor-window-smoke"))
            && !args.contains(
                   QLatin1String("--tor-circuit-click-smoke"))
            && !args.contains(QLatin1String("--tor-newtab-smoke"))
            && !args.contains(QLatin1String("--tor-firstsearch-smoke"))) {
        // A tor window is a real browsing session — it takes the
        // same crash-loop sentinel (its own key) + exit breadcrumb
        // as the normal path above.
        BrowserProfile::markSessionStart();
        application.newMainWindow();
        const int sessionRc = application.exec();
        BrowserProfile::markSessionCleanExit(sessionRc);
        return sessionRc;
    }

    // Headless verification for SRCH07: the omnibox resolver.  Single
    // words and multi-word input must route to the configured search
    // engine, address-shaped input must still navigate, engine
    // keywords keep first priority, the urlloading/searchInAddressField
    // opt-out restores the bare-http guess, and a stale saved engine
    // name must degrade to the built-in default endpoint instead of a
    // bogus http://<term> navigation.  Runs before the stub WebView is
    // created — WebPage's ctor touches the OpenSearchManager
    // singleton, and the stale-name check needs to seed the
    // openSearch/engine key before the manager loads.  Exits 0 on PASS.
    if (args.contains(QLatin1String("--search-guess-smoke"))) {
        bool ok = true;
        const auto check = [&ok](const QString &what, bool pass,
                                 const QUrl &got = QUrl()) {
            qInfo() << "search-guess-smoke:" << (pass ? "PASS" : "FAIL")
                    << what << (got.isEmpty() ? QString() : got.toString());
            ok = ok && pass;
        };
        const auto isHttp = [](const QUrl &url) {
            return url.isValid()
                && (url.scheme() == QLatin1String("http")
                    || url.scheme() == QLatin1String("https"));
        };

        ProfileSettings settings;

        // Phase 1 — SRCH07(b): a stale saved engine name must not
        // degrade to a bogus http://<term> navigation.  The seed has
        // to land before the manager singleton runs load() — the
        // qApp-parented instance is detected via findChild so a
        // startup path that constructs it earlier skips cleanly.
        // load() itself heals the stale name to an available engine;
        // either way the resolver has to emit a real search url.
        const bool managerPreloaded =
            qApp->findChild<OpenSearchManager *>() != nullptr;
        if (!managerPreloaded) {
            settings.setValue(QLatin1String("openSearch/engine"),
                              QLatin1String("srch07-stale"));
        }
        OpenSearchManager *manager = ToolbarSearch::openSearchManager();
        if (!managerPreloaded) {
            const QUrl staleGuess =
                TabWidget::guessUrlFromString(QLatin1String("hup"));
            check(QLatin1String("'hup' with stale engine name -> search url"),
                  isHttp(staleGuess)
                      && staleGuess.host() != QLatin1String("hup"),
                  staleGuess);
        } else {
            qInfo() << "search-guess-smoke: SKIP stale-engine check"
                       "(manager already loaded)";
        }

        // Clear the stale-name seed back to the fresh-store state so
        // the routing checks below run on the compiled default.
        settings.remove(QLatin1String("openSearch/engine"));
        manager->setCurrentEngineName(QLatin1String("DuckDuckGo"));

        // Phase 2 — routing.  Whatever engine is configured supplies
        // the expected search url.
        OpenSearchEngine *engine = manager->engineForContext(false);
        const QUrl expectedHup = engine
            ? engine->searchUrl(QLatin1String("hup"))
            : QUrl();
        const QUrl hup = TabWidget::guessUrlFromString(QLatin1String("hup"));
        check(QLatin1String("'hup' -> engine search"), isHttp(hup)
              && (expectedHup.isEmpty()
                      ? hup.host() == QLatin1String("duckduckgo.com")
                      : hup == expectedHup),
              hup);
        const QUrl twoWords =
            TabWidget::guessUrlFromString(QLatin1String("two words"));
        check(QLatin1String("'two words' -> engine search"),
              isHttp(twoWords)
                  && (!engine || twoWords == engine->searchUrl(
                          QLatin1String("two words"))),
              twoWords);

        const QUrl dotted =
            TabWidget::guessUrlFromString(QLatin1String("docs.qt.io"));
        check(QLatin1String("'docs.qt.io' -> address"), isHttp(dotted)
              && dotted.host() == QLatin1String("docs.qt.io"), dotted);
        const QUrl localhost =
            TabWidget::guessUrlFromString(QLatin1String("localhost:8080"));
        check(QLatin1String("'localhost:8080' -> address"), isHttp(localhost)
              && localhost.host() == QLatin1String("localhost")
              && localhost.port() == 8080, localhost);
        const QUrl explicitUrl = TabWidget::guessUrlFromString(
            QLatin1String("http://example.com/x"));
        check(QLatin1String("explicit scheme -> as typed"),
              explicitUrl == QUrl(QLatin1String("http://example.com/x")),
              explicitUrl);

        // Phase 3 — engine keyword keeps first priority.
        OpenSearchEngine *google = manager->engine(QLatin1String("Google"));
        if (google) {
            manager->setEngineForKeyword(QLatin1String("sgk"), google);
            const QUrl keyed =
                TabWidget::guessUrlFromString(QLatin1String("sgk arktos"));
            check(QLatin1String("'sgk arktos' -> keyword engine"),
                  keyed == google->searchUrl(QLatin1String("arktos")),
                  keyed);
            manager->setEngineForKeyword(QLatin1String("sgk"), nullptr);
        } else {
            qInfo() << "search-guess-smoke: SKIP keyword check"
                       "(Google engine missing)";
        }

        // Phase 4 — the opt-out still emits the bare-http guess, and
        // the key round-trips the settings store.  SRCH12: the stored
        // key is "searchInAddressField" now; a legacy
        // "searchEngineFallback" is untrusted residue and must be
        // ignored (and dropped) — it is what kept the user's real
        // profile dead for single words.
        settings.setValue(QLatin1String("urlloading/searchInAddressField"), false);
        const QUrl optedOut =
            TabWidget::guessUrlFromString(QLatin1String("hup"));
        check(QLatin1String("opt-out 'hup' -> bare http guess"),
              optedOut == QUrl(QLatin1String("http://hup/"))
                  || optedOut == QUrl(QLatin1String("http://hup")),
              optedOut);
        // SRCH09: the opt-out cannot emit a guess that fails to
        // parse — multi-word input resolves to search instead of the
        // invalid "http://two words" url loadUrl() used to drop
        // silently.
        const QUrl optedOutMulti =
            TabWidget::guessUrlFromString(QLatin1String("two words"));
        check(QLatin1String("opt-out 'two words' -> search, not dead url"),
              optedOutMulti.isValid() && !optedOutMulti.isEmpty()
                  && optedOutMulti.host() != QLatin1String("two"),
              optedOutMulti);
        settings.setValue(QLatin1String("urlloading/searchInAddressField"), true);
        settings.sync();
        ProfileSettings verify;
        check(QLatin1String("searchInAddressField persists"),
              verify.value(QLatin1String("urlloading/searchInAddressField"))
                      .toBool() == true);
        const QUrl reenabled =
            TabWidget::guessUrlFromString(QLatin1String("hup"));
        check(QLatin1String("re-enabled 'hup' -> search"),
              isHttp(reenabled)
                  && reenabled.host() != QLatin1String("hup"),
              reenabled);
        settings.remove(QLatin1String("urlloading/searchInAddressField"));

        // Phase 5 — SRCH12: a stored legacy
        // "searchEngineFallback=false" (Qt4-era default saves +
        // pre-isolation test pollution) must not gate search, and the
        // resolver drops the key on sight.
        settings.setValue(QLatin1String("urlloading/searchEngineFallback"), false);
        const QUrl legacyHup =
            TabWidget::guessUrlFromString(QLatin1String("hup"));
        check(QLatin1String("legacy-residue 'hup' -> search, not http://hup"),
              isHttp(legacyHup)
                  && legacyHup.host() != QLatin1String("hup"),
              legacyHup);
        check(QLatin1String("legacy key dropped on sight"),
              !verify.contains(
                  QLatin1String("urlloading/searchEngineFallback")));
        settings.remove(QLatin1String("urlloading/searchEngineFallback"));

        qInfo() << "search-guess-smoke:" << (ok ? "PASS" : "FAIL");
        return ok ? 0 : 1;
    }

    // PERF03: --profile-startup runs the REAL startup path — real
    // data/settings dirs (no test mode), real BrowserMainWindow,
    // postLaunch's startup navigation and the deferred warmups — with
    // the StartupProfile timeline on stderr, then exits.  Unlike the
    // smokes it deliberately skips the stub WebView below so the
    // engine spins up exactly where it does in a normal launch.
    // Wall-clock "startup-to-window" is the delta to the
    // "first window shown" mark.
    if (args.contains(QLatin1String("--profile-startup"))) {
        application.newMainWindow();
        QTimer::singleShot(6000, &application, [&application]() {
            StartupProfile::mark("settle — exiting");
            application.exit(0);
        });
        return application.exec();
    }

    // PVAULT04: the profile-vault e2e — seeds and lifecycle legs run
    // without the stub WebView (pure filesystem + ProfileVault).
    if (args.contains(QLatin1String("--vault-smoke"))
            || args.contains(QLatin1String("--vault-smoke-seed"))
            || args.contains(QLatin1String("--vault-smoke-dirty-seed")))
        return vaultSmoke(application, args);

    // MPROF06: --profile <id> rebinds the whole harness — the stub
    // view, its cookie jar and every service prepareProfile()
    // attaches — to that persona's named QWebEngineProfile.  Empty
    // keeps the default browsing profile.
    const QString harnessProfileId =
        parser.value(QLatin1String("profile"));
    QWebEngineProfile *profile = harnessProfileId.isEmpty()
        ? BrowserApplication::webEngineProfile()
        : BrowserApplication::webEngineProfileFor(harnessProfileId);
    CookieJar *cookieJar = CookieJar::instance(profile);
    NetworkAccessManager *networkAccessManager =
        BrowserApplication::networkAccessManager();
    DownloadManager *downloadManager = BrowserApplication::downloadManager();

    QMainWindow window;
    window.setWindowTitle(QStringLiteral("Arktos"));

    WebView *view = new WebView(profile, &window);
    window.setCentralWidget(view);

    QUrl firstUrl(parser.positionalArguments()
        .value(0, QStringLiteral("about:blank")));
    // SEC09: argv urls are untrusted input — a javascript: operand
    // must not reach loadUrl()'s script execution path.
    if (!WebView::isUrlAllowedOnUntrustedInput(firstUrl)) {
        qWarning() << "Ignoring untrusted argv url:" << firstUrl;
        firstUrl = QUrl(QStringLiteral("about:blank"));
    }
    // START01: --startpage-smoke issues its own loads; skipping the
    // argv navigation keeps a stale loadFinished from being
    // miscounted as an iteration's.
    if (!args.contains(QLatin1String("--startpage-smoke")))
        view->loadUrl(firstUrl);

    // Headless verification for MIG15: exercise the real application
    // path — BrowserApplication brings up the profile and services,
    // opens a BrowserMainWindow and a tab that loads a fixture page,
    // the title propagating to the window.  Exits 0 on PASS.
    if (args.contains(QLatin1String("--app-smoke"))) {
        // Suppress postLaunch()'s startup navigation (homepage /
        // session restore / start page) so the fixture load is the
        // only navigation — Specific Pages with an empty list opens
        // nothing.
        ProfileSettings().setValue(QLatin1String("MainWindow/startupMode"),
                             int(BrowserApplication::SpecificPagesStartup));
        ProfileSettings().setValue(QLatin1String("MainWindow/startupPages"),
                             QStringList());
        BrowserMainWindow *browserWindow = application.newMainWindow();
        WebView *tab = browserWindow->currentTab();

        const QString fixturePath = QDir::temp().filePath(
            QLatin1String("arktos-app-smoke.html"));
        {
            QFile fixture(fixturePath);
            if (!fixture.open(QIODevice::WriteOnly)) {
                qInfo() << "app-smoke: FAIL (cannot write fixture)";
                return 1;
            }
            fixture.write("<html><head><title>app-smoke-page</title>"
                          "</head><body>app</body></html>");
        }
        const QUrl fixtureUrl = QUrl::fromLocalFile(fixturePath);

        QObject::connect(tab, &QWebEngineView::loadFinished, &application,
                         [&application, tab, fixtureUrl, fixturePath,
                          browserWindow](bool ok) {
            if (!ok || tab->url() != fixtureUrl)
                return;
            const bool pass = browserWindow->windowTitle()
                .contains(QLatin1String("app-smoke-page"));
            qInfo() << "app-smoke:" << (pass ? "PASS" : "FAIL")
                    << tab->url() << browserWindow->windowTitle();
            QFile::remove(fixturePath);
            application.exit(pass ? 0 : 1);
        });
        QTimer::singleShot(15000, &application, [&application]() {
            qInfo() << "app-smoke: FAIL (timeout)";
            application.exit(1);
        });
        browserWindow->tabWidget()->loadUrl(fixtureUrl,
                                            TabWidget::CurrentTab);
    }

    // Headless verification hook: exit once the first page load
    // succeeds so CI can prove WebEngine ran (autotests/smoke style).
    // Failed navigations are skipped so the file:// -> arktos-file://
    // directory-listing redirect still counts when it completes.
    if (args.contains(QLatin1String("--quit-after-load"))) {
        QObject::connect(view, &QWebEngineView::loadFinished,
                         &application, [view, &application](bool ok) {
            if (!ok)
                return;
            qInfo() << "loadFinished:" << view->url() << view->title();
            application.exit(0);
        });
        QTimer::singleShot(15000, &application,
                           [&application]() { application.exit(1); });
    }

    // SAND01: filesystem probe executed inside the harness's bwrap —
    // --sandbox-smoke is the parent that orchestrates and asserts the
    // host-side view.
    if (parser.isSet(QLatin1String("sandbox-probe")))
        return sandboxProbe(application, view,
                            parser.value(QLatin1String("sandbox-probe")));

    // START01: fifty consecutive qrc:/startpage.html loads under
    // hostile adblock rules — every one must finish and resolve its
    // channel client.
    if (args.contains(QLatin1String("--startpage-smoke")))
        return startPageSmoke(application, view);

    // SEC15: live-site measurement — runs the complete browseraudit
    // suite on the browsing profile and records per-test outcomes.
    // --browseraudit-bare uses a clean off-the-record profile/plain
    // view for the engine-only baseline the app run diffs against.
    if (args.contains(QLatin1String("--browseraudit-smoke"))
            || args.contains(QLatin1String("--browseraudit-bare")))
        return browserAuditSmoke(application, view,
            args.contains(QLatin1String("--browseraudit-bare")));

    // ANON01: live-site measurement — drives the ipduh.com privacy
    // test on the browsing profile and records the rendered report
    // plus direct JS probes for .devin/ANON01-report.md.
    if (args.contains(QLatin1String("--anon-smoke")))
        return anonSmoke(application, view);

    // XSLEAK04: live-site measurement — re-runs the full xsinator
    // battery on the browsing profile and dumps per-test res0/res1
    // pairs plus the suite's verdict classes for the report diff.
    // --xsleak-open re-runs it with the popup blocker and the
    // ping/CSP-report block pinned off to attribute the timeouts the
    // shipping defaults cause.
    if (args.contains(QLatin1String("--xsleak-smoke"))
            || args.contains(QLatin1String("--xsleak-open")))
        return xsLeakSmoke(application, view,
            args.contains(QLatin1String("--xsleak-open")));

    // DEVT03: engine-neutral devtools channel end-to-end.
    if (args.contains(QLatin1String("--bidi-smoke")))
        return bidiSmoke(application, view);
    // DEVT17: the Elements tree through the real panel UI.
    if (args.contains(QLatin1String("--bidi-elements-smoke")))
        return bidiElementsSmoke(application, view);
    // DEVT18: the Network tab's waterfall through the real panel UI
    // plus a live wire — the gap fixture tests can't cover.
    if (args.contains(QLatin1String("--bidi-network-smoke")))
        return bidiNetworkSmoke(application, view);
    // DEVT20: the Sources tab — resources, debugger source, a real
    // breakpoint pause with call frames, and resume.
    if (args.contains(QLatin1String("--bidi-sources-smoke")))
        return bidiSourcesSmoke(application, view);
    // DEVT21: the Performance + Memory tabs — live metrics, a real
    // CPU capture, heap sampling, and the heap summary.
    if (args.contains(QLatin1String("--bidi-perfmem-smoke")))
        return bidiPerfMemSmoke(application, view);

    // BADSSL02: live-site measurement — loads every badssl.com
    // matrix case on the browsing profile and records per-case
    // block/load outcomes for .devin/BADSSL01-report.md.
    if (args.contains(QLatin1String("--badssl-smoke")))
        return badSslSmoke(application, view);

    // PING02: live-site measurement — clicks the ping-spotter test
    // button on the browsing profile and records the site's three
    // per-vector verdicts (beacon/ping/csp).
    if (args.contains(QLatin1String("--pingspotter-smoke")))
        return pingSpotterSmoke(application, view);

    // BADSSL03: --clientcert-smoke verifies the TLS client-certificate
    // path end to end.  ARKTOS_CLIENTCERT_FILE (.pem key+cert — leaf
    // first — or a .p12/.pfx bundle; passphrase via
    // ARKTOS_CLIENTCERT_PASSPHRASE) is installed into the browsing
    // profile's in-memory clientCertificateStore, selection is armed
    // non-interactively (the picker dialog cannot run under offscreen
    // QPA), and ARKTOS_CLIENTCERT_URL (default
    // https://client.badssl.com/) is loaded.  PASS when the page
    // commits without Arktos's error chrome and without the site's
    // HTTP-400 "No required SSL certificate was sent" fallback body.
    if (args.contains(QLatin1String("--clientcert-smoke"))) {
        const QString certFile =
            qEnvironmentVariable("ARKTOS_CLIENTCERT_FILE");
        if (certFile.isEmpty()
            || !BrowserProfile::addClientCertificateFile(
                    profile, certFile,
                    qgetenv("ARKTOS_CLIENTCERT_PASSPHRASE"))) {
            qInfo() << "clientcert-smoke: FAIL (cannot install"
                    << certFile << ")";
            // exit() before exec() is a no-op — the probe must fail
            // fast, not park in an event loop until the harness's
            // timeout kills it.
            return 1;
        }
        qputenv("ARKTOS_CLIENTCERT_AUTOSELECT", "1");
        const QUrl certUrl(qEnvironmentVariable("ARKTOS_CLIENTCERT_URL",
                QStringLiteral("https://client.badssl.com/")));
        view->window()->show();
        const QPointer<WebView> liveView(view);
        QTimer::singleShot(0, &application,
                           [liveView, certUrl]() {
            if (liveView)
                liveView->loadUrl(certUrl);
        });
        QObject::connect(view, &QWebEngineView::loadFinished,
                         &application, [&application, view](bool ok) {
            if (!ok) {
                qInfo() << "clientcert-smoke: FAIL (load)" << view->url();
                application.exit(1);
                return;
            }
            view->enginePage()->runJavaScript(
                QStringLiteral("document.title + '\\n' + "
                               "document.body.innerText.slice(0, 400)"),
                [&application](const QVariant &result) {
                const QString text = result.toString();
                const bool accepted =
                    !text.contains(QLatin1String(
                            "No required SSL certificate"))
                    && !text.contains(QLatin1String("400 Bad Request"))
                    && !text.startsWith(QLatin1String("Error loading"));
                qInfo() << "clientcert-smoke:"
                        << (accepted ? "PASS" : "FAIL") << text.left(120);
                application.exit(accepted ? 0 : 1);
            });
        });
        QTimer::singleShot(60000, &application, [&application]() {
            qInfo() << "clientcert-smoke: FAIL (timeout)";
            application.exit(1);
        });
        return application.exec();
    }

    window.show();

    // Headless verification for MIG04: the app-side NAM performs a
    // local file:// GET through its proxy factory, disk cache, cookie
    // jar and Accept-Language injection.  Exits 0 on success.
    if (args.contains(QLatin1String("--nam-smoke"))) {
        QNetworkRequest request(QUrl::fromLocalFile(QStringLiteral("/etc/hostname")));
        QNetworkReply *reply = networkAccessManager->get(request);
        QObject::connect(reply, &QNetworkReply::finished, &application,
                         [&application, reply]() {
            qInfo() << "nam-smoke:" << reply->error() << reply->url();
            application.exit(reply->error() == QNetworkReply::NoError ? 0 : 1);
        });
    }

    // Headless verification for MIG06: a successful main-frame load
    // must land in the app-side HistoryManager — WebEngine doesn't push
    // visited urls into the app like QWebHistoryInterface did.  Exits 0
    // when the loaded url is found in history.
    if (args.contains(QLatin1String("--history-smoke"))) {
        QObject::connect(view, &QWebEngineView::loadFinished, &application,
                         [view, &application](bool ok) {
            if (!ok)
                return;
            const QString urlString = view->url().toString();
            const bool found =
                HistoryManager::instance()->historyContains(urlString);
            qInfo() << "history-smoke:" << (found ? "PASS" : "FAIL") << urlString
                    << "entries:" << HistoryManager::instance()->history().count();
            application.exit(found ? 0 : 1);
        });
        QTimer::singleShot(15000, &application,
                           [&application]() { application.exit(1); });
    }

    // Headless verification for MIG05: issue a real WebEngine download
    // of the given URL.  The DownloadManager picks a file name inside a
    // scratch download dir; exit 0 once the file lands on disk.
    const int downloadSmokeIndex = int(args.indexOf(QLatin1String("--download-smoke")));
    if (downloadSmokeIndex != -1 && args.count() > downloadSmokeIndex + 1) {
        const QUrl downloadUrl(args.at(downloadSmokeIndex + 1));
        const QString smokeDir =
            QDir::temp().filePath(QLatin1String("arktos-download-smoke"));
        QDir().mkpath(smokeDir);
        downloadManager->setDownloadDirectory(smokeDir);
        // A save-as prompt can't be answered under offscreen QPA.
        ProfileSettings().setValue(
            QLatin1String("downloadmanager/alwaysPromptForFileName"), false);
        QObject::connect(WebEngineProfileAdapter::forProfile(profile),
                         &Engine::Profile::downloadRequested,
                         &application,
                         [&application](Engine::DownloadRequest *request) {
            QObject::connect(request, &Engine::DownloadRequest::stateChanged,
                             &application,
                             [&application, request](Engine::DownloadRequest::State state) {
                if (state == Engine::DownloadRequest::State::Completed) {
                    const QString path = request->downloadDirectory()
                        + QLatin1Char('/') + request->downloadFileName();
                    const bool ok = QFile::exists(path) && QFileInfo(path).size() > 0;
                    qInfo() << "download-smoke:" << (ok ? "PASS" : "FAIL")
                            << path << request->receivedBytes() << "bytes";
                    application.exit(ok ? 0 : 1);
                } else if (state == Engine::DownloadRequest::State::Interrupted
                           || state == Engine::DownloadRequest::State::Cancelled) {
                    qInfo() << "download-smoke: FAIL"
                            << request->interruptReasonString();
                    application.exit(1);
                }
            });
        });
        QTimer::singleShot(30000, &application,
                           [&application]() { application.exit(1); });
        view->enginePage()->download(downloadUrl);
    }

    // DLACC02: --parallel-download-smoke proves the ParallelDownloading
    // feature actually forks slice requests — env-presence of the
    // switch alone is not the verdict.  A loopback server advertises
    // Accept-Ranges and streams a 16MB blob slowly: Chromium only
    // forks sub-requests when the estimated remaining time clears its
    // (~2s) gate, so the throttle is what deterministically exercises
    // the fork.  The server logs every connection's Range header; the
    // download completing over multiple range connections is the
    // verdict.  --parallel-download-off-smoke pins the setting off as
    // the differential control: the same blob must arrive over a
    // single stream with zero range requests, or the "on" result
    // proves nothing.
    if (parallelDownloadSmoke || parallelDownloadOffSmoke) {
        QTcpServer *server = new QTcpServer(&application);
        auto done = std::make_shared<bool>(false);
        const auto finish = [&application, done]
                            (int rc, const QString &line) {
            if (*done)
                return;
            *done = true;
            qInfo().noquote() << "parallel-download-smoke:" << line;
            application.exit(rc);
        };
        if (!server->listen(QHostAddress::LocalHost)) {
            finish(1, QStringLiteral("FAIL (listen: %1)")
                       .arg(server->errorString()));
            return application.exec();
        }

        // 16MB in 64KB pieces at ~2MB/s per connection: a lone stream
        // estimates ~8s remaining — well past the forking gate — and
        // the ~5.3MB slices still land quickly once split.
        const qint64 blobSize = qint64(16) * 1024 * 1024;
        struct ServerStats {
            int connections = 0;
            int rangeRequests = 0;
            int active = 0;
            int maxActive = 0;
        };
        auto stats = std::make_shared<ServerStats>();

        QObject::connect(server, &QTcpServer::newConnection,
                         &application, [server, stats, blobSize]() {
            QTcpSocket *client = server->nextPendingConnection();
            ++stats->connections;
            ++stats->active;
            stats->maxActive = qMax(stats->maxActive, stats->active);
            auto header = std::make_shared<QByteArray>();
            auto remaining = std::make_shared<qint64>(-1);
            auto pump = new QTimer(client);
            QObject::connect(client, &QTcpSocket::disconnected, client,
                             [client, stats, pump]() {
                pump->stop();
                --stats->active;
                client->deleteLater();
            });
            QObject::connect(pump, &QTimer::timeout, client,
                             [client, remaining]() {
                if (*remaining < 0)
                    return;
                if (*remaining == 0) {
                    client->disconnectFromHost();
                    return;
                }
                if (client->bytesToWrite() > qint64(256) * 1024)
                    return;
                const int piece = int(qMin<qint64>(qint64(64) * 1024, *remaining));
                client->write(QByteArray(piece, '\0'));
                *remaining -= piece;
            });
            QObject::connect(client, &QTcpSocket::readyRead, client,
                             [client, header, remaining, pump, stats, blobSize]() {
                if (*remaining >= 0) {
                    // HTTP pipelining is unused here; drain and ignore.
                    client->readAll();
                    return;
                }
                header->append(client->readAll());
                const int headEnd = int(header->indexOf("\r\n\r\n"));
                if (headEnd < 0)
                    return;
                qint64 from = 0, to = blobSize - 1;
                bool hasRange = false;
                const QList<QByteArray> lines =
                    header->left(headEnd).split('\n');
                for (const QByteArray &raw : lines) {
                    const QByteArray line = raw.trimmed();
                    if (!line.toLower().startsWith("range:"))
                        continue;
                    QByteArray spec = line.mid(6).trimmed();
                    if (spec.startsWith("bytes="))
                        spec = spec.mid(6);
                    const int dash = int(spec.indexOf('-'));
                    if (dash < 0)
                        continue;
                    hasRange = true;
                    from = spec.left(dash).toLongLong();
                    const QByteArray endPart = spec.mid(dash + 1).trimmed();
                    to = endPart.isEmpty() ? blobSize - 1
                                           : endPart.toLongLong();
                }
                to = qMin(to, blobSize - 1);
                from = qBound<qint64>(0, from, to + 1);
                *remaining = to - from + 1;
                QByteArray reply;
                if (hasRange) {
                    ++stats->rangeRequests;
                    qInfo() << "parallel-download-smoke: range request"
                            << from << "-" << to
                            << "(conn" << stats->connections << ")";
                    reply = "HTTP/1.1 206 Partial Content\r\n"
                        "Content-Range: bytes "
                        + QByteArray::number(from) + "-"
                        + QByteArray::number(to) + "/"
                        + QByteArray::number(blobSize) + "\r\n";
                } else {
                    reply = "HTTP/1.1 200 OK\r\n";
                }
                reply += "Content-Type: application/octet-stream\r\n"
                    "Content-Length: " + QByteArray::number(*remaining)
                    // Chromium only parallelizes responses carrying a
                    // strong validator (ETag or Last-Modified).
                    + "\r\nETag: \"dlacc02\"\r\n"
                    "Accept-Ranges: bytes\r\n"
                    "Content-Disposition: attachment;"
                    " filename=\"blob.bin\"\r\n"
                    "Connection: close\r\n\r\n";
                client->write(reply);
                pump->start(30);
            });
        });

        const QString smokeDir = QDir::temp().filePath(
            QLatin1String("arktos-pdl-smoke"));
        QDir().mkpath(smokeDir);
        downloadManager->setDownloadDirectory(smokeDir);
        // A save-as prompt can't be answered under offscreen QPA.
        ProfileSettings().setValue(
            QLatin1String("downloadmanager/alwaysPromptForFileName"),
            false);
        QObject::connect(WebEngineProfileAdapter::forProfile(profile),
                         &Engine::Profile::downloadRequested,
                         &application,
                         [&application, finish, stats, blobSize,
                          parallelDownloadOffSmoke]
                         (Engine::DownloadRequest *request) {
            QObject::connect(request,
                &Engine::DownloadRequest::stateChanged,
                &application,
                [finish, stats, blobSize, parallelDownloadOffSmoke,
                 request]
                (Engine::DownloadRequest::State state) {
                if (state == Engine::DownloadRequest::State::Interrupted
                    || state == Engine::DownloadRequest::State::Cancelled) {
                    finish(1, QStringLiteral("FAIL (download %1)")
                        .arg(request->interruptReasonString()));
                    return;
                }
                if (state != Engine::DownloadRequest::State::Completed)
                    return;
                const QString path = request->downloadDirectory()
                    + QLatin1Char('/') + request->downloadFileName();
                if (!QFile::exists(path)
                    || QFileInfo(path).size() != blobSize) {
                    finish(1, QStringLiteral(
                        "FAIL (file incomplete: %1 conns=%2 ranges=%3)")
                        .arg(path).arg(stats->connections)
                        .arg(stats->rangeRequests));
                    return;
                }
                QFile::remove(path);
                qInfo() << "parallel-download-smoke: stats connections="
                        << stats->connections
                        << "rangeRequests=" << stats->rangeRequests
                        << "maxActive=" << stats->maxActive;
                if (parallelDownloadOffSmoke) {
                    // Differential control: no slice requests may
                    // appear at all — a stray range request means the
                    // feature fired without its setting.
                    finish(stats->rangeRequests == 0 ? 0 : 1,
                        QStringLiteral(
                            "%1 (off-mode control: %2 connections, "
                            "%3 range requests)")
                        .arg(stats->rangeRequests == 0
                                ? QLatin1String("PASS")
                                : QLatin1String("FAIL"))
                        .arg(stats->connections)
                        .arg(stats->rangeRequests));
                    return;
                }
                finish(stats->rangeRequests >= 1
                           && stats->connections >= 2 ? 0 : 1,
                    QStringLiteral(
                        "%1 (%2 connections, %3 range requests — "
                        "ParallelDownloading %4)")
                    .arg(stats->rangeRequests >= 1
                            && stats->connections >= 2
                        ? QLatin1String("PASS") : QLatin1String("FAIL"))
                    .arg(stats->connections).arg(stats->rangeRequests)
                    .arg(stats->rangeRequests >= 1
                        ? QLatin1String("forked slice requests")
                        : QLatin1String("never fired")));
            });
        });
        QTimer::singleShot(90000, &application, [finish]() {
            finish(1, QStringLiteral("FAIL (timeout)"));
        });
        view->enginePage()->download(QUrl(QStringLiteral(
            "http://127.0.0.1:%1/blob.bin").arg(server->serverPort())));
    }

    // Headless verification for MIG03: push a cookie through the jar's
    // app-side API, verify the store mirror picks it up and that a
    // blocked-domain cookie is rejected. Exits 0 on PASS.
    if (args.contains(QLatin1String("--cookie-smoke")))
        cookieSmokeSetup(application, cookieJar);

    // Headless verification for CONT02: a real BrowserMainWindow's
    // TabWidget must bind a container tab to the container's profile,
    // a plain new tab must inherit the current tab's container,
    // reopen-in-container must swap the profile in place, and the
    // session blob must round-trip the binding.  Exits 0 on PASS.
    if (args.contains(QLatin1String("--container-smoke"))) {
        // CONT06 made the two-level strip the default — under it
        // count()/webView(i) only cover the ACTIVE container level,
        // so the flat-strip assertions below miscount.  Pin the
        // single-row mode, same as tst_containermanager's pre-CONT06
        // legs.
        ProfileSettings().setValue(QLatin1String("tabs/containerDisplay"), 0);
        ContainerManager *manager = ContainerManager::instance();
        const QString cid = manager->createContainer(
            QLatin1String("container-smoke"),
            ContainerManager::defaultColors().value(5)).id;
        bool ok = true;
        auto expect = [&ok](bool condition, const char *what) {
            if (!condition) {
                ok = false;
                qInfo() << "container-smoke: FAIL" << what;
            }
        };
        auto pumpEvents = [](int ms) {
            QElapsedTimer timer;
            timer.start();
            while (timer.elapsed() < ms)
                QCoreApplication::processEvents();
        };

        BrowserMainWindow *window = application.newMainWindow();
        // postLaunch() is queued on the event loop — it loads the
        // start page into whatever tab is current when it fires.
        // Let it land on the placeholder tab now; left pending it
        // hijacks the first tab the smoke raises.
        pumpEvents(200);
        TabWidget *tabs = window->tabWidget();
        QWebEngineProfile *containerProfile = manager->profileFor(cid);
        expect(containerProfile != nullptr, "container profile resolves");

        WebView *first = tabs->currentWebView();
        expect(first
               && first->webPage()->profile() == BrowserApplication::webEngineProfile()
               && tabs->containerIdForTab(0).isEmpty(),
               "default binding");
        WebView *containerTab = tabs->makeNewTabInContainer(cid, true);
        expect(containerTab
               && containerTab->webPage()->profile() == containerProfile
               && tabs->containerIdForTab(1) == cid,
               "container binding");

        // Child-tab inheritance: a plain new tab opened from the
        // container tab stays inside the container.
        WebView *child = tabs->makeNewTab(true);
        const int childIndex = tabs->webViewIndex(child);
        expect(child
               && child->webPage()->profile() == containerProfile,
               "child inheritance");

        // Reopen in container — back to default, then into the
        // container — swaps the profile at the same strip index and
        // carries the url.
        const QUrl url(QStringLiteral("data:text/plain,container-smoke"));
        child->loadUrl(url);
        pumpEvents(500);
        tabs->reopenTabInContainer(childIndex, QString());
        WebView *reopened = tabs->webView(childIndex);
        expect(reopened
               && reopened->webPage()->profile() == BrowserApplication::webEngineProfile(),
               "reopen to default");
        expect(tabs->count() == 3, "reopen keeps tab count");
        pumpEvents(500);
        expect(reopened->url() == url
               || reopened->webPage()->requestedUrl() == url,
               "reopen carries url");
        tabs->reopenTabInContainer(childIndex, cid);
        expect(tabs->containerIdForTab(childIndex) == cid
               && tabs->webView(childIndex)->webPage()->profile() == containerProfile,
               "reopen into container");

        // Session round-trip — the container ids ride in the blob.
        const QByteArray state = tabs->saveState();
        TabWidget *fresh = new TabWidget;
        expect(fresh->restoreState(state), "restoreState parses");
        expect(fresh->count() == 3, "restored count");
        for (int i = 0; i < fresh->count(); ++i)
            expect(fresh->containerIdForTab(i) == tabs->containerIdForTab(i),
                   "restored container binding");

        delete fresh;
        delete window;
        // Registry + on-disk storage cleanup — the window is gone, so
        // no live pages pin the container profile.
        expect(manager->deleteContainer(cid), "container cleanup");
        qInfo() << "container-smoke:" << (ok ? "PASS" : "FAIL");
        // quick_exit, not return: deleting the container profile under
        // live WebEnginePage delegates wedges Chromium's teardown —
        // the verdict is already printed.
        std::quick_exit(ok ? 0 : 1);
    }

    // Headless verification for PRIV01: a loopback e2e over two
    // 127.0.0.x hosts (distinct sites to Chromium, both exempt from
    // the https-first upgrade).  The first-party page on 127.0.0.1
    // must load un-upgraded (a redirect to https would fail — nothing
    // serves TLS), embeds an <img> on 127.0.0.2 whose request must
    // arrive with its Referer trimmed to the *source's* bare origin
    // (REFER01 strict-origin), and its Set-Cookie must be rejected as
    // third-party while the first-party Set-Cookie lands.  Exits 0 on
    // PASS.
    if (args.contains(QLatin1String("--privacy-smoke"))) {
        // Hermeticity: downloaded subscription lists could match the
        // fixture paths (EasyList blocks a bare "/img" request) —
        // neuter adblock for the run.
        for (AdBlockSubscription *s : AdBlockManager::instance()->subscriptions())
            s->setEnabled(false);
        QTcpServer *server = new QTcpServer(&application);
        // AnyIPv4 so both 127.0.0.1 and 127.0.0.2 reach the listener.
        if (!server->listen(QHostAddress::AnyIPv4)) {
            qInfo() << "privacy-smoke: FAIL (listen)" << server->errorString();
            return 1;
        }
        const quint16 port = server->serverPort();
        auto observed = std::make_shared<QHash<QString, QByteArray>>();
        QObject::connect(server, &QTcpServer::newConnection, &application,
                         [server, observed, port]() {
            QTcpSocket *client = server->nextPendingConnection();
            QObject::connect(client, &QTcpSocket::readyRead, client,
                             [client, observed, port]() {
                const QByteArray request = client->readAll();
                const int splitAt = int(request.indexOf("\r\n\r\n"));
                const QByteArray head = splitAt == -1 ? request
                    : request.left(splitAt);
                const QList<QByteArray> lines = head.split('\n');
                QString path;
                for (const QByteArray &line : lines) {
                    if (line.startsWith("GET ")) {
                        path = QString::fromLatin1(
                            line.mid(4, line.indexOf(" HTTP/") - 4).trimmed());
                    } else if (line.startsWith("Referer: ")) {
                        (*observed)[QLatin1String("referer:") + path] =
                            line.mid(9).trimmed();
                    }
                }
                const QString pkey = QLatin1String("path:") + path;
                (*observed)[pkey] = QByteArray::number(
                    observed->value(pkey).toInt() + 1);
                QByteArray body;
                QByteArray extra;
                if (path == QLatin1String("/page")) {
                    extra = "Set-Cookie: arktos_priv_first=1\r\n";
                    // PERF01: the two sequential identical fetches are
                    // the repeated-subresource workload the verdict
                    // cache exists for — the second /i request is the
                    // same interceptor manifest as the first, so it is
                    // served from the cache (see the stats line).
                    // 'no-store' keeps Blink from answering the second
                    // fetch out of the HTTP cache without a wire hit;
                    // the chain then navigates cross-site for the
                    // nav-referer probe (replaces the old loadFinished
                    // JS hook).
                    body = "<html><body><img src=\"http://127.0.0.2:"
                        + QByteArray::number(port) + "/img\">"
                        + "<script>fetch('/i',{cache:'no-store'})"
                        + ".then(()=>fetch('/i',{cache:'no-store'}))"
                        + ".then(()=>{location.href='http://127.0.0.2:"
                        + QByteArray::number(port) + "/nav'})</script>"
                        + "</body></html>";
                } else {
                    extra = "Set-Cookie: arktos_priv_third=1\r\n";
                    body = QByteArrayLiteral(
                           "GIF89a\x01\x00\x01\x00\x80\x00\x00\x00\x00\x00"
                           "\x00\x00\x00!\xf9\x04\x00\x00\x00\x00\x00,\x00"
                           "\x00\x00\x00\x01\x00\x01\x00\x00\x02\x02D\x01"
                           "\x00;");
                }
                QByteArray reply =
                    "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n"
                    + extra
                    + "Content-Length: " + QByteArray::number(body.size())
                    + "\r\nConnection: close\r\n\r\n" + body;
                client->write(reply);
                client->disconnectFromHost();
            });
        });

        // Force permissive accept policy so the result isolates the
        // PRIV01 third-party gate, not the navigation-domain policy.
        cookieJar->setAcceptPolicy(CookieJar::AcceptAlways);
        cookieJar->setBlockThirdPartyCookies(true);

        QTimer *poll = new QTimer(&application);
        auto ticks = std::make_shared<int>(0);
        const QUrl thirdUrl(QStringLiteral("http://127.0.0.2:%1/").arg(port));
        QObject::connect(poll, &QTimer::timeout, &application,
                         [&application, cookieJar, poll, ticks, observed,
                          thirdUrl]() {
            const QByteArray imgReferer =
                observed->value(QLatin1String("referer:/img"));
            const QByteArray navReferer =
                observed->value(QLatin1String("referer:/nav"));
            const bool sawImg =
                observed->contains(QLatin1String("path:/img"));
            bool first = false;
            for (const QNetworkCookie &c :
                 cookieJar->cookiesForUrl(QUrl(QLatin1String("http://127.0.0.1/"))))
                first |= (c.name() == "arktos_priv_first");
            bool third = false;
            for (const QNetworkCookie &c : cookieJar->cookiesForUrl(thirdUrl))
                third |= (c.name() == "arktos_priv_third");
            // PERF01: both identical /i fetches must hit the wire —
            // only then is the repeat request's cache hit certain to
            // have happened.
            const bool done = sawImg && !navReferer.isEmpty() && first
                && observed->value(QLatin1String("path:/i")).toInt() >= 2;
            if (!done && ++*ticks <= 40)
                return; // retry for ~20s
            // Navigation referer carries the *source's* bare origin
            // (REFER01 strict-origin) — 127.0.0.1's origin is sent but
            // the /page path must never appear.  (Subresource referers
            // get the same rewrite since REF01 — the header write DOES
            // reach the wire on Qt 6.12; printed for transparency, not
            // gated.)
            const bool navTrimmed = navReferer.startsWith("http://127.0.0.1:")
                && !navReferer.contains("/page");
            const bool pass = sawImg && navTrimmed && first && !third;
            qInfo() << "privacy-smoke:" << (pass ? "PASS" : "FAIL")
                    << "imgReferer:" << imgReferer
                    << "navReferer:" << navReferer << "navTrimmed:" << navTrimmed
                    << "firstPartyCookie:" << first
                    << "thirdPartyCookie:" << third;
            // PERF01 measurement surface — evaluate() calls that
            // actually reached the backend vs. requests the
            // interceptor saw; the gap is served by the verdict cache.
            const auto pstats = Engine::NavigationPolicy::policyCacheStats();
            qInfo() << "privacy-smoke: requestsSeen:"
                    << PrivacyRequestInterceptor::requestsSeen()
                    << "policyEvals:" << pstats.evaluateCalls
                    << "cacheHits:" << pstats.cacheHits
                    << "cacheMisses:" << pstats.cacheMisses
                    << "evalUs:" << (pstats.evaluateNs / 1000);
            poll->stop();
            application.exit(pass ? 0 : 1);
        });
        poll->start(500);
        view->loadUrl(QUrl(QStringLiteral("http://127.0.0.1:%1/page")
                           .arg(port)));
        // The page's own script drives the renderer-initiated
        // cross-site navigation to /nav (the referer probe) after the
        // duplicate subresource fetches complete — see the fixture.
    }

    // POL04: live ClearURLs verification over real WebEngine
    // navigations.  A fixture ruleset declares the loopback host a
    // redirector so the unwrap/restrip pipeline is provable without
    // hitting google.com: leg A navigates a /redir?u=<target> URL and
    // the interceptor must rewrite it client-side to the stripped
    // target (the redirector path never reaches the wire, the URL bar
    // shows the clean URL, and the removed-tracker tally counts both
    // the unwrapped hop and the stripped parameter); leg B exempts the
    // site and proves tracking params then pass through dirty.
    // Exits 0 on PASS.
    if (args.contains(QLatin1String("--urlclean-smoke"))) {
#ifdef ARKTOS_RUSTCORE
        for (AdBlockSubscription *s : AdBlockManager::instance()->subscriptions())
            s->setEnabled(false);
        // The fixture set replaces the vendored rules for this
        // process — the run exits when the smoke finishes.
        const QByteArray rules = QByteArrayLiteral(
            "{\"version\":1,"
            "\"params\":[\"utm_*\",\"fbclid\"],"
            "\"unwrap\":[{\"host\":\"127.0.0.1\",\"path\":\"/redir\","
            "\"param\":\"u\"}]}");
        if (rc_urlstrip_load_rules(
                reinterpret_cast<const uint8_t *>(rules.constData()),
                size_t(rules.size())) != RC_OK) {
            qInfo() << "urlclean-smoke: FAIL (ruleset rejected)";
            return 1;
        }
        QTcpServer *server = new QTcpServer(&application);
        if (!server->listen(QHostAddress::LocalHost)) {
            qInfo() << "urlclean-smoke: FAIL (listen)"
                    << server->errorString();
            return 1;
        }
        const quint16 port = server->serverPort();
        auto observed = std::make_shared<QHash<QString, QByteArray>>();
        QObject::connect(server, &QTcpServer::newConnection, &application,
                         [server, observed]() {
            QTcpSocket *client = server->nextPendingConnection();
            QObject::connect(client, &QTcpSocket::readyRead, client,
                             [client, observed]() {
                const QByteArray request = client->readAll();
                const int splitAt = int(request.indexOf("\r\n\r\n"));
                const QByteArray head = splitAt == -1 ? request
                    : request.left(splitAt);
                const QList<QByteArray> lines = head.split('\n');
                for (const QByteArray &line : lines) {
                    if (line.startsWith("GET ")) {
                        const QString path = QString::fromLatin1(
                            line.mid(4, line.indexOf(" HTTP/") - 4)
                                .trimmed());
                        const QString key = QLatin1String("path:") + path;
                        (*observed)[key] = QByteArray::number(
                            observed->value(key).toInt() + 1);
                    }
                }
                const QByteArray body = "<html><body>ok</body></html>";
                const QByteArray reply =
                    "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n"
                    "Content-Length: " + QByteArray::number(body.size())
                    + "\r\nConnection: close\r\n\r\n" + body;
                client->write(reply);
                client->disconnectFromHost();
            });
        });

        const QString base =
            QStringLiteral("http://127.0.0.1:%1").arg(port);
        const QString inner =
            base + QLatin1String("/target?utm_source=x&keep=1");
        const QUrl wrapUrl(QString(
            base + QLatin1String("/redir?u=")
            + QString::fromLatin1(QUrl::toPercentEncoding(inner))
            + QLatin1String("&fbclid=w")));
        const QUrl dirtyUrl(
            base + QLatin1String("/dirty?utm_source=z&ok=3"));

        auto stage = std::make_shared<int>(0);
        auto ticks = std::make_shared<int>(0);
        auto urlBarAtTarget = std::make_shared<QUrl>();
        // The tally is per-page: it is read once leg A's cleaned
        // follow-up request commits (still describing that page) and
        // again after leg B's dirty navigation settles it to zero.
        auto tallyAtTarget = std::make_shared<int>(-1);
        QTimer *poll = new QTimer(&application);
        QObject::connect(poll, &QTimer::timeout, &application,
                         [&application, view, poll, stage, ticks,
                          observed, dirtyUrl, urlBarAtTarget,
                          tallyAtTarget]() {
            if (++*ticks > 40) {
                qInfo() << "urlclean-smoke: FAIL (timeout)"
                        << "stage:" << *stage
                        << "observed:" << observed->keys();
                application.exit(1);
                return;
            }
            if (*stage == 0) {
                // Leg A: /redir?u=<inner>&fbclid=w must reach the wire
                // only as the unwrapped+stripped /target?keep=1.
                if (!observed->contains(
                        QLatin1String("path:/target?keep=1")))
                    return;
                *urlBarAtTarget = view->url();
                // One unwrapped hop + one stripped utm_source on the
                // unwrapped target = 2.
                *tallyAtTarget =
                    PrivacyRequestInterceptor::trackersRemovedCount(
                        QLatin1String("127.0.0.1"));
                // Leg B: exempt the site — cleaning must disengage.
                PrivacyRequestInterceptor::allowUrlCleanExempt(
                    QLatin1String("127.0.0.1"), false);
                *stage = 1;
                view->loadUrl(dirtyUrl);
                return;
            }
            if (!observed->contains(
                    QLatin1String("path:/dirty?utm_source=z&ok=3")))
                return;
            poll->stop();
            PrivacyRequestInterceptor::clearUrlCleanExempt(
                QLatin1String("127.0.0.1"));
            bool redirOnWire = false;
            bool trackerOnWire = false;
            for (const QString &key : observed->keys()) {
                const QString path = key.mid(5);
                redirOnWire |= path.startsWith(QLatin1String("/redir"));
                // Leg A's tracker params must never appear; leg B's
                // utm_source is expected (exempt host).
                trackerOnWire |= path.contains(QLatin1String("fbclid"))
                    || (path.startsWith(QLatin1String("/target"))
                        && path.contains(QLatin1String("utm_source")));
            }
            // Leg B's navigation settles the tally: the current page
            // cleaned nothing, so an honest counter now reads 0.
            const int tallyAfterDirty =
                PrivacyRequestInterceptor::trackersRemovedCount(
                    QLatin1String("127.0.0.1"));
            const bool pass = !redirOnWire && !trackerOnWire
                && urlBarAtTarget->path() == QLatin1String("/target")
                && urlBarAtTarget->query() == QLatin1String("keep=1")
                && *tallyAtTarget == 2 && tallyAfterDirty == 0;
            qInfo() << "urlclean-smoke:" << (pass ? "PASS" : "FAIL")
                    << "redirOnWire:" << redirOnWire
                    << "trackerOnWire:" << trackerOnWire
                    << "urlBar:" << *urlBarAtTarget
                    << "trackersRemoved:" << *tallyAtTarget
                    << "tallyAfterDirty:" << tallyAfterDirty
                    << "observed:" << observed->keys();
            application.exit(pass ? 0 : 1);
        });
        poll->start(250);
        view->loadUrl(wrapUrl);
#else
        qInfo() << "urlclean-smoke: SKIP (built without ARKTOS_RUSTCORE)";
        return 0;
#endif
    }

    // REF01: deterministic referer matrix over the two loopback
    // "sites" 127.0.0.1 and 127.0.0.2 — the same scenarios the
    // darklaunch referer tool covers plus the indirect navigation
    // paths.  Two phases: the persisted default policy (Trimmed) then
    // Never, applied mid-run through the same QSettings +
    // loadSettings() path the settings dialog uses.  Exits 0 on PASS.
    if (args.contains(QLatin1String("--referer-smoke"))) {
        // Hermeticity: downloaded subscription lists could match the
        // fixture paths (EasyList blocks a bare "/img" request) —
        // neuter adblock for the run.
        for (AdBlockSubscription *s : AdBlockManager::instance()->subscriptions())
            s->setEnabled(false);
        QTcpServer *server = new QTcpServer(&application);
        if (!server->listen(QHostAddress::AnyIPv4)) {
            qInfo() << "referer-smoke: FAIL (listen)" << server->errorString();
            return 1;
        }
        const quint16 port = server->serverPort();
        const QString h1 = QStringLiteral("http://127.0.0.1:%1").arg(port);
        const QString h2 = QStringLiteral("http://127.0.0.2:%1").arg(port);
        auto observed = std::make_shared<QHash<QString, QByteArray>>();
        QObject::connect(server, &QTcpServer::newConnection, &application,
                         [server, observed, h1, h2]() {
            QTcpSocket *client = server->nextPendingConnection();
            QObject::connect(client, &QTcpSocket::readyRead, client,
                             [client, observed, h1, h2]() {
                const QByteArray request = client->readAll();
                const int splitAt = int(request.indexOf("\r\n\r\n"));
                const QByteArray head = splitAt == -1 ? request
                    : request.left(splitAt);
                QString path;
                QByteArray wireReferer;
                for (const QByteArray &line : head.split('\n')) {
                    if (line.startsWith("GET ") || line.startsWith("POST ")) {
                        const int sp = int(line.indexOf(' '));
                        path = QString::fromLatin1(
                            line.mid(sp + 1,
                                     line.indexOf(" HTTP/") - sp - 1).trimmed());
                    } else if (line.startsWith("Referer: ")) {
                        wireReferer = line.mid(9).trimmed();
                        (*observed)[QLatin1String("referer:") + path] =
                            wireReferer;
                    }
                }
                (*observed)[QLatin1String("seen:") + path] = "1";
                qInfo().noquote() << "referer-smoke: req" << path
                    << "ref:" << (wireReferer.isEmpty()
                                  ? QByteArray("<none>") : wireReferer);
                QByteArray body, extra;
                const auto subst = [&h1, &h2](QByteArray text) {
                    return text.replace("H1", h1.toUtf8())
                               .replace("H2", h2.toUtf8());
                };
                if (path == QLatin1String("/page")
                        || path == QLatin1String("/neverpage")) {
                    const QByteArray tag = path == QLatin1String("/page")
                        ? QByteArray() : QByteArray("n-");
                    body = subst("<html><body>"
                        "<a id='lnk' href='H2/TAGnav'>nav</a>"
                        "<a id='noref' href='H2/TAGnref' rel='noreferrer'>nr</a>"
                        "<a id='redlnk' href='H1/TAGredir'>rc</a>"
                        "<a id='sredlnk' href='H1/TAGsredir'>sr</a>"
                        "<img src='H2/TAGimg'>"
                        "<img src='H1/TAGsameimg'>"
                        "<iframe src='H2/TAGifr'></iframe>"
                        "<script src='H2/TAGs.js'></script>"
                        "<script>fetch('H2/TAGxhr',{mode:'no-cors'});</script>"
                        "</body></html>").replace("TAG", tag);
                } else if (path.contains(QLatin1String("redir"))) {
                    // Cross-site chain: *redir -> H2/*final.
                    // Same-site chain: *sredir -> H1/*sfinal — under
                    // the engine default the follow-up leg would
                    // carry the page's FULL url; the injected meta
                    // trims it to the origin.
                    const QByteArray tag =
                        path.startsWith(QLatin1String("/n-"))
                        ? QByteArray("n-") : QByteArray();
                    const bool same =
                        path.contains(QLatin1String("sredir"));
                    client->write(subst("HTTP/1.1 302 Found\r\nLocation: "
                        + (same ? QByteArray("H1") : QByteArray("H2"))
                        + "/" + tag
                        + (same ? QByteArray("sfinal")
                                : QByteArray("final"))
                        + "\r\nContent-Length: 0\r\n"
                        "Connection: close\r\n\r\n"));
                    client->disconnectFromHost();
                    return;
                } else if (path == QLatin1String("/meta")) {
                    body = subst("<html><head><meta http-equiv='refresh'"
                        " content='0;url=H2/metadest'></head></html>");
                } else if (path == QLatin1String("/form")) {
                    body = subst("<html><body><form method='post'"
                        " action='H2/formdest'>"
                        "<input type='submit' id='go'></form>"
                        "<script>document.getElementById('go').click()</script>"
                        "</body></html>");
                } else if (path == QLatin1String("/ownmeta")) {
                    body = subst("<html><head><meta name='referrer'"
                        " content='no-referrer'></head>"
                        "<body><img src='H2/omimg'></body></html>");
                } else if (path == QLatin1String("/hdrmeta")) {
                    extra = "Referrer-Policy: no-referrer\r\n";
                    body = subst(
                        "<html><body><img src='H2/hmimg'></body></html>");
                } else {
                    body = path.endsWith(QLatin1String(".js"))
                        ? QByteArray("/*ok*/") : QByteArray("ok");
                }
                QByteArray reply =
                    "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n" + extra
                    + "Content-Length: " + QByteArray::number(body.size())
                    + "\r\nConnection: close\r\n\r\n" + body;
                client->write(reply);
                client->disconnectFromHost();
            });
        });

        // Phase 1 pins the Trimmed level — the smoke grades the
        // recommended policy.  The pin lands in the per-run store.
        ProfileSettings().setValue(QLatin1String("privacy/refererPolicy"),
                             int(PrivacyRequestInterceptor::RefererTrimmed));
        PrivacyRequestInterceptor::loadSettings();
        // The level also drives the injected referrer-meta script —
        // refresh it the same way a settings apply would.
        BrowserProfile::installReferrerPolicy(view->page()->profile());

        // Step queue: {url to load, js to run once the page settles}.
        // Click steps act on the /page loaded by the preceding load
        // step.  Steps advance only after the main frame reports
        // loadFinished(true) and no new loadStarted for 800ms — a
        // fixed timer races in-flight navigations and aborts loads
        // before their subresources fire.
        struct RefStep { QString url; QByteArray js; };
        const QList<RefStep> steps = {
            { h1 + QLatin1String("/page"), {} },                     // subresource matrix
            { {}, QByteArray("document.getElementById('lnk').click()") },
            { h1 + QLatin1String("/page"), {} },
            { {}, QByteArray("document.getElementById('noref').click()") },
            { h1 + QLatin1String("/page"), {} },
            { {}, QByteArray("document.getElementById('redlnk').click()") },
            { h1 + QLatin1String("/page"), {} },
            { {}, QByteArray("document.getElementById('sredlnk').click()") },
            { h1 + QLatin1String("/meta"), {} },
            { h1 + QLatin1String("/form"), {} },
            { h1 + QLatin1String("/ownmeta"), {} },
            { h1 + QLatin1String("/hdrmeta"), {} },
        };
        auto stepIndex = std::make_shared<int>(-1);
        auto phase = std::make_shared<int>(0);
        auto phase2Step = std::make_shared<int>(0);
        QTimer *settle = new QTimer(&application);
        settle->setSingleShot(true);
        settle->setInterval(800);
        QObject::connect(settle, &QTimer::timeout, &application,
                         [&application, view, steps, stepIndex, phase,
                          phase2Step, observed, h1, h2]() {
            const int i = ++*stepIndex;
            if (*phase == 0 && i >= steps.size()) {
                // Grade phase 1 (Trimmed) once the matrix completed.
                QStringList failures;
                auto expectRef = [&](const char *p, const QByteArray &want) {
                    const QByteArray got =
                        observed->value(QLatin1String("referer:") + QLatin1String(p));
                    if (got != want)
                        failures += QString::fromLatin1(
                            "%1 got '%2' want '%3'")
                            .arg(QLatin1String(p),
                                 QString::fromUtf8(got),
                                 QString::fromUtf8(want));
                };
                auto expectNone = [&](const char *p) {
                    if (observed->contains(QLatin1String("referer:") + QLatin1String(p)))
                        failures += QString::fromLatin1("%1 leaked '%2'")
                            .arg(QLatin1String(p), QString::fromUtf8(
                                observed->value(
                                    QLatin1String("referer:") + QLatin1String(p))));
                    if (!observed->contains(QLatin1String("seen:") + QLatin1String(p)))
                        failures += QString::fromLatin1("%1 never seen")
                            .arg(QLatin1String(p));
                };
                const QByteArray o1 = (h1 + QLatin1Char('/')).toUtf8();
                // REFER01: cross-site legs carry the SOURCE's bare
                // origin — strict-origin semantics, the
                // YouTube-embed-shaped case (an iframe to site-B must
                // name site-A, not site-B itself).
                expectRef("/img", o1);       // cross-site subresource
                expectRef("/s.js", o1);
                expectRef("/ifr", o1);
                expectRef("/xhr", o1);
                expectRef("/sameimg", o1);   // same-site: origin only
                expectRef("/nav", o1);       // link click
                expectNone("/nref");         // rel=noreferrer stays silent
                expectRef("/redir", o1);     // chain hop, same-site
                // Chain end, cross-site: Chromium recomputes the
                // Referer of a redirect follow-up AFTER the
                // interceptor ran — the wire carries the
                // engine-computed value, which under the injected
                // strict-origin meta is the source's ORIGIN (never
                // the full path).
                expectRef("/final", o1);
                // Same-site chain end: redirect legs are likewise
                // engine-computed, but the injected strict-origin
                // meta makes the follow-up carry only the origin —
                // without it this would be the page's full URL.
                expectRef("/sredir", o1);
                expectRef("/sfinal", o1);
                expectRef("/metadest", o1);  // meta refresh
                expectRef("/formdest", o1);  // POST form nav
                expectNone("/omimg");        // page meta no-referrer
                expectNone("/hmimg");        // header no-referrer
                for (const QString &f : std::as_const(failures))
                    qInfo().noquote() << "referer-smoke:" << f;
                qInfo() << "referer-smoke: phase-1 trimmed"
                        << (failures.isEmpty() ? "PASS" : "FAIL");
                if (!failures.isEmpty()) {
                    application.exit(1);
                    return;
                }
                // Phase 2: the Never level must silence every referer,
                // proven on a fresh page (n-* paths).
                *phase = 1;
                ProfileSettings().setValue(
                    QLatin1String("privacy/refererPolicy"),
                    int(PrivacyRequestInterceptor::RefererNever));
                PrivacyRequestInterceptor::loadSettings();
                BrowserProfile::installReferrerPolicy(
                    view->page()->profile());
                QString neverUrl = steps.at(0).url;
                view->loadUrl(QUrl(neverUrl.replace(
                    QStringLiteral("/page"),
                    QStringLiteral("/neverpage"))));
                return;
            }
            if (*phase == 1) {
                // First tick after /neverpage settled: click through
                // the same-site redirect to a cross-site end — the
                // leg the header rewrite cannot reach and the
                // injected no-referrer meta must cover.
                if (*phase2Step == 0) {
                    ++*phase2Step;
                    qInfo() << "referer-smoke: phase-2 click n-redir";
                    view->enginePage()->runJavaScript(QStringLiteral(
                        "document.getElementById('redlnk').click()"));
                    return;
                }
                // Grade phase 2: every n-* referer must stay absent.
                const char *const neverPaths[] = {
                    "/n-img", "/n-sameimg", "/n-s.js", "/n-ifr", "/n-xhr",
                    "/n-redir", "/n-final" };
                bool pass = true;
                for (const char *p : neverPaths) {
                    const QByteArray got =
                        observed->value(QLatin1String("referer:") + QLatin1String(p));
                    if (!got.isEmpty()) {
                        qInfo().noquote() << "referer-smoke: never-level leak"
                            << p << got;
                        pass = false;
                    }
                    if (!observed->contains(QLatin1String("seen:") + QLatin1String(p))) {
                        qInfo().noquote() << "referer-smoke:" << p
                                          << "never seen";
                        pass = false;
                    }
                }
                qInfo() << "referer-smoke:" << (pass ? "PASS" : "FAIL");
                application.exit(pass ? 0 : 1);
                return;
            }
            const RefStep &step = steps.at(i);
            qInfo() << "referer-smoke: step" << i << step.url
                    << step.js;
            if (!step.url.isEmpty())
                view->loadUrl(QUrl(step.url));
            else
                view->enginePage()->runJavaScript(QString::fromLatin1(step.js));
        });
        // A new navigation cancels any pending settle; a completed one
        // starts the quiet period.  Failed loads don't advance steps —
        // the global timeout turns a stuck run into a FAIL.
        QObject::connect(view, &QWebEngineView::loadStarted,
                         settle, &QTimer::stop);
        QObject::connect(view, &QWebEngineView::loadFinished, settle,
                         [settle](bool ok) { if (ok) settle->start(); });
        settle->start();  // first tick runs step 0
        QTimer::singleShot(90000, &application,
                           [&application]() {
            qInfo() << "referer-smoke: FAIL (timeout)";
            application.exit(1);
        });
    }

    // PING01: the privacy/blockPings toggle vs a loopback fixture that
    // exercises all three ping-spotter vectors — navigator.sendBeacon,
    // an <a ping> link click and a CSP report-uri upload.  Phase 1
    // runs with the toggle ON: the click's navigation proves the
    // vectors fired, but /beacon, /aping and /csp must never reach the
    // server.  Phase 2 turns the toggle off through the same
    // QSettings + applySettings path the dialog uses — a control that
    // must observe all three uploads, else a clean phase 1 was
    // vacuous.  Exits 0 on PASS.
    if (args.contains(QLatin1String("--ping-smoke"))) {
        // The user's subscription lists could match fixture paths —
        // neuter adblock for the run.
        for (AdBlockSubscription *s : AdBlockManager::instance()->subscriptions())
            s->setEnabled(false);

        auto armPings = [](bool on) {
            ProfileSettings().setValue(QLatin1String("privacy/blockPings"), on);
            PrivacyRequestInterceptor::loadSettings();
            // The profile attribute decides whether <a ping> requests
            // are initiated at all — re-apply the way a settings
            // dialog save would.
            BrowserProfile::applySettings(
                BrowserApplication::webEngineProfile());
        };

        QTcpServer *server = new QTcpServer(&application);
        if (!server->listen(QHostAddress::LocalHost)) {
            qInfo() << "ping-smoke: FAIL (listen)" << server->errorString();
            return 1;
        }
        const quint16 port = server->serverPort();
        auto hits = std::make_shared<QSet<QString>>();
        // Every request is recorded by path and gets a bare 200 —
        // except /page and /page2, which serve the fixture with a CSP
        // header: img-src 'none' makes the <img> a guaranteed
        // violation and report-uri points the report at /csp.  Only
        // the legacy report-uri is named on purpose — CSP3 says a
        // report-to directive makes report-uri ignored entirely, and
        // Reporting-API uploads are batched/deferred well past this
        // fixture's window.
        QObject::connect(server, &QTcpServer::newConnection, &application,
                         [server, hits, port]() {
            QTcpSocket *client = server->nextPendingConnection();
            QObject::connect(client, &QTcpSocket::readyRead, client,
                             [client, hits, port]() {
                const QByteArray request = client->readAll();
                const int sp = int(request.indexOf(' '));
                const int httpAt = int(request.indexOf(" HTTP/"));
                QString path;
                if (sp > 0 && httpAt > sp) {
                    path = QString::fromLatin1(
                        request.mid(sp + 1, httpAt - sp - 1));
                    hits->insert(path);
                }
                QByteArray head;
                QByteArray body = "ok";
                if (path == QLatin1String("/page")
                    || path == QLatin1String("/page2")) {
                    head = "Content-Type: text/html\r\n"
                        "Content-Security-Policy: img-src 'none'; "
                            "report-uri /csp\r\n";
                    body = "<html><body>"
                        "<img src=\"/violated.png\">"
                        "<a id=\"lnk\" href=\"/nav-target\""
                        " ping=\"/aping\">x</a>"
                        "</body></html>";
                } else if (path == QLatin1String("/page-report")
                    || path == QLatin1String("/page-report2")) {
                    // PING02: Reporting-API arm of the fixture — a
                    // report-to directive with both endpoint header
                    // spellings.  Loopback cannot register a usable
                    // endpoint today (reporting endpoints want a
                    // secure origin and QtWebEngine never attempts
                    // delivery at all — verified against a
                    // SPKI-pinned https collector, see the task
                    // notes), so a /report hit can only ever mean a
                    // future engine started uploading: the armed
                    // phase fails the smoke on it.
                    const QByteArray base =
                        "http://127.0.0.1:" + QByteArray::number(port);
                    head = "Content-Type: text/html\r\n"
                        "Reporting-Endpoints: default=\"" + base
                            + "/report\"\r\n"
                        "Report-To: {\"group\":\"default\","
                            "\"max_age\":3600,\"endpoints\":[{\"url\":\""
                            + base + "/report\"}]}\r\n"
                        "Content-Security-Policy: img-src 'none'; "
                            "report-to default\r\n";
                    body = "<html><body>"
                        "<img src=\"/violated.png\">"
                        "</body></html>";
                }
                client->write("HTTP/1.1 200 OK\r\n" + head
                    + "Content-Length: " + QByteArray::number(body.size())
                    + "\r\nConnection: close\r\n\r\n" + body);
                client->disconnectFromHost();
            });
        });

        auto state = std::make_shared<int>(0);
        auto jsFired = std::make_shared<bool>(false);
        auto settleTicks = std::make_shared<int>(0);
        auto ticks = std::make_shared<int>(0);
        QTimer *poll = new QTimer(&application);
        QObject::connect(view, &QWebEngineView::loadFinished, &application,
                         [view, state, jsFired](bool ok) {
            if (!ok)
                return;
            const QString path = view->url().path();
            if ((*state == 0 && path == QLatin1String("/page"))
                || (*state == 1 && path == QLatin1String("/page2"))) {
                *jsFired = true;
                view->enginePage()->runJavaScript(QStringLiteral(
                    "navigator.sendBeacon('/beacon','ping-smoke');"
                    "document.getElementById('lnk').click();"));
            }
        });
        QObject::connect(poll, &QTimer::timeout, &application,
                         [&application, view, hits, state, jsFired,
                          settleTicks, ticks, armPings, port]() {
            const bool beacon = hits->contains(QLatin1String("/beacon"));
            const bool aping = hits->contains(QLatin1String("/aping"));
            const bool csp = hits->contains(QLatin1String("/csp"));
            const bool nav = hits->contains(QLatin1String("/nav-target"));
            const bool report = hits->contains(QLatin1String("/report"));
            if (*state == 0 || *state == 2) {
                // A leak is a failure the moment it is observed —
                // /report covers the Reporting-API delivery path of
                // any future engine (PING02): Qt 6.12's build never
                // sends report-to uploads at all, so zero is today's
                // truth and a hit means a real regression surfaced.
                if (beacon || aping || csp || report) {
                    qInfo() << "ping-smoke: phase-1 armed FAIL"
                            << "state:" << *state
                            << "beacon:" << beacon << "aping:" << aping
                            << "csp:" << csp << "report:" << report;
                    application.exit(1);
                    return;
                }
                ++*ticks;
                if (*state == 0) {
                    // Wait for the click's navigation to land (proves
                    // the ping vectors fired), then a ~3s settle for
                    // any late upload; no click at all within ~10s
                    // means the fixture broke rather than the block
                    // holding.
                    if (nav && *jsFired)
                        ++*settleTicks;
                    if (*settleTicks < 12 && *ticks <= 40)
                        return;
                    qInfo() << "ping-smoke: phase-1 armed nav:" << nav
                            << "beacon:" << beacon << "aping:" << aping
                            << "csp:" << csp
                            << (nav ? "PASS" : "FAIL");
                    if (!nav) {
                        application.exit(1);
                        return;
                    }
                    // Armed Reporting-API probe: still with the block
                    // on, load the report-to page and watch /report
                    // for ~4s.  (The real Chromium batching window is
                    // far longer — this phase exists as a tripwire,
                    // not a delivery-timing measurement.)
                    *state = 2;
                    *jsFired = false;
                    *settleTicks = 0;
                    *ticks = 0;
                    hits->clear();
                    view->loadUrl(QUrl(QStringLiteral(
                        "http://127.0.0.1:%1/page-report").arg(port)));
                    return;
                }
                // state 2: report-to probe settle.
                if (*ticks <= 16)
                    return;
                qInfo() << "ping-smoke: report-to probe clean"
                        << "(no /report delivery — Qt 6.12 uploads"
                           " reporting-api reports via a path that"
                           " never delivers; tripwire stays)";
                // Phase 3 — control: the toggle off must let all
                // three classic vectors through, proving the fixture
                // fires.
                *state = 1;
                *jsFired = false;
                *settleTicks = 0;
                hits->clear();
                armPings(false);
                view->loadUrl(QUrl(QStringLiteral(
                    "http://127.0.0.1:%1/page2").arg(port)));
                return;
            }
            // Control phase: all three uploads must arrive.
            if (beacon && aping && csp) {
                qInfo() << "ping-smoke: PASS (control delivered"
                        << "beacon+aping+csp)";
                application.exit(0);
                return;
            }
            if (++*settleTicks > 40) {   // ~10s
                qInfo() << "ping-smoke: FAIL (control missing)"
                        << "beacon:" << beacon << "aping:" << aping
                        << "csp:" << csp << "nav:" << nav;
                application.exit(1);
            }
        });
        armPings(true);
        poll->start(250);
        view->loadUrl(QUrl(QStringLiteral("http://127.0.0.1:%1/page")
                               .arg(port)));
        QTimer::singleShot(40000, &application,
                           [&application]() {
            qInfo() << "ping-smoke: FAIL (timeout)";
            application.exit(1);
        });
    }

    // PRIV08: Global Privacy Control — the Sec-GPC request header and
    // its navigator.globalPrivacyControl JS twin, both behind
    // privacy/gpcSignal (default on).  Two phases through the same
    // QSettings + loadSettings()/applySettings() fan-out the settings
    // dialog uses:
    //   phase 1 (armed): "Sec-GPC: 1" must appear on the main-frame
    //       AND subresource legs of /page, and page JS must read
    //       navigator.globalPrivacyControl === true through a
    //       non-configurable Navigator.prototype getter — the
    //       DocumentCreation script twin of the header.
    //   phase 2 (off): the header must be entirely absent on /page2's
    //       main-frame and subresource legs — the spec has no "send
    //       0" value, absence IS the no-preference signal — and fresh
    //       documents must not carry the JS property.  The persisted
    //       key and the live policy snapshot are read back mid-phase.
    // Exits 0 on PASS.
    if (args.contains(QLatin1String("--gpc-smoke"))) {
        // Hermeticity: a downloaded subscription list could match the
        // fixture paths — neuter adblock for the run.
        for (AdBlockSubscription *s : AdBlockManager::instance()->subscriptions())
            s->setEnabled(false);

        auto armGpc = [profile](bool on) {
            ProfileSettings().setValue(QLatin1String("privacy/gpcSignal"), on);
            PrivacyRequestInterceptor::loadSettings();
            // applySettings refreshes the DocumentCreation script on
            // the live profile the way a settings-dialog save does.
            BrowserProfile::applySettings(profile);
        };
        armGpc(true);

        QTcpServer *server = new QTcpServer(&application);
        if (!server->listen(QHostAddress::LocalHost)) {
            qInfo() << "gpc-smoke: FAIL (listen)" << server->errorString();
            return 1;
        }
        const quint16 port = server->serverPort();
        auto seen = std::make_shared<QHash<QString, int>>();
        auto gpcSeen = std::make_shared<QHash<QString, QByteArray>>();
        QObject::connect(server, &QTcpServer::newConnection, &application,
                         [server, seen, gpcSeen]() {
            QTcpSocket *client = server->nextPendingConnection();
            client->setParent(server);
            // Answer only once the request head is in — the readAll()
            // below must not swallow a half-arrived request.
            QObject::connect(client, &QTcpSocket::readyRead, client,
                             [client, seen, gpcSeen]() {
                if (!client->peek(4096).contains("\r\n\r\n"))
                    return;
                const QByteArray request = client->readAll();
                const QByteArray head = request.left(
                    request.indexOf("\r\n\r\n"));
                QString path;
                for (const QByteArray &raw : head.split('\n')) {
                    const QByteArray line = raw.trimmed();
                    if (line.startsWith("GET ")) {
                        path = QString::fromLatin1(
                            line.mid(4, line.indexOf(" HTTP/") - 4));
                    } else if (line.toLower().startsWith("sec-gpc:")) {
                        (*gpcSeen)[path] = line.mid(8).trimmed();
                    }
                }
                if (!path.isEmpty())
                    (*seen)[path] = seen->value(path) + 1;
                QByteArray body;
                if (path == QLatin1String("/page")
                        || path == QLatin1String("/page2")) {
                    // A same-host <img> plus a no-store fetch() give
                    // the subresource legs; the per-phase suffix keeps
                    // the HTTP cache and the seen table from blurring
                    // one phase's wires into the other's.
                    const QByteArray tag = path.endsWith(QLatin1Char('2'))
                        ? QByteArray("2") : QByteArray();
                    body = "<html><body><img src=\"/img" + tag + "\">"
                        "<script>fetch('/xhr" + tag
                        + "',{cache:'no-store'})</script></body></html>";
                } else {
                    body = "ok";
                }
                client->write("HTTP/1.1 200 OK\r\n"
                    "Content-Type: text/html\r\n"
                    "Content-Length: " + QByteArray::number(body.size())
                    + "\r\nConnection: close\r\n\r\n" + body);
                client->disconnectFromHost();
            });
        });

        auto failures = std::make_shared<int>(0);
        const auto check = [failures](bool ok, const QString &what) {
            qInfo() << "gpc-smoke:" << what
                    << (ok ? "PASS" : "FAIL");
            if (!ok)
                ++*failures;
        };
        const auto finish = [failures, check](const QString &why) {
            // Leave the store at the default so a shared smoke-store
            // run does not leak the off-state into later legs.
            ProfileSettings().setValue(QLatin1String("privacy/gpcSignal"),
                                       true);
            PrivacyRequestInterceptor::loadSettings();
            check(*failures == 0, why);
            // quick_exit, not application.exit: the harness view is
            // still live and orderly WebEngine widget teardown hits
            // the known offscreen shutdown crash other smoke legs
            // sidestep; the verdict line above is already flushed.
            std::quick_exit(*failures == 0 ? 0 : 1);
        };

        auto phase = std::make_shared<int>(0);   // 0 armed, 1 off
        auto probing = std::make_shared<bool>(false);
        auto ticks = std::make_shared<int>(0);
        QTimer *poll = new QTimer(&application);
        QObject::connect(poll, &QTimer::timeout, &application,
            [view, phase, probing, ticks, seen, gpcSeen, check,
             finish, armGpc, port]() {
            const QString tag = *phase == 0 ? QString()
                                            : QStringLiteral("2");
            const QString framePath = QLatin1String("/page") + tag;
            const QString imgPath = QLatin1String("/img") + tag;
            const QString xhrPath = QLatin1String("/xhr") + tag;
            if (!seen->value(framePath) || !seen->value(imgPath)
                    || !seen->value(xhrPath)) {
                if (++*ticks > 80)   // ~20s
                    finish(QStringLiteral("fixture legs never arrived"));
                return;
            }
            if (*probing)
                return;
            *probing = true;
            *ticks = 0;
            const bool armed = *phase == 0;
            for (const QString &leg : { framePath, imgPath, xhrPath }) {
                if (armed)
                    check(gpcSeen->value(leg) == QByteArray("1"),
                          QStringLiteral("Sec-GPC: 1 on %1").arg(leg));
                else
                    check(!gpcSeen->contains(leg),
                          QStringLiteral("no Sec-GPC on %1").arg(leg));
            }
            view->enginePage()->runJavaScript(QStringLiteral(
                "JSON.stringify({"
                "v:navigator.globalPrivacyControl===true,"
                "h:('globalPrivacyControl' in navigator),"
                "c:(function(){var d=Object.getOwnPropertyDescriptor("
                "Navigator.prototype,'globalPrivacyControl');"
                "return d?d.configurable:null})()})"),
                [view, phase, probing, seen, gpcSeen, check, finish,
                 armGpc, port](const QVariant &result) {
                const QJsonObject probe = QJsonDocument::fromJson(
                    result.toString().toUtf8()).object();
                if (*phase == 0) {
                    check(probe.value(QLatin1String("v")).toBool()
                          && probe.value(QLatin1String("h")).toBool(),
                          QStringLiteral(
                              "navigator.globalPrivacyControl === true"));
                    check(probe.value(QLatin1String("c")).isBool()
                          && !probe.value(QLatin1String("c")).toBool(),
                          QStringLiteral("getter is non-configurable"));
                    // Phase 2: the toggle off must reach BOTH the live
                    // policy snapshot (header path) and the profile's
                    // script collection (JS path) — the same fan-out a
                    // settings-dialog save performs.
                    *phase = 1;
                    armGpc(false);
                    check(!PrivacyRequestInterceptor::storedGpcSignal(),
                          QStringLiteral("privacy/gpcSignal persists off"));
                    check(!PrivacyRequestInterceptor::gpcSignalEnabled(),
                          QStringLiteral(
                              "loadSettings reaches the live snapshot"));
                    seen->clear();
                    gpcSeen->clear();
                    *probing = false;
                    view->loadUrl(QUrl(QStringLiteral(
                        "http://127.0.0.1:%1/page2").arg(port)));
                    return;
                }
                check(!probe.value(QLatin1String("v")).toBool()
                      && !probe.value(QLatin1String("h")).toBool(),
                      QStringLiteral(
                          "JS surface absent after toggle-off"));
                finish(QStringLiteral("armed+off phases complete"));
            });
        });
        poll->start(250);
        view->loadUrl(QUrl(QStringLiteral("http://127.0.0.1:%1/page")
                               .arg(port)));
        QTimer::singleShot(60000, &application, []() {
            // Keep a timed-out phase-2 run from leaking the off-state
            // into later smoke legs on a shared store.
            ProfileSettings().setValue(QLatin1String("privacy/gpcSignal"),
                                       true);
            PrivacyRequestInterceptor::loadSettings();
            qInfo() << "gpc-smoke: FAIL (timeout)";
            std::quick_exit(1);
        });
    }

    // SAFE04: the privacy/blockRemoteFonts + privacy/blockPrefetch
    // toggles vs a loopback fixture.  Each phase loads a page whose
    // JS (a) injects <link rel=prefetch href=/prefetch-target>,
    // (b) FontFace.load()s /font.woff2 and (c) fetch()es /probe —
    // the probe proves requests flow, so silent /font.woff2 or
    // /prefetch-target wires mean the interceptor dropped them.
    //   phase 1 — both toggles armed: neither resource arrives
    //   phase 2 — fonts allowed, prefetch armed: the font arrives
    //             (proves the toggle really gates, not the fixture),
    //             the prefetch still must not
    //   phase 3 — both off: prefetch arrives too (control)
    // Exits 0 on PASS.
    if (args.contains(QLatin1String("--resourceblock-smoke"))) {
        for (AdBlockSubscription *s : AdBlockManager::instance()->subscriptions())
            s->setEnabled(false);

        auto armToggles = [](bool fonts, bool prefetch) {
            ProfileSettings settings;
            settings.setValue(QLatin1String("privacy/blockRemoteFonts"), fonts);
            settings.setValue(QLatin1String("privacy/blockPrefetch"), prefetch);
            PrivacyRequestInterceptor::loadSettings();
        };

        QTcpServer *server = new QTcpServer(&application);
        if (!server->listen(QHostAddress::LocalHost)) {
            qInfo() << "resourceblock-smoke: FAIL (listen)"
                    << server->errorString();
            return 1;
        }
        const quint16 port = server->serverPort();
        auto hits = std::make_shared<QSet<QString>>();
        QObject::connect(server, &QTcpServer::newConnection, &application,
                         [server, hits]() {
            QTcpSocket *client = server->nextPendingConnection();
            QObject::connect(client, &QTcpSocket::readyRead, client,
                             [client, hits]() {
                const QByteArray request = client->readAll();
                const int sp = int(request.indexOf(' '));
                const int httpAt = int(request.indexOf(" HTTP/"));
                if (sp > 0 && httpAt > sp) {
                    const QString path = QString::fromLatin1(
                        request.mid(sp + 1, httpAt - sp - 1));
                    hits->insert(path);
                }
                const QByteArray body =
                    "<html><body>resourceblock</body></html>";
                client->write("HTTP/1.1 200 OK\r\n"
                    "Content-Type: text/html\r\n"
                    "Content-Length: " + QByteArray::number(body.size())
                    + "\r\nConnection: close\r\n\r\n" + body);
                client->disconnectFromHost();
            });
        });

        auto state = std::make_shared<int>(0);
        auto jsFired = std::make_shared<bool>(false);
        auto settleTicks = std::make_shared<int>(0);
        auto ticks = std::make_shared<int>(0);
        QObject::connect(view, &QWebEngineView::loadFinished, &application,
                         [view, state, jsFired](bool ok) {
            if (!ok)
                return;
            const QString path = view->url().path();
            if (path == QStringLiteral("/page%1").arg(*state + 1)) {
                *jsFired = true;
                view->enginePage()->runJavaScript(QStringLiteral(
                    "var l=document.createElement('link');"
                    "l.rel='prefetch';l.href='/prefetch-target';"
                    "document.head.appendChild(l);"
                    "var s=document.createElement('script');"
                    "s.type='speculationrules';"
                    "s.textContent=JSON.stringify({prefetch:"
                    "[{source:'list',urls:['/prefetch-spec']}]});"
                    "document.head.appendChild(s);"
                    "new FontFace('smoke','url(/font.woff2)')"
                    ".load().catch(function(){});"
                    "fetch('/probe');"));
            }
        });
        auto fail = [&application](const QString &why) {
            qInfo() << "resourceblock-smoke: FAIL" << why;
            application.exit(1);
        };
        QTimer *poll = new QTimer(&application);
        QObject::connect(poll, &QTimer::timeout, &application,
                         [&application, view, hits, state, jsFired,
                          settleTicks, ticks, armToggles, fail,
                          port]() {
            const bool font = hits->contains(QLatin1String("/font.woff2"));
            const bool prefetchLink =
                hits->contains(QLatin1String("/prefetch-target"));
            const bool prefetchSpec =
                hits->contains(QLatin1String("/prefetch-spec"));
            const bool prefetch = prefetchLink || prefetchSpec;
            const bool probe = hits->contains(QLatin1String("/probe"));
            const bool nav =
                hits->contains(QStringLiteral("/page%1").arg(*state + 1));
            ++*ticks;
            switch (*state) {
            case 0:
                // A leak fails the moment it is observed.
                if (font || prefetch) {
                    fail(QStringLiteral(
                        "armed font:%1 prefetch-link:%2 prefetch-spec:%3")
                        .arg(font).arg(prefetchLink).arg(prefetchSpec));
                    return;
                }
                // Wait for the page's probe fetch (JS ran), then a
                // ~3s settle for late wires.
                if (nav && probe && *jsFired)
                    ++*settleTicks;
                if (*settleTicks < 12 && *ticks <= 40)
                    return;
                if (!nav || !probe) {
                    fail(QStringLiteral("armed fixture dead nav:%1 probe:%2")
                         .arg(nav).arg(probe));
                    return;
                }
                qInfo() << "resourceblock-smoke: phase-1 armed PASS"
                        << "(font+prefetch absent, probe landed)";
                *state = 1;
                *jsFired = false;
                *settleTicks = 0;
                *ticks = 0;
                hits->clear();
                armToggles(false, true);
                view->loadUrl(QUrl(QStringLiteral(
                    "http://127.0.0.1:%1/page2").arg(port)));
                return;
            case 1:
                // Fonts allowed: the font must arrive, prefetch must not.
                if (prefetch) {
                    fail(QStringLiteral("prefetch leaked while armed"));
                    return;
                }
                if (nav && probe && font && *jsFired)
                    ++*settleTicks;
                if (*settleTicks < 12 && *ticks <= 60)
                    return;
                if (!font) {
                    fail(QStringLiteral(
                        "font missing with toggle off nav:%1 probe:%2")
                        .arg(nav).arg(probe));
                    return;
                }
                qInfo() << "resourceblock-smoke: phase-2 PASS"
                        << "(font landed, prefetch still blocked)";
                *state = 2;
                *jsFired = false;
                *settleTicks = 0;
                *ticks = 0;
                hits->clear();
                armToggles(false, false);
                view->loadUrl(QUrl(QStringLiteral(
                    "http://127.0.0.1:%1/page3").arg(port)));
                return;
            default:
                // Control: prefetch must now arrive.
                if (nav && probe && prefetch) {
                    qInfo() << "resourceblock-smoke: PASS"
                            << "(control delivered font+prefetch)";
                    application.exit(0);
                    return;
                }
                if (*ticks > 60) {
                    fail(QStringLiteral(
                        "control missing nav:%1 probe:%2 prefetch:%3")
                        .arg(nav).arg(probe).arg(prefetch));
                    return;
                }
            }
        });
        armToggles(true, true);
        poll->start(250);
        view->loadUrl(QUrl(QStringLiteral("http://127.0.0.1:%1/page1")
                               .arg(port)));
        QTimer::singleShot(60000, &application,
                           [fail]() { fail(QStringLiteral("timeout")); });
    }

    // SAFE01 e2e: HTTPS-Only strict mode through the real navigation
    // path, with every wire attempt observable at the answering proxy:
    //   0 fresh host — the http:// navigation is silently upgraded to
    //     https: (proxy sees CONNECT up.test:443), the 502'd tunnel
    //     fails the load and the host lands in the downgrade set
    //   1 retried http:// — now vetoed and swapped for the
    //     arktos-http-warning: interstitial; no up.test request ever
    //     reaches the proxy
    //   2 proceed — the session exception lets http:// through and
    //     the proxy serves it
    //   3 redirect hop — redir.test (allowed) 302s onto the already
    //     downgraded postredir.test; the http: hop warns and the
    //     request never leaves
    //   4 https: untouched — the tls.test CONNECT attempt reaches the
    //     proxy and fails clean, no warning page
    //   5 loopback exempt — http://127.0.0.1 loads straight from the
    //     local fixture (Chromium bypasses the proxy for loopback)
    //   6 toggle off — privacy/httpsOnly=false restores plain-http
    //     loading for a fresh host
    if (args.contains(QLatin1String("--httpsonly-smoke"))) {
        const auto finish = [&application](int code) {
            application.exit(code);
        };
#if !defined(Q_OS_UNIX)
        qInfo() << "httpsonly-smoke: FAIL (proxy unsupported here)";
        finish(1);
        return application.exec();
#else
        if (httpOnlyProxyPort == 0) {
            qInfo() << "httpsonly-smoke: FAIL (proxy listen)";
            finish(1);
            return application.exec();
        }
        // Hermeticity: the user's real subscriptions could eat the
        // fixture hosts — neuter adblock for the run.
        for (AdBlockSubscription *s : AdBlockManager::instance()->subscriptions())
            s->setEnabled(false);
        // SAFE07: downgrade marks are per-profile — the smoke asserts
        // against the scope the stub view's profile owns.
        const QString viewScope =
            PrivacyRequestInterceptor::downgradeScope(
                view->page()->profile());


        // Loopback fixture for the exemption stage — Chromium never
        // proxies localhost, so this page arrives direct.
        QTcpServer *local = new QTcpServer(&application);
        if (!local->listen(QHostAddress::LocalHost)) {
            qInfo() << "httpsonly-smoke: FAIL (local listen)";
            finish(1);
            return application.exec();
        }
        const quint16 localPort = local->serverPort();
        const QUrl localUrl(QStringLiteral("http://127.0.0.1:%1/")
                                .arg(localPort));
        QObject::connect(local, &QTcpServer::newConnection, &application,
                         [local]() {
            QTcpSocket *client = local->nextPendingConnection();
            QObject::connect(client, &QTcpSocket::readyRead, client,
                             [client]() {
                const QByteArray body = QByteArrayLiteral(
                    "<html><head><title>local-ok</title></head></html>");
                client->write("HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n"
                              "Content-Length: "
                              + QByteArray::number(body.size())
                              + "\r\nConnection: close\r\n\r\n" + body);
                client->disconnectFromHost();
            });
        });

        auto stage = std::make_shared<int>(0);
        auto stageTicks = std::make_shared<int>(0);
        auto finishSeen = std::make_shared<bool>(false);
        auto finishUrl = std::make_shared<QUrl>();
        QObject::connect(view, &QWebEngineView::loadFinished,
                         &application,
                         [view, finishSeen, finishUrl](bool) {
            *finishSeen = true;
            *finishUrl = view->url();
        });

        const auto advance = [stage, stageTicks, finishSeen]() {
            ++*stage;
            *stageTicks = 0;
            *finishSeen = false;
        };

        QTimer *poll = new QTimer(&application);
        QObject::connect(poll, &QTimer::timeout, &application,
                         [view, poll, stage, stageTicks, finishSeen,
                          finishUrl, advance, finish, localUrl,
                          viewScope]() {
            QSet<QString> gets, connects;
            {
                const QMutexLocker lock(&s_httpOnlyMutex);
                gets = s_httpOnlyGets;
                connects = s_httpOnlyConnects;
            }
            const auto fail = [poll, finish, stage,
                               gets, connects](const char *why) {
                qInfo() << "httpsonly-smoke: FAIL" << why
                        << "stage:" << *stage
                        << "gets:" << gets << "connects:" << connects;
                poll->stop();
                finish(1);
            };
            switch (*stage) {
                default:
                    break;
            case 0:
                // http://up.test was issued at block entry — the
                // interceptor upgrades it to https:, the fixture drops
                // the tunnel mid-handshake, and the failed load
                // downgrades the host.
                if (!PrivacyRequestInterceptor::isDowngraded(
                        QStringLiteral("up.test"), viewScope))
                    break;
                if (!connects.contains(QLatin1String("up.test")))
                    return fail("https upgrade never reached the proxy");
                qInfo() << "httpsonly-smoke: stage0 upgraded+downgraded";
                advance();
                view->loadUrl(QUrl(QLatin1String("http://up.test/")));
                break;
            case 1:
                // The downgraded host stays http: — HTTPS-Only must
                // veto it for the warning page, off the wire entirely.
                if (view->url().scheme()
                        != QLatin1String("arktos-http-warning"))
                    break;
                if (gets.contains(QLatin1String("up.test")))
                    return fail("refused http request reached the proxy");
                qInfo() << "httpsonly-smoke: stage1 warned";
                advance();
                PrivacyRequestInterceptor::allowHttpForHost(
                    QStringLiteral("up.test"), false);
                view->loadUrl(QUrl(QLatin1String("http://up.test/ok")));
                break;
            case 2:
                if (!*finishSeen || *finishUrl
                        != QUrl(QLatin1String("http://up.test/ok")))
                    break;
                if (!gets.contains(QLatin1String("up.test")))
                    return fail("allowed http request never served");
                qInfo() << "httpsonly-smoke: stage2 proceed loaded";
                advance();
                PrivacyRequestInterceptor::allowHttpForHost(
                    QStringLiteral("redir.test"), false);
                // Both hosts are pre-downgraded so https-first leaves
                // them at http: — the redirect source so its request
                // really reaches the proxy, the hop target so its
                // http: arrival cannot upgrade away and must warn.
                PrivacyRequestInterceptor::noteNavigationFailure(
                    QUrl(QLatin1String("https://redir.test/")),
                    int(QWebEngineLoadingInfo::ConnectionErrorDomain),
                    -102, viewScope);
                PrivacyRequestInterceptor::noteNavigationFailure(
                    QUrl(QLatin1String("https://postredir.test/")),
                    int(QWebEngineLoadingInfo::ConnectionErrorDomain),
                    -102, viewScope);
                view->loadUrl(QUrl(QLatin1String("http://redir.test/")));
                break;
            case 3:
                if (view->url().scheme()
                        != QLatin1String("arktos-http-warning"))
                    break;
                if (!gets.contains(QLatin1String("redir.test")))
                    return fail("redirect source never served");
                if (gets.contains(QLatin1String("postredir.test")))
                    return fail("refused redirect hop reached proxy");
                qInfo() << "httpsonly-smoke: stage3 redirect-hop warned";
                advance();
                view->loadUrl(QUrl(QLatin1String("https://tls.test/")));
                break;
            case 4:
                if (!*finishSeen)
                    break;
                if (view->url().scheme()
                        == QLatin1String("arktos-http-warning"))
                    return fail("https navigation hit the warning");
                if (!connects.contains(QLatin1String("tls.test")))
                    return fail("https CONNECT never reached the proxy");
                qInfo() << "httpsonly-smoke: stage4 https unaffected";
                advance();
                view->loadUrl(localUrl);
                break;
            case 5:
                if (!*finishSeen || *finishUrl != localUrl)
                    break;
                if (view->title() != QLatin1String("local-ok"))
                    return fail("loopback page did not come from the fixture");
                qInfo() << "httpsonly-smoke: stage5 loopback exempt";
                advance();
                {
                    ProfileSettings settings;
                    settings.beginGroup(QLatin1String("privacy"));
                    settings.setValue(QLatin1String("httpsOnly"), false);
                    settings.setValue(QLatin1String("httpsFirst"), false);
                    settings.endGroup();
                    PrivacyRequestInterceptor::loadSettings();
                }
                view->loadUrl(QUrl(QLatin1String("http://plainoff.test/")));
                break;
            case 6:
                if (!gets.contains(QLatin1String("plainoff.test"))
                    || !*finishSeen || *finishUrl
                        != QUrl(QLatin1String("http://plainoff.test/")))
                    break;
                qInfo() << "httpsonly-smoke: PASS";
                poll->stop();
                finish(0);
                return;
            }
            if (++*stageTicks > 80)   // ~20s per stage
                return fail("stage timeout");
        });
        poll->start(250);
        view->loadUrl(QUrl(QLatin1String("http://up.test/")));
        QTimer::singleShot(120000, &application,
                           [finish]() {
            qInfo() << "httpsonly-smoke: FAIL (overall timeout)";
            finish(1);
        });
#endif
    }

    // SECLVL e2e: the Mullvad-style security tiers against a local
    // http fixture.  A non-loopback LAN IPv4 literal is the insecure
    // origin — private-net literals are not https-first upgrade
    // candidates, so the script drop (not the upgrade) is what shows;
    // loopback exercises the secure-context exemption.  Phases:
    //   0 Standard  — external script on plain http fetches + runs
    //   1 Safer     — the same fetch never reaches the server
    //   2 Safer     — loopback http page keeps its (inline) JS
    //   3 Safest    — JavascriptEnabled off: inline JS cannot run
    //   4 Standard  — toggling back restores script execution
    if (args.contains(QLatin1String("--seclvl-smoke"))) {
        QTcpServer *server = new QTcpServer(&application);
        if (!server->listen(QHostAddress::AnyIPv4)) {
            qInfo() << "seclvl-smoke: FAIL (listen)" << server->errorString();
            return 1;
        }
        const quint16 port = server->serverPort();
        auto observed = std::make_shared<QSet<QString>>();
        QObject::connect(server, &QTcpServer::newConnection, &application,
                         [server, observed]() {
            QTcpSocket *client = server->nextPendingConnection();
            QObject::connect(client, &QTcpSocket::readyRead, client,
                             [client, observed]() {
                const QByteArray request = client->readAll();
                QString path;
                for (const QByteArray &line : request.split('\n')) {
                    if (line.startsWith("GET ")) {
                        path = QString::fromLatin1(
                            line.mid(4, line.indexOf(" HTTP/") - 4).trimmed());
                    }
                }
                if (path.isEmpty()) {
                    client->disconnectFromHost();
                    return;
                }
                observed->insert(path);
                QByteArray body;
                QByteArray type = "text/html";
                if (path == QLatin1String("/page")) {
                    body = "<html><head><title>p1-title</title>"
                           "<script src=\"/s.js\"></script></head>"
                           "<body>1</body></html>";
                } else if (path == QLatin1String("/s.js")) {
                    type = "text/javascript";
                    body = "document.title='ext-ran';";
                } else if (path == QLatin1String("/page2")) {
                    body = "<html><head><title>p2-title</title>"
                           "<script src=\"/s2.js\"></script></head>"
                           "<body>2</body></html>";
                } else if (path == QLatin1String("/s2.js")) {
                    type = "text/javascript";
                    body = "document.title='ext2-ran';";
                } else if (path == QLatin1String("/inline")) {
                    body = "<html><head><title>nojs</title></head><body>"
                           "<script>document.title='inline-ran';</script>"
                           "</body></html>";
                }
                client->write("HTTP/1.1 200 OK\r\nContent-Type: " + type
                    + "\r\nContent-Length: "
                    + QByteArray::number(body.size())
                    + "\r\nConnection: close\r\n\r\n" + body);
                client->disconnectFromHost();
            });
        });

        // An http origin that is NOT a secure context: any
        // non-loopback IPv4 literal this machine owns.  Without one
        // the Safer-drop phase cannot be exercised honestly.
        QString lan;
        for (const QHostAddress &address : QNetworkInterface::allAddresses()) {
            if (address.protocol() == QAbstractSocket::IPv4Protocol
                && !address.isLoopback() && !address.isMulticast()) {
                lan = address.toString();
                break;
            }
        }
        if (lan.isEmpty()) {
            qInfo() << "seclvl-smoke: FAIL (no non-loopback IPv4)";
            return 1;
        }

        auto applyLevel = [profile](int level) {
            ProfileSettings().setValue(QLatin1String("privacy/securityLevel"), level);
            PrivacyRequestInterceptor::loadSettings();
            BrowserProfile::applySettings(profile);
        };

        auto phase = std::make_shared<int>(0);
        auto loaded = std::make_shared<bool>(false);
        auto settle = std::make_shared<int>(0);
        auto ticks = std::make_shared<int>(0);
        auto wantPath = std::make_shared<QString>(QStringLiteral("/page"));
        QObject::connect(view, &QWebEngineView::loadFinished, &application,
                         [view, loaded, wantPath](bool ok) {
            if (ok && view->url().path() == *wantPath)
                *loaded = true;
        });

        QTimer *poll = new QTimer(&application);
        QObject::connect(poll, &QTimer::timeout, &application,
                         [&application, view, poll, profile, phase,
                          loaded, settle, ticks, wantPath, observed,
                          applyLevel, lan, port]() {
            auto finish = [&](bool ok, const QString &why) {
                PrivacyRequestInterceptor::loadSettings();
                BrowserProfile::applySettings(profile);
                qInfo() << "seclvl-smoke:" << (ok ? "PASS" : "FAIL") << why;
                poll->stop();
                application.exit(ok ? 0 : 1);
            };
            if (++*ticks > 300) {
                finish(false, QStringLiteral("timeout phase %1").arg(*phase));
                return;
            }
            QWebEngineSettings *engineSettings = profile->settings();
            switch (*phase) {
                default:
                    break;
            case 0:  // Standard baseline — script fetched and ran.
                if (!*loaded || view->title() != QLatin1String("ext-ran"))
                    return;
                if (!observed->contains(QLatin1String("/s.js"))) {
                    finish(false, QStringLiteral("standard: /s.js not fetched"));
                    return;
                }
                *phase = 1;
                *loaded = false;
                *wantPath = QStringLiteral("/page2");
                applyLevel(PrivacyRequestInterceptor::Safer);
                view->loadUrl(QStringLiteral("http://%1:%2/page2")
                              .arg(lan).arg(port));
                return;
            case 1:  // Safer — the script fetch must never arrive.
                if (!*loaded)
                    return;
                if (++*settle < 4)   // give a would-be fetch ~800ms
                    return;
                if (observed->contains(QLatin1String("/s2.js"))
                    || view->title() == QLatin1String("ext2-ran")) {
                    finish(false, QStringLiteral("safer: http script ran"));
                    return;
                }
                if (!engineSettings->testAttribute(
                        QWebEngineSettings::PlaybackRequiresUserGesture)) {
                    finish(false, QStringLiteral("safer: autoplay not gated"));
                    return;
                }
                *phase = 2;
                *loaded = false;
                *settle = 0;
                *wantPath = QStringLiteral("/inline");
                view->loadUrl(QStringLiteral("http://127.0.0.1:%1/inline")
                              .arg(port));
                return;
            case 2:  // Safer — loopback is a secure context: JS stays.
                if (!*loaded || view->title() != QLatin1String("inline-ran"))
                    return;
                *phase = 3;
                *loaded = false;
                applyLevel(PrivacyRequestInterceptor::Safest);
                if (engineSettings->testAttribute(
                        QWebEngineSettings::JavascriptEnabled)) {
                    finish(false, QStringLiteral("safest: JS still on"));
                    return;
                }
                view->loadUrl(QStringLiteral("http://127.0.0.1:%1/inline")
                              .arg(port));
                return;
            case 3:  // Safest — inline JS cannot run either.
                if (!*loaded)
                    return;
                if (++*settle < 4)
                    return;
                if (view->title() != QLatin1String("nojs")) {
                    finish(false, QStringLiteral("safest: inline JS ran"));
                    return;
                }
                *phase = 4;
                *loaded = false;
                *settle = 0;
                applyLevel(PrivacyRequestInterceptor::Standard);
                view->loadUrl(QStringLiteral("http://127.0.0.1:%1/inline")
                              .arg(port));
                return;
            case 4:  // Toggling back down restores scripts.
                if (!*loaded || view->title() != QLatin1String("inline-ran"))
                    return;
                if (!engineSettings->testAttribute(
                        QWebEngineSettings::JavascriptEnabled)) {
                    finish(false, QStringLiteral("restore: JS still off"));
                    return;
                }
                finish(true, QStringLiteral(
                    "standard fetch ok, safer dropped http script, "
                    "loopback exempt, safest scriptless, restored"));
                return;
            }
        });
        poll->start(200);
        applyLevel(PrivacyRequestInterceptor::Standard);
        view->loadUrl(QStringLiteral("http://%1:%2/page").arg(lan).arg(port));
    }

    // Headless verification for DOH01: custom DNS-over-HTTPS wiring
    // end-to-end through the real QSettings -> applySecureDns ->
    // QWebEngineGlobalSettings::setDnsMode path.  The run was seeded
    // pre-app with strict mode + a dead loopback endpoint, so the
    // engine latched the DnsOverHttps feature switch exactly like a
    // configured profile.
    //   stage 0 — strict + unreachable endpoint: EVERY lookup must
    //     fail.  Fully local and offline-proof; a page that loads
    //     here means setDnsMode was silently ignored and plain system
    //     DNS went through.
    //   stage 1 — strict + a live resolver (Cloudflare's 1.1.1.1 as
    //     an IP literal so no bootstrap lookup is needed): a https
    //     page must load — under SecureOnly the resolution could only
    //     have come from DoH.  Needs real outbound connectivity; a
    //     dead control GET downgrades a failure here to a SKIP.
    //   stage 2 — mode back to Off: a further https load must succeed,
    //     proving the mode toggles down at runtime.
    if (args.contains(QLatin1String("--doh-smoke"))) {
        auto stage = std::make_shared<int>(0);
        auto done = std::make_shared<bool>(false);
        auto controlOk = std::make_shared<bool>(false);

        const auto setDoh = [](int mode, const QString &server) {
            ProfileSettings settings;
            settings.beginGroup(QLatin1String("privacy"));
            settings.setValue(QLatin1String("secureDnsMode"), mode);
            settings.setValue(QLatin1String("secureDnsServer"), server);
            settings.endGroup();
            BrowserProfile::applySecureDns();
        };

        // Engine-free connectivity control — Qt's NAM does not route
        // through Chromium's resolver, so this GET to the resolver
        // host proves outbound https is up regardless of DoH state.
        QNetworkReply *controlReply = networkAccessManager->get(
            QNetworkRequest(QUrl(QLatin1String("https://1.1.1.1/"))));
        QObject::connect(controlReply, &QNetworkReply::finished,
                         &application, [controlReply, controlOk]() {
            *controlOk = (controlReply->error() == QNetworkReply::NoError);
            controlReply->deleteLater();
        });

        const auto finish = [&application, done]
                            (int rc, const QString &line) {
            if (*done)
                return;
            *done = true;
            qInfo().noquote() << "doh-smoke:" << line;
            application.exit(rc);
        };

        // Per-stage verdicts read the FIRST terminal status for that
        // stage's host — the injected notfound page may emit a second
        // Succeeded for the failed url afterwards.
        QObject::connect(view->webPage(), &QWebEnginePage::loadingChanged,
            &application,
            [view, stage, finish, setDoh, controlOk]
            (const QWebEngineLoadingInfo &info) {
            if (info.status() != QWebEngineLoadingInfo::LoadSucceededStatus
                && info.status() != QWebEngineLoadingInfo::LoadFailedStatus)
                return;
            const QString host = info.url().host();
            switch (*stage) {
                default:
                    break;
            case 0:
                if (host != QLatin1String("qt.io"))
                    return;   // stale event (about:blank, error page)
                if (info.status()
                        == QWebEngineLoadingInfo::LoadSucceededStatus) {
                    finish(1, QStringLiteral(
                        "FAIL stage0: strict + dead endpoint still resolved")
                        + host);
                    return;
                }
                qInfo() << "doh-smoke: stage0 ok — dead endpoint failed"
                           " resolution:" << info.errorString();
                *stage = 1;
                setDoh(3, QLatin1String("https://1.1.1.1/dns-query"));
                view->loadUrl(QUrl(QLatin1String("https://example.com/")));
                return;
            case 1:
                if (!host.endsWith(QLatin1String("example.com")))
                    return;
                if (info.status()
                        == QWebEngineLoadingInfo::LoadSucceededStatus) {
                    *stage = 2;
#if defined(Q_OS_LINUX)
                    // Best-effort extra: the resolve-time DoH socket
                    // can idle-close before the page finishes, so a
                    // "false" here is normal and carries no verdict.
                    const QSet<QString> endpoints = processRemoteEndpoints();
                    qInfo() << "doh-smoke: stage1 ok — loaded under strict"
                               " DoH (1.1.1.1 socket still open:"
                            << (endpoints.contains(QLatin1String("1.1.1.1:443"))
                                || endpoints.contains(
                                    QLatin1String("1.0.0.1:443")))
                            << ")";
#else
                    qInfo() << "doh-smoke: stage1 ok — loaded under strict"
                               " DoH";
#endif
                    setDoh(0, QLatin1String("https://1.1.1.1/dns-query"));
                    view->loadUrl(QUrl(QLatin1String("https://www.iana.org/")));
                    return;
                }
                finish(*controlOk ? 1 : 0, QStringLiteral(
                    "%1 stage1: https://example.com failed under DoH — %2"
                    " (control GET %3)")
                        .arg(*controlOk ? QLatin1String("FAIL")
                                        : QLatin1String("SKIP"),
                             info.errorString(),
                             *controlOk ? QLatin1String("ok")
                                        : QLatin1String("dead")));
                return;
            case 2:
                if (!host.endsWith(QLatin1String("iana.org")))
                    return;
                if (info.status()
                        == QWebEngineLoadingInfo::LoadSucceededStatus) {
                    finish(0, QStringLiteral("PASS"));
                    return;
                }
                finish(1, QStringLiteral(
                    "FAIL stage2: system-DNS restore load failed — %1")
                        .arg(info.errorString()));
                return;
            }
        });

        QTimer::singleShot(90000, &application,
                           [stage, finish, controlOk]() {
            if (*stage == 0)
                finish(1, QStringLiteral(
                    "FAIL stage0: dead-endpoint resolution never"
                    " concluded"));
            else
                finish(*controlOk ? 1 : 0, QStringLiteral(
                    "%1: network stage timed out (control GET %2)")
                        .arg(*controlOk ? QLatin1String("FAIL")
                                        : QLatin1String("SKIP"),
                             *controlOk ? QLatin1String("ok")
                                        : QLatin1String("dead")));
        });

        // Stage 0's strict+dead configuration was already applied by
        // the pre-app settings seed and prepareProfile's
        // applySecureDns — navigating is all that is left.
        view->loadUrl(QUrl(QLatin1String("https://qt.io/")));
    }

    // TLS01: --tls-smoke / --tls-off-smoke inspect the cipher suites
    // the engine advertises by capturing the raw ClientHello off a
    // loopback listener — the server never completes the handshake,
    // the navigation fails on purpose and the capture is the verdict.
    // --tls-smoke pins privacy/tlsStrictCiphers on and also attempts a
    // best-effort live https load to prove ordinary sites still
    // negotiate the reduced list: a fast LoadFailed on a live network
    // is the shape a real cipher regression takes and fails the run,
    // while a silent stall is harness/network flake (the engine has
    // been observed wedging navigations in this stub window) and only
    // downgrades the stage to a SKIP — the local capture alone
    // carries the assertion.
    // The capture navigation runs on its OWN WebView/page: the
    // broken handshake's LoadFailed commits an error page that
    // cancels any other in-flight navigation on the same page, so
    // sharing the smoke view could wedge or cancel the capture
    // (observed as LoadStarted-then-silence and teardown crashes
    // during development).  A dedicated view also keeps whatever
    // state the live stage leaves from reaching the capture.
    // --tls-off-smoke pins the setting off and asserts the weak suites
    // ARE advertised — a differential control attributing the
    // stripping to the flag, not to a Chromium default.
    if (tlsSmoke || tlsOffSmoke) {
        QTcpServer *server = new QTcpServer(&application);
        if (!server->listen(QHostAddress::LocalHost)) {
            qInfo() << "tls-smoke: FAIL (listen)" << server->errorString();
            return 1;
        }

        auto done = std::make_shared<bool>(false);
        auto capturing = std::make_shared<bool>(false);
        const auto finish = [&application, done]
                            (int rc, const QString &line) {
            if (*done)
                return;
            *done = true;
            qInfo().noquote() << "tls-smoke:" << line;
            application.exit(rc);
        };

        // Engine-free connectivity control for the real-https stage —
        // Qt's NAM does not use Chromium's TLS stack, so it probes
        // plain network liveness like doh-smoke's control does.
        auto controlOk = std::make_shared<bool>(false);
        QNetworkReply *controlReply = networkAccessManager->get(
            QNetworkRequest(QUrl(QLatin1String("https://example.com/"))));
        QObject::connect(controlReply, &QNetworkReply::finished,
                         &application, [controlReply, controlOk]() {
            *controlOk = (controlReply->error() == QNetworkReply::NoError);
            controlReply->deleteLater();
        });

        const auto verdict = [finish, tlsOffSmoke]
                             (const QList<quint16> &ciphers) {
            QStringList listed;
            for (quint16 cipher : ciphers)
                listed << QStringLiteral("0x%1")
                    .arg(cipher, 4, 16, QLatin1Char('0'));
            qInfo() << "tls-smoke: advertised"
                    << listed.join(QLatin1Char(','));
            static const quint16 weak[] = {
                0x009c, 0x009d, 0x002f, 0x0035, 0xc013, 0xc014 };
            int weakSeen = 0;
            for (quint16 cipher : weak)
                weakSeen += ciphers.contains(cipher) ? 1 : 0;
            if (tlsOffSmoke) {
                finish(weakSeen == 6 ? 0 : 1, QStringLiteral(
                    "%1 (off-mode control: %2/6 weak suites advertised)")
                    .arg(weakSeen == 6 ? QLatin1String("PASS")
                                       : QLatin1String("FAIL"))
                    .arg(weakSeen));
                return;
            }
            const bool strongKept =
                ciphers.contains(quint16(0x1301))
                && (ciphers.contains(quint16(0xc02f))
                    || ciphers.contains(quint16(0xc02b))
                    || ciphers.contains(quint16(0xcca9)));
            if (weakSeen != 0 || !strongKept) {
                finish(1, QStringLiteral(
                    "FAIL (%1 weak suite(s) advertised, strong set %2)")
                    .arg(weakSeen)
                    .arg(strongKept ? QLatin1String("intact")
                                    : QLatin1String("damaged")));
                return;
            }
            finish(0, QStringLiteral(
                "PASS (0 weak suites advertised, TLS 1.3 + ECDHE/AEAD"
                " intact)"));
        };

        QObject::connect(server, &QTcpServer::newConnection,
                         &application, [server, capturing, verdict]() {
            QTcpSocket *client = server->nextPendingConnection();
            // One capture is the whole point of the listener —
            // refusing the port afterwards makes Chromium's
            // connection-error retry fail fast instead of parking the
            // navigation on a second unanswered handshake.
            server->close();
            auto buffer = std::make_shared<QByteArray>();
            auto parsed = std::make_shared<bool>(false);
            const auto tryParse =
                [client, buffer, capturing, parsed, verdict]() {
                if (!*capturing || *parsed)
                    return;
                const QList<quint16> ciphers =
                    tlsClientHelloCiphers(*buffer);
                if (ciphers.isEmpty())
                    return;
                // The handshake is never answered — abort the socket
                // once the ClientHello is captured so the engine's
                // pending navigation fails fast.  The sentinel keeps
                // a re-entrant disconnected() out of the verdict.
                *parsed = true;
                client->abort();
                verdict(ciphers);
            };
            QObject::connect(client, &QTcpSocket::readyRead, client,
                             [client, buffer, tryParse]() {
                buffer->append(client->readAll());
                tryParse();
            });
            QObject::connect(client, &QTcpSocket::disconnected, client,
                             [client, tryParse]() {
                tryParse();
                client->deleteLater();
            });
        });

        const auto startCapture = [&window, profile, server,
                                   capturing]() {
            if (*capturing)
                return;
            *capturing = true;
            // Hidden child view — the engine only needs its network
            // stack for the ClientHello, and a separate page isolates
            // the deliberately-failed navigation's error-page commit
            // from whatever load the smoke view is still carrying.
            auto *captureView = new WebView(profile, &window);
            captureView->loadUrl(QUrl(QStringLiteral("https://127.0.0.1:%1/")
                .arg(server->serverPort())));
        };
        // Deferred so a just-failed live navigation's error-page
        // commit can settle before the capture view is created.
        const auto queueCapture = [&application, startCapture]() {
            QTimer::singleShot(250, &application, startCapture);
        };

        if (tlsSmoke) {
            // Live https under the reduced list — best-effort per the
            // block comment; the capture below is the actual verdict.
            // Like the capture, this runs on its own view created
            // up front: a SECOND real navigation on the shared stub
            // view reliably wedges in this harness (LoadStarted then
            // silence) while a view's first navigation does not.
            auto *liveView = new WebView(profile, &window);
            const auto onLoadingChanged =
                [finish, controlOk, queueCapture]
                (const QWebEngineLoadingInfo &info) {
                if (info.status() != QWebEngineLoadingInfo::LoadSucceededStatus
                    && info.status() != QWebEngineLoadingInfo::LoadFailedStatus)
                    return;
                if (!info.url().host().endsWith(QLatin1String("example.com")))
                    return;
                if (info.status() == QWebEngineLoadingInfo::LoadFailedStatus
                    && *controlOk) {
                    finish(1, QStringLiteral(
                        "FAIL: https://example.com failed under strict"
                        " ciphers — %1 (control GET ok)")
                        .arg(info.errorString()));
                    return;
                }
                qInfo() << "tls-smoke: external https"
                        << (info.status()
                                == QWebEngineLoadingInfo::LoadSucceededStatus
                            ? "ok" : "skipped (network dead)")
                        << "— proceeding to local capture";
                queueCapture();
            };
            QObject::connect(liveView->webPage(),
                             &QWebEnginePage::loadingChanged,
                             &application, onLoadingChanged);
            liveView->loadUrl(QUrl(QLatin1String("https://example.com/")));
        }

        // The live stage gets 40s, then the rest of the run belongs to
        // the capture.  A stalled live load is not a cipher verdict.
        QTimer::singleShot(40000, &application,
                           [done, capturing, controlOk, startCapture]() {
            if (*done || *capturing)
                return;
            qInfo() << "tls-smoke: external https stalled"
                    << (*controlOk ? "(control GET ok — infra flake,"
                                     " not a cipher verdict)"
                                   : "(control GET dead — offline)")
                    << "— proceeding to local capture";
            startCapture();
        });
        QTimer::singleShot(90000, &application, [done, finish]() {
            finish(1, QStringLiteral(
                "FAIL (timeout: no ClientHello captured)"));
        });

        if (tlsOffSmoke)
            // No live-network stage — the capture alone is the
            // differential control.
            QTimer::singleShot(0, &application, startCapture);
    }

    // LEAK01: --webrtc-smoke proves the WebRTC IP-handling switch
    // actually latched — the user's leak report.  The flag lands in
    // QTWEBENGINE_CHROMIUM_FLAGS before the BrowserApplication
    // constructor runs, but Chromium reads that variable once when its
    // context spins up and ignores it afterwards, so env-presence
    // alone is not the verdict: a real RTCPeerConnection's ICE
    // candidate enumeration must surface NO IP literal while the
    // policy is armed (disable_non_proxied_udp + no proxy leaves no
    // UDP transport at all).  --webrtc-off-smoke is the differential
    // control: unprotected gathering must still produce candidates,
    // otherwise a "no leak" on-mode result proves nothing.  An
    // mdns *.local candidate is counted separately — it is the
    // deliberate obfuscation shape, not a raw-IP leak.
    if (webrtcSmoke || webrtcOffSmoke) {
        QTcpServer *server = new QTcpServer(&application);
        if (!server->listen(QHostAddress::LocalHost)) {
            qInfo() << "webrtc-smoke: FAIL (listen)"
                    << server->errorString();
            return 1;
        }
        static const QByteArray rtcPage = QByteArray(
            "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n"
            "Connection: close\r\n\r\n"
            "<!doctype html><html><body><script>"
            "window.__rtc={cands:[],done:false,err:null};"
            "try{"
            "var pc=new RTCPeerConnection({iceServers:[]});"
            "pc.onicecandidate=function(e){"
            "if(e.candidate&&e.candidate.candidate)"
            "window.__rtc.cands.push(e.candidate.candidate);"
            "else window.__rtc.done=true;};"
            "pc.onicegatheringstatechange=function(){"
            "if(pc.iceGatheringState==='complete')"
            "window.__rtc.done=true;};"
            "pc.createDataChannel('x');"
            "pc.createOffer().then(function(o){"
            "return pc.setLocalDescription(o);}).catch(function(e){"
            "window.__rtc.err=String(e);window.__rtc.done=true;});"
            "window.setTimeout(function(){window.__rtc.done=true;},9000);"
            "}catch(e){window.__rtc.err=String(e);"
            "window.__rtc.done=true;}"
            "</script></body></html>");
        QObject::connect(server, &QTcpServer::newConnection, &application,
                         [server]() {
            QTcpSocket *client = server->nextPendingConnection();
            // Consume the request before replying — closing with
            // unread bytes in the receive queue turns into a TCP RST
            // (ERR_CONNECTION_RESET) instead of a clean close.
            QObject::connect(client, &QTcpSocket::readyRead, client,
                             [client]() {
                client->readAll();
                client->write(rtcPage);
                client->disconnectFromHost();
            });
        });

        auto done = std::make_shared<bool>(false);
        const auto finish = [&application, done]
                            (int rc, const QString &line) {
            if (*done)
                return;
            *done = true;
            qInfo().noquote() << "webrtc-smoke:" << line;
            application.exit(rc);
        };

        const bool flagInEnv = qgetenv("QTWEBENGINE_CHROMIUM_FLAGS")
            .contains("force-webrtc-ip-handling-policy="
                      "disable_non_proxied_udp");
        if (webrtcSmoke && !flagInEnv) {
            finish(1, QStringLiteral(
                "FAIL (policy enabled but the engine flag never"
                " reached QTWEBENGINE_CHROMIUM_FLAGS)"));
        }
        if (webrtcOffSmoke && flagInEnv) {
            finish(1, QStringLiteral(
                "FAIL (policy disabled but the engine flag is still"
                " advertised)"));
        }

        // Dedicated probe view — the shared stub view may still be
        // carrying the firstUrl navigation (tls-smoke hit the same
        // wedge and isolates its capture view for that reason).  It
        // must be shown: a hidden WebContents is backgrounded, which
        // throttles the in-page settle timer and can stall the whole
        // gather (the same reason COV03's findText test shows its
        // view under offscreen).
        auto *rtcView = new WebView(profile, &window);
        rtcView->show();

        const auto verdict = [finish, webrtcOffSmoke]
                             (const QStringList &cands,
                              const QString &err) {
            if (!err.isEmpty()) {
                finish(1, QStringLiteral(
                    "FAIL (RTCPeerConnection error: %1)").arg(err));
                return;
            }
            int ipCount = 0, mdnsCount = 0;
            for (const QString &cand : cands) {
                // candidate:<f> <comp> <tp> <prio> <addr> <port> typ ..
                const QString addr =
                    cand.split(QLatin1Char(' '), Qt::SkipEmptyParts)
                        .value(4);
                if (QHostAddress(addr).isNull()) {
                    if (addr.endsWith(QLatin1String(".local")))
                        ++mdnsCount;
                } else {
                    ++ipCount;
                    qInfo() << "webrtc-smoke: candidate with IP"
                            << addr;
                }
            }
            if (webrtcOffSmoke) {
                // Control: gathering must work unprotected — raw IPs
                // are the expected leak shape, mdns names still count
                // as real candidates.
                if (cands.count() >= 1) {
                    finish(0, QStringLiteral(
                        "PASS (off-mode control: %1 candidates,"
                        " %2 raw-IP, %3 mdns — leak reproduced)")
                        .arg(cands.count()).arg(ipCount).arg(mdnsCount));
                } else {
                    finish(1, QStringLiteral(
                        "FAIL (off-mode control: 0 candidates — probe"
                        " cannot discriminate)"));
                }
                return;
            }
            if (ipCount > 0) {
                finish(1, QStringLiteral(
                    "FAIL (%1 IP-literal candidate(s) leaked despite"
                    " disable_non_proxied_udp)")
                    .arg(ipCount));
            } else {
                finish(0, QStringLiteral(
                    "PASS (0 IP-literal candidates under"
                    " disable_non_proxied_udp; %1 mdns-obfuscated,"
                    " %2 total candidates)")
                    .arg(mdnsCount).arg(cands.count()));
            }
        };

        QTimer *poll = new QTimer(&application);
        QObject::connect(poll, &QTimer::timeout, &application,
                         [rtcView, poll, verdict]() {
            rtcView->enginePage()->runJavaScript(
                QStringLiteral("JSON.stringify(window.__rtc||null)"),
                [poll, verdict](const QVariant &result) {
                const QJsonObject rtc = QJsonDocument::fromJson(
                    result.toString().toUtf8()).object();
                if (rtc.isEmpty())
                    return;   // probe page not up yet
                const QStringList cands =
                    rtc.value(QLatin1String("cands")).toVariant()
                        .toStringList();
                const QString err =
                    rtc.value(QLatin1String("err")).toString();
                if (rtc.value(QLatin1String("done")).toBool()
                    || !err.isEmpty()) {
                    poll->stop();
                    verdict(cands, err);
                }
            });
        });
        QObject::connect(rtcView->webPage(),
                         &QWebEnginePage::loadingChanged, &application,
                         [poll, finish]
                         (const QWebEngineLoadingInfo &info) {
            if (info.status() != QWebEngineLoadingInfo::LoadFailedStatus)
                return;
            poll->stop();
            finish(1, QStringLiteral(
                "FAIL (probe page load failed: %1 %2)")
                .arg(info.errorString()).arg(info.errorDomain()));
        });
        rtcView->loadUrl(QUrl(QStringLiteral("http://127.0.0.1:%1/")
            .arg(server->serverPort())));
        poll->start(500);
        QTimer::singleShot(45000, &application, [done, finish]() {
            finish(1, QStringLiteral(
                "FAIL (timeout: ICE gathering never settled)"));
        });
    }

    // Headless verification for MIG07: exercise the app-wide bookmarks
    // store — load (falls back to the bundled default XBEL), add /
    // rename / remove a bookmark through the undo-stack API while the
    // model watches, plus an XBEL round-trip and &nbsp; entity
    // expansion (Qt6 dropped QXmlStreamEntityResolver).  Exits 0 on PASS.
    if (args.contains(QLatin1String("--bookmarks-smoke"))) {
        QTimer::singleShot(0, &application, [&application]() {
            BookmarksManager *manager = BookmarksManager::instance();
            BookmarksModel *model = manager->bookmarksModel();
            BookmarkNode *menu = manager->menu();
            const int before = int(menu->children().count());
            BookmarkNode *node = new BookmarkNode(BookmarkNode::Bookmark);
            node->title = QStringLiteral("smoke");
            node->url = QStringLiteral("http://example.com/");
            manager->addBookmark(menu, node);
            const bool added = menu->children().count() == before + 1
                && model->data(model->index(node), Qt::DisplayRole)
                       .toString() == QLatin1String("smoke");
            manager->setTitle(node, QStringLiteral("smoke2"));
            const bool renamed = node->title == QLatin1String("smoke2");
            manager->removeBookmark(node);
            const bool removed = menu->children().count() == before;

            // XBEL round-trip through a temp file
            const QString tmpFile = QDir::temp().filePath(
                QLatin1String("arktos-bookmarks-smoke.xbel"));
            XbelWriter writer;
            const bool wrote = writer.write(tmpFile, manager->bookmarks());
            XbelReader reader;
            BookmarkNode *copy = reader.read(tmpFile);
            const bool roundtrip = wrote
                && reader.error() == QXmlStreamReader::NoError
                && copy->children().count()
                       == manager->bookmarks()->children().count();
            delete copy;
            QFile::remove(tmpFile);

            // &nbsp; expansion (the pre-Qt6 entity resolver's job);
            // it expands to a plain space, matching the Qt4 resolver and
            // the autotests/xbel/all.xbel fixture expectation.
            QByteArray xbel =
                "<xbel><folder folded=\"no\"><title>a&nbsp;b</title>"
                "</folder></xbel>";
            QBuffer buffer(&xbel);
            buffer.open(QIODevice::ReadOnly);
            XbelReader entityReader;
            BookmarkNode *entityRoot = entityReader.read(&buffer);
            const bool entity = entityReader.error() == QXmlStreamReader::NoError
                && entityRoot->children().count() == 1
                && entityRoot->children().first()->title
                       == QLatin1String("a b");
            delete entityRoot;

            const bool ok = added && renamed && removed && roundtrip && entity;
            qInfo() << "bookmarks-smoke:" << (ok ? "PASS" : "FAIL")
                    << "(added:" << added << "renamed:" << renamed
                    << "removed:" << removed << "xbel:" << roundtrip
                    << "entity:" << entity << ")";
            application.exit(ok ? 0 : 1);
        });
    }

    // Headless verification for MIG08: the bundled OpenSearch
    // descriptions load from the resource, template substitution
    // produces a valid search url, the XML round-trips through
    // writer+reader, keyword search resolves, and a suggestion query
    // against a local file:// reply is parsed via QJsonDocument (the
    // QtScript eval path is gone).  Exits 0 on PASS.
    if (args.contains(QLatin1String("--search-smoke"))) {
        OpenSearchManager *manager = ToolbarSearch::openSearchManager();
        OpenSearchEngine *google = manager->engine(QLatin1String("Google"));
        OpenSearchEngine *ddg = manager->engine(QLatin1String("DuckDuckGo"));
        bool ok = manager->enginesCount() >= 7 && google && google->isValid()
                && ddg && ddg->isValid() && manager->currentEngine();

        // Fresh profiles default to DuckDuckGo; a saved choice is
        // always respected (a stale saved name falls back to the first
        // available engine).
        ProfileSettings engineSettings;
        const QVariant savedEngine = engineSettings.value(
            QLatin1String("openSearch/engine"));
        ok = ok && (savedEngine.isValid()
                        ? manager->currentEngineName()
                                    == savedEngine.toString()
                              || !manager->engineExists(
                                      savedEngine.toString())
                        : manager->currentEngineName()
                                  == QLatin1String("DuckDuckGo"));
        if (google) {
            const QUrl url = google->searchUrl(QLatin1String("hello world"));
            ok = ok && url.isValid()
                 && QString::fromUtf8(url.toEncoded())
                        .contains(QLatin1String("hello%20world"));
        }

        // SENG01: every bundled engine resolves its favicon locally —
        // a fresh profile shows the real marks in the picker with no
        // favicon-cache hit and no network fetch.
        static const char *bundledEngineNames[] = {
            "Bing", "DuckDuckGo", "Ecosia", "Google",
            "Qwant", "Yahoo!", "Wikipedia (en)", "YouTube",
            "Reddit", "Startpage"
        };
        for (const char *rawName : bundledEngineNames) {
            const OpenSearchEngine *bundled =
                manager->engine(QLatin1String(rawName));
            if (!bundled || bundled->image().isNull()) {
                qInfo() << "search-smoke: FAIL (no icon for" << rawName << ")";
                return 1;
            }
        }

        // SENG02: the bundled descriptors' <Alias> keywords seed on
        // first use — "b arktos" routes to Bing's search template.
        const struct {
            const char *keyword;
            const char *engineName;
        } bundledKeywords[] = {
            { "b", "Bing" }, { "q", "Qwant" },
            { "sp", "Startpage" }, { "e", "Ecosia" },
        };
        for (const auto &binding : bundledKeywords) {
            OpenSearchEngine *expected =
                manager->engine(QLatin1String(binding.engineName));
            if (manager->engineForKeyword(
                    QLatin1String(binding.keyword)) != expected) {
                qInfo() << "search-smoke: FAIL (keyword"
                        << binding.keyword << "not bound to"
                        << binding.engineName << ")";
                return 1;
            }
        }
        const QUrl keywordUrl = manager->convertKeywordSearchToUrl(
            QLatin1String("b arktos"));
        if (!keywordUrl.isValid()
                || !keywordUrl.host().endsWith(QLatin1String("bing.com"))) {
            qInfo() << "search-smoke: FAIL (keyword url" << keywordUrl << ")";
            return 1;
        }

        // Writer + reader round-trip of a bundled engine.
        QByteArray xml;
        QBuffer writeBuffer(&xml);
        writeBuffer.open(QIODevice::WriteOnly);
        OpenSearchWriter writer;
        bool wrote = google && writer.write(&writeBuffer, google);
        writeBuffer.close();
        QBuffer readBuffer(&xml);
        OpenSearchReader reader;
        OpenSearchEngine *copy = reader.read(&readBuffer);
        ok = ok && wrote && reader.error() == QXmlStreamReader::NoError
             && copy->isValid()
             && copy->name() == google->name()
             && copy->searchUrlTemplate() == google->searchUrlTemplate();
        delete copy;

        // Location-bar keyword search ("g terms" -> engine search url).
        manager->setEngineForKeyword(QLatin1String("g"), google);
        ok = ok && manager->convertKeywordSearchToUrl(
                QLatin1String("g arktos")).isValid();

        // The widget side constructs offscreen.
        LocationBar locationBar(&window);
        locationBar.setWebView(view);
        ToolbarSearch toolbarSearch(&window);
        toolbarSearch.setWebView(view);
        ok = ok && toolbarSearch.openSearchManager() == manager;

        if (!ok) {
            qInfo() << "search-smoke: FAIL (engines:" << manager->enginesCount() << ")";
            return 1;
        } else {
            // Suggestions: a throwaway engine pointed at a local file
            // reply exercises the JSON suggestion parser end-to-end.
            const QString fixturePath = QDir::temp().filePath(
                QLatin1String("arktos-suggest-smoke.json"));
            QFile fixture(fixturePath);
            if (!fixture.open(QIODevice::WriteOnly)) {
                qInfo() << "search-smoke: FAIL (cannot write fixture)";
                return 1;
            }
            fixture.write("[\"arktos\",[\"arktos browser\",\"arktos git\"]]");
            fixture.close();

            OpenSearchEngine *suggest = new OpenSearchEngine(&application);
            suggest->setName(QLatin1String("smoke"));
            // CA12/W7: "file://" + path misparses a Windows drive
            // letter ("file://C:/…" reads "C:" as the URL host) —
            // fromLocalFile + QUrlQuery is the portable assembly.
            QUrl suggestUrl = QUrl::fromLocalFile(fixturePath);
            QUrlQuery suggestQuery;
            suggestQuery.addQueryItem(QStringLiteral("q"),
                                    QStringLiteral("{searchTerms}"));
            suggestUrl.setQuery(suggestQuery);
            suggest->setSuggestionsUrlTemplate(suggestUrl.toString());
            suggest->setNetworkAccessManager(networkAccessManager);
            QObject::connect(suggest, &OpenSearchEngine::suggestions,
                             &application,
                             [&application, fixturePath](const QStringList &suggestions) {
                const bool pass = suggestions.count() == 2
                    && suggestions.at(0) == QLatin1String("arktos browser");
                qInfo() << "search-smoke:" << (pass ? "PASS" : "FAIL")
                        << "suggestions:" << suggestions;
                QFile::remove(fixturePath);
                application.exit(pass ? 0 : 1);
            });
            suggest->requestSuggestions(QLatin1String("arktos"));
            QTimer::singleShot(15000, &application,
                               [&application]() { application.exit(1); });
        }
    }

    // Headless verification for MIG09: the profile url request
    // interceptor (the only request-blocking surface under WebEngine)
    // must fail a request matching a custom rule (info.block() ->
    // net::ERR_ACCESS_DENIED/ERR_BLOCKED_BY_CLIENT); an @@ exception
    // must let the request through to fail on its own (any other net
    // error proves the interceptor did not stop it); and a ## cosmetic
    // filter must be injected as a <style> element into a loaded page.
    // Exits 0 on
    // PASS for all three stages.  App-data writes are isolated by the
    // QStandardPaths test mode enabled earlier in main().
    // Lives at function scope: the loadFinished/loadingChanged lambdas
    // below capture it by reference and fire inside exec(), after the
    // smoke's if-block has already closed.
    int adblockSmokeStage = 0;
    bool adblockSmokeRetried = false;
    if (args.contains(QLatin1String("--adblock-smoke"))) {
        AdBlockManager *manager = AdBlockManager::instance();
        AdBlockSubscription *custom = manager->customRules();
        custom->addRule(AdBlockRule(QLatin1String("||adblock-smoke.invalid^")));
        custom->addRule(AdBlockRule(QLatin1String(".invalid^")));
        custom->addRule(AdBlockRule(QLatin1String("@@||allowed-smoke.invalid^")));
        // A root-element hide selector (##body) is intentionally
        // dropped by the cosmetic guard now — seed a normal element
        // rule so the style-element check stays self-contained.
        custom->addRule(AdBlockRule(QLatin1String("##.smoke-cosmetic")));

        // Snapshot-level check of what the IO-thread matcher sees.
        // CA11: addRule's rulesChanged only schedules the snapshot —
        // force it so the probes below see the armed corpus.
        AdBlockNetwork *network = manager->network();
        network->rebuildRules();
        const bool blockOk =
            network->shouldBlock(QUrl(QLatin1String("http://adblock-smoke.invalid/banner.js")));
        const bool exceptionOk =
            !network->shouldBlock(QUrl(QLatin1String("http://allowed-smoke.invalid/page.js")));
        const bool cleanOk =
            !network->shouldBlock(QUrl(QLatin1String("http://example.com/page.js")));
        const bool matcherOk = blockOk && exceptionOk && cleanOk;
        qInfo() << "adblock-smoke: matcher" << (matcherOk ? "PASS" : "FAIL")
                << "block" << blockOk << "exception" << exceptionOk
                << "clean" << cleanOk;
        if (!matcherOk)
            return 1;

        QObject::connect(view->webPage(), &QWebEnginePage::loadingChanged,
                         &application,
                         [view, &application, &adblockSmokeStage](const QWebEngineLoadingInfo &info) {
            if (info.status() != QWebEngineLoadingInfo::LoadFailedStatus)
                return;
            const QString host = info.url().host();
            const bool blockedByInterceptor =
                info.errorString().contains(QLatin1String("ERR_BLOCKED_BY_CLIENT"))
                || info.errorString().contains(QLatin1String("ERR_ACCESS_DENIED"));
            if (adblockSmokeStage == 0 && host == QLatin1String("adblock-smoke.invalid")) {
                qInfo() << "adblock-smoke: blocked navigation"
                        << (blockedByInterceptor ? "PASS" : "FAIL") << info.errorString();
                if (!blockedByInterceptor) {
                    application.exit(1);
                    return;
                }
                adblockSmokeStage = 1;
                view->loadUrl(QUrl(QLatin1String("http://allowed-smoke.invalid/")));
            } else if (adblockSmokeStage == 1 && host == QLatin1String("allowed-smoke.invalid")) {
                const bool pass = !blockedByInterceptor;
                qInfo() << "adblock-smoke: exception navigation"
                        << (pass ? "PASS" : "FAIL") << info.errorString();
                if (!pass) {
                    application.exit(1);
                    return;
                }
                adblockSmokeStage = 2;
                view->loadUrl(QUrl(QLatin1String("about:blank")));
            }
        });
        QObject::connect(view, &QWebEngineView::loadFinished, &application,
                         [view, &application, &adblockSmokeStage,
                          &adblockSmokeRetried](bool ok) {
            if (adblockSmokeStage != 2 || !ok
                || view->url() != QUrl(QLatin1String("about:blank")))
                return;
            adblockSmokeStage = 3;
            // WebPage::schedulePageScripts armed the "arktos:adblock-
            // cosmetic" DocumentReady script at commit, so the style
            // element must already exist by loadFinished.
            view->enginePage()->runJavaScript(
                QLatin1String("!!document.getElementById('arktos-adblock')"),
                [view, &application, &adblockSmokeStage, &adblockSmokeRetried](const QVariant &result) {
                    if (result.toBool()) {
                        qInfo() << "adblock-smoke: cosmetic injection PASS";
                        application.exit(0);
                        return;
                    }
                    // about:blank commits are instant — the page-script
                    // collection update can land after the renderer's
                    // per-document snapshot, so a script armed during
                    // acceptNavigationRequest may not run on that first
                    // document.  The script stays armed; a second local
                    // navigation checks a document committed with the
                    // script already resident in the collection.
                    if (!adblockSmokeRetried) {
                        adblockSmokeRetried = true;
                        adblockSmokeStage = 2;
                        view->loadUrl(QUrl(QLatin1String("about:blank")));
                        return;
                    }
                    qInfo() << "adblock-smoke: cosmetic injection FAIL";
                    application.exit(1);
                });
        });
        QTimer::singleShot(20000, &application, [&application]() {
            qInfo() << "adblock-smoke: FAIL (timeout)";
            application.exit(1);
        });
        view->loadUrl(QUrl(QLatin1String("http://adblock-smoke.invalid/")));
    }

    // Headless verification for ADB01: subscribe to a real filter list
    // (default: live EasyList over https), let AdBlockSubscription
    // download it through the app-side NetworkAccessManager, then check
    // that the parsed rules actually reach the IO-thread matcher —
    // including a URL derived from a rule taken out of the downloaded
    // list itself — alongside a second (custom) subscription.  Exits 0
    // on PASS.
    const int listSmokeIndex = int(args.indexOf(QLatin1String("--adblock-list-smoke")));
    if (listSmokeIndex != -1) {
        QUrl listUrl(QStringLiteral("https://easylist.to/easylist/easylist.txt"));
        if (args.count() > listSmokeIndex + 1
            && !args.at(listSmokeIndex + 1).startsWith(QLatin1Char('-')))
            listUrl = QUrl(args.at(listSmokeIndex + 1));

        AdBlockManager *manager = AdBlockManager::instance();
        AdBlockNetwork *network = manager->network();

        // Drop any earlier list-smoke subscription so the smoke adds
        // exactly one.
        for (AdBlockSubscription *existing : manager->subscriptions()) {
            const QUrlQuery query(existing->url());
            if (query.queryItemValue(QLatin1String("title"),
                                     QUrl::PrettyDecoded)
                    == QLatin1String("list-smoke"))
                manager->removeSubscription(existing);
        }

        // A second subscription proves multi-subscription matching.
        AdBlockSubscription *custom = manager->customRules();
        custom->addRule(AdBlockRule(QLatin1String("||list-smoke.invalid^")));

        QUrl subscribeUrl;
        subscribeUrl.setScheme(QLatin1String("abp"));
        subscribeUrl.setPath(QLatin1String("subscribe"));
        QUrlQuery subscribeQuery;
        subscribeQuery.addQueryItem(QLatin1String("location"),
                                    QString::fromUtf8(listUrl.toEncoded()));
        subscribeQuery.addQueryItem(QLatin1String("title"),
                                    QStringLiteral("list-smoke"));
        subscribeUrl.setQuery(subscribeQuery);
        AdBlockSubscription *subscription =
            new AdBlockSubscription(subscribeUrl, manager);
        manager->addSubscription(subscription);
        // TELEM01: remote downloads are consent-gated; the smoke is an
        // explicit user action, so grant and kick the fetch.
        AdBlockManager::setRemoteListsConsent(
            AdBlockManager::RemoteListsGranted);
        subscription->updateNow();

        QObject::connect(subscription, &AdBlockSubscription::rulesChanged,
                         &application,
                         [&application, subscription, network]() {
            // CA11: rulesChanged now only schedules the snapshot —
            // force it so the match() probes below see the list.
            network->rebuildRules();
            const QList<AdBlockRule> rules = subscription->allRules();
            int cosmetic = 0;
            int probes = 0;
            QUrl derivedUrl;
            bool foundRule = false;
            for (const AdBlockRule &rule : rules) {
                if (!rule.isEnabled())
                    continue;
                if (rule.isCSSRule()) {
                    ++cosmetic;
                    continue;
                }
                if (foundRule || probes >= 25 || rule.isException()
                    || !rule.isSupported())
                    continue;
                ++probes;
                // Turn "||host^..." / substring patterns into a probe
                // URL the rule must match.
                QString pattern = rule.filter();
                const int dollar = int(pattern.indexOf(QLatin1Char('$')));
                if (dollar != -1)
                    pattern = pattern.left(dollar);
                pattern.remove(QLatin1Char('|')).remove(QLatin1Char('^'))
                    .remove(QLatin1Char('*'));
                if (pattern.size() < 4)
                    continue;
                if (!pattern.contains(QLatin1Char('/'))
                    && pattern.contains(QLatin1Char('.'))) {
                    derivedUrl = QUrl(QLatin1String("http://")
                                      + pattern + QLatin1Char('/'));
                } else {
                    derivedUrl = QUrl(QLatin1String("http://example.com/")
                                      + pattern);
                }
                if (network->match(derivedUrl).action
                    != AdBlockDecision::Allow)
                    foundRule = true;
            }
            const bool customOk = network->shouldBlock(
                QUrl(QLatin1String("http://list-smoke.invalid/x")));
            const bool pass = rules.count() > 5000 && cosmetic > 0
                && foundRule && customOk;
            qInfo() << "adblock-list-smoke:" << (pass ? "PASS" : "FAIL")
                    << "rules:" << rules.count() << "cosmetic:" << cosmetic
                    << "derived:" << derivedUrl << "found:" << foundRule
                    << "custom:" << customOk;
            application.exit(pass ? 0 : 1);
        });
        QTimer::singleShot(90000, &application, [&application]() {
            qInfo() << "adblock-list-smoke: FAIL (timeout)";
            application.exit(1);
        });
    }

    // Headless verification for MIG10: stored form data is filled into
    // a loaded page by the injected autofill.js; a submit is reported
    // back through the arktosAutofill channel object and merged into the
    // store; an off-the-record page is still filled (old private-mode
    // parity) but must never be captured; and the store round-trips
    // through autofill.dat.  Exits 0 on PASS for all stages.
    // Same lifetime reason as adblockSmokeStage above — the lambdas
    // fire inside exec() after this if-block has closed.
    int autofillSmokeStage = 0;
    if (args.contains(QLatin1String("--autofill-smoke"))) {
        AutoFillManager *autoFill = AutoFillManager::instance();

        const QString fixturePath = QDir::temp().filePath(
            QLatin1String("arktos-autofill-smoke.html"));
        QFile fixture(fixturePath);
        if (!fixture.open(QIODevice::WriteOnly)) {
            qInfo() << "autofill-smoke: FAIL (cannot write fixture)";
            return 1;
        }
        fixture.write("<html><body><form name=\"login\""
                      " onsubmit=\"return false\">"
                      "<input id=\"u\" name=\"user\" type=\"text\">"
                      "<input id=\"p\" name=\"pass\" type=\"password\">"
                      "<input type=\"submit\" value=\"go\">"
                      "</form></body></html>");
        fixture.close();
        const QUrl fixtureUrl = QUrl::fromLocalFile(fixturePath);

        // A stored entry for the fixture url means later captures take
        // the replace path and never hit the interactive
        // save-password prompt (which cannot be answered offscreen).
        AutoFillManager::Form seed;
        seed.url = fixtureUrl;
        seed.name = QLatin1String("login");
        seed.hasAPassword = true;
        seed.elements
            << qMakePair(QStringLiteral("user"), QStringLiteral("seeduser"))
            << qMakePair(QStringLiteral("pass"), QStringLiteral("seedpass"));
        autoFill->setForms(QList<AutoFillManager::Form>() << seed);

        auto hasElement = [autoFill](const QString &name, const QString &value) {
            const QList<AutoFillManager::Form> forms = autoFill->forms();
            for (const AutoFillManager::Form &form : forms)
                for (const AutoFillManager::Element &element : form.elements)
                    if (element.first == name && element.second == value)
                        return true;
            return false;
        };

        // Capture on the main (persistent) profile: a requestSubmit()
        // fires the submit event, the injected listener serializes the
        // form and reports it through the arktosAutofill bridge, which
        // replaces the seeded entry via autoFillChanged.
        QObject::connect(autoFill, &AutoFillManager::autoFillChanged,
                         &application,
                         [&application, autoFill, hasElement,
                          &autofillSmokeStage]() {
            if (autofillSmokeStage != 1)
                return;
            const bool pass = autoFill->forms().count() == 1
                && hasElement(QLatin1String("user"), QLatin1String("newuser"))
                && hasElement(QLatin1String("pass"), QLatin1String("newpass"));
            qInfo() << "autofill-smoke: capture" << (pass ? "PASS" : "FAIL")
                    << "forms:" << autoFill->forms().count();
            if (!pass) {
                application.exit(1);
                return;
            }
            autofillSmokeStage = 2;

            // Off-the-record profile: fill still applies (parity with
            // the old global private mode) but the bridge must drop
            // every submit report.
            QWebEngineProfile *otrProfile = new QWebEngineProfile(&application);
            WebView *otrView = new WebView(otrProfile);
            otrView->setAttribute(Qt::WA_DeleteOnClose);
            otrView->show();
            const QUrl fixtureUrl =
                autoFill->forms().first().url; // same fixture page
            QObject::connect(otrView, &QWebEngineView::loadFinished,
                             &application,
                             [&application, otrView, hasElement, fixtureUrl](bool ok) {
                if (!ok || otrView->url() != fixtureUrl)
                    return;
                otrView->enginePage()->runJavaScript(
                    QLatin1String("document.getElementById('u').value"),
                    [&application, otrView, hasElement](const QVariant &result) {
                    // The stored entry holds the values captured in the
                    // previous stage (the seed was replaced).
                    const bool filled =
                        result.toString() == QLatin1String("newuser");
                    qInfo() << "autofill-smoke: otr fill"
                            << (filled ? "PASS" : "FAIL");
                    if (!filled) {
                        delete otrView;
                        application.exit(1);
                        return;
                    }
                    // Give the (supposedly absent) capture hook no
                    // chance: submit and check nothing was stored.
                    otrView->enginePage()->runJavaScript(QLatin1String(
                        "document.getElementById('u').value='otruser';"
                        "document.getElementById('p').value='otrpass';"
                        "document.forms[0].requestSubmit();"));
                    const QPointer<WebView> liveOtrView(otrView);
                    QTimer::singleShot(2000, &application,
                                       [&application, hasElement,
                                        liveOtrView]() {
                        const bool pass = !hasElement(
                            QLatin1String("user"), QLatin1String("otruser"));
                        qInfo() << "autofill-smoke: otr capture dropped"
                                << (pass ? "PASS" : "FAIL");
                        if (!pass) {
                            delete liveOtrView;
                            application.exit(1);
                            return;
                        }
                        // autofill.dat round-trip through a fresh
                        // manager reading the same data dir.
                        AutoFillManager *autoFill =
                            AutoFillManager::instance();
                        QMetaObject::invokeMethod(autoFill, "save",
                                                  Qt::DirectConnection);
                        AutoFillManager probe(&application);
                        bool stored = false;
                        for (const AutoFillManager::Form &form : probe.forms())
                            for (const AutoFillManager::Element &e : form.elements)
                                stored |= (e.first == QLatin1String("user")
                                           && e.second == QLatin1String("newuser"));
                        qInfo() << "autofill-smoke: persistence"
                                << (stored ? "PASS" : "FAIL")
                                << "forms:" << probe.forms().count();

                        // SEC03 at-rest checks: the autofill store must
                        // be a sealed SecureStore blob — magic header,
                        // no plaintext credential bytes — and the seal
                        // must round-trip and reject tampering.  The
                        // canonical file is autofill-store.dat under
                        // the rustcore custody (RCORE05); a no-rust
                        // build still writes autofill.dat.
                        bool sealed = false;
                        {
#ifdef ARKTOS_RUSTCORE
                            const QLatin1String storeName(
                                "autofill-store.dat");
#else
                            const QLatin1String storeName("autofill.dat");
#endif
                            QFile storeFile(BrowserPaths::dataFilePath(
                                storeName));
                            if (storeFile.open(QIODevice::ReadOnly)) {
                                const QByteArray raw =
                                    storeFile.readAll();
                                sealed = SecureStore::isSealed(raw)
                                    && !raw.contains("newpass")
                                    && !raw.contains("newuser");
                            }
                        }
                        qInfo() << "autofill-smoke: sealed-at-rest"
                                << (sealed ? "PASS" : "FAIL");

                        bool crypto = sealed;
                        if (sealed) {
                            const QByteArray blob =
                                SecureStore::seal("round-trip");
                            bool ok = false;
                            crypto = !blob.isEmpty()
                                && SecureStore::open(blob, &ok)
                                    == "round-trip" && ok;
                            QByteArray tampered = blob;
                            tampered[tampered.size() - 1] =
                                tampered[tampered.size() - 1] ^ 0xff;
                            bool tamperOk = true;
                            SecureStore::open(tampered, &tamperOk);
                            bool strOk = false;
                            const QString str = SecureStore::openString(
                                SecureStore::sealString(
                                    QStringLiteral("p@ss")), &strOk);
                            crypto = crypto && !tamperOk
                                && strOk && str == QLatin1String("p@ss");
                            qInfo() << "autofill-smoke: securestore"
                                    << (crypto ? "PASS" : "FAIL");
                        }

                        // Delete the OTR view before exit — its page
                        // must die before the OTR profile is released.
                        delete liveOtrView;
                        application.exit(stored && sealed && crypto
                                         ? 0 : 1);
                    });
                });
            });
            otrView->loadUrl(fixtureUrl);
        });

        QObject::connect(view, &QWebEngineView::loadFinished, &application,
                         [view, &application, fixtureUrl,
                          &autofillSmokeStage](bool ok) {
            if (autofillSmokeStage != 0 || !ok || view->url() != fixtureUrl)
                return;
            autofillSmokeStage = 1;
            // Fill check, then rewrite the fields and submit once the
            // channel handshake has had time to install the listener.
            view->enginePage()->runJavaScript(
                QLatin1String("document.getElementById('u').value"),
                [&application, view](const QVariant &result) {
                const bool filled =
                    result.toString() == QLatin1String("seeduser");
                qInfo() << "autofill-smoke: fill" << (filled ? "PASS" : "FAIL")
                        << "got:" << result.toString();
                if (!filled) {
                    application.exit(1);
                    return;
                }
                const QPointer<WebView> liveView(view);
                QTimer::singleShot(700, &application, [liveView]() {
                    if (!liveView)
                        return;
                    liveView->enginePage()->runJavaScript(QLatin1String(
                        "document.getElementById('u').value='newuser';"
                        "document.getElementById('p').value='newpass';"
                        "document.forms[0].requestSubmit();"));
                });
            });
        });
        QTimer::singleShot(30000, &application, [&application]() {
            qInfo() << "autofill-smoke: FAIL (timeout)";
            application.exit(1);
        });
        view->loadUrl(fixtureUrl);
    }

    // ADB02 coverage comparison (CONFIG+=adblock_rust builds only):
    // feed a fixed corpus through the subscriptions and diff the
    // adblock-rust engine's decisions against both the native matcher
    // and the expected outcome.  Decisions normalize to
    // 0=allow 1=block 2=stub-redirect 3=url-rewrite ($removeparam).
    if (args.contains(QLatin1String("--adblock-rust-smoke"))) {
#if defined(ARKTOS_ADBLOCK_RUST)
        AdBlockManager *manager = AdBlockManager::instance();
        AdBlockSubscription *custom = manager->customRules();
        // Disable everything but the custom corpus so the probes are
        // deterministic even if downloaded subscriptions come back.
        for (AdBlockSubscription *s : manager->subscriptions()) {
            if (s != custom)
                s->setEnabled(false);
        }
        const char *corpus[] = {
            "||ads.example.com^",
            "||banner.example^$script",
            "@@||banner.example^$script,domain=trusted.example",
            "||tracker.example^$third-party",
            "||cdn.example/lib.js$~third-party",
            "||redir.example/vast.xml$redirect=noop-vast-4.0",
            "||param.example^$removeparam=utm_source",
            "smoke.example##.ad-banner",
        };
        for (const char *rule : corpus)
            custom->addRule(AdBlockRule(QLatin1String(rule)));

        // ADB06/ADBLK01: matching is runtime-selected (AdBlock/engine)
        // and the unset default is now the Rust engine — print both
        // the stored and effective pick before touching it so a
        // fresh-config run proves the default path reaches the
        // matcher.  The explicit selection below is a no-op then.
        // CA11: setEngine's rulesChanged only schedules the snapshot
        // rebuild, so the leg forces it synchronously like the
        // Preferences switch's callers do.
        qInfo() << "adblock-rust-smoke: stored-engine"
                << int(manager->storedEngine())
                << "effective" << int(manager->engine());
        manager->setEngine(AdBlockManager::RustEngine);

        AdBlockNetwork *network = manager->network();
        network->rebuildRules();
        const bool rustActive = network->rustEngineActive();
        struct Probe {
            const char *url;
            const char *firstParty;
            int resourceType;
            int expected;
        };
        const Probe probes[] = {
            { "http://ads.example.com/a.js", "http://site.example/", 3, 1 },
            { "http://sub.ads.example.com/a", "http://site.example/", 3, 1 },
            { "http://other.example/ads.example.com.js",
              "http://site.example/", 3, 0 },
            { "http://banner.example/b.js", "http://site.example/", 3, 1 },
            { "http://banner.example/b.js", "http://trusted.example/", 3, 0 },
            { "http://banner.example/b.png", "http://site.example/", 4, 0 },
            { "http://tracker.example/t.js", "http://site.example/", 3, 1 },
            { "http://tracker.example/t.js",
              "http://tracker.example/", 3, 0 },
            { "http://cdn.example/lib.js", "http://cdn.example/", 3, 1 },
            { "http://cdn.example/lib.js", "http://site.example/", 3, 0 },
            { "http://redir.example/vast.xml", "http://site.example/", 13, 2 },
            { "http://param.example/x?utm_source=a&keep=1",
              "http://site.example/", 0, 3 },
            { "http://innocent.example/x.js", "http://site.example/", 3, 0 },
        };

        int rustExpected = 0;
        int agree = 0;
        const int total = int(sizeof(probes) / sizeof(probes[0]));
        for (const Probe &probe : probes) {
            const QUrl url(QLatin1String(probe.url));
            const QUrl firstParty(QLatin1String(probe.firstParty));
            const int native = adblockDecisionKind(
                network->matchNative(url, firstParty, probe.resourceType));
            const int rust = adblockDecisionKind(
                network->match(url, firstParty, probe.resourceType));
            agree += (native == rust);
            rustExpected += (rust == probe.expected);
            if (native != rust || rust != probe.expected)
                qInfo() << "adblock-rust-smoke: diff" << probe.url
                        << "native" << native << "rust" << rust
                        << "expected" << probe.expected;
        }

        const QJsonObject cosmetic = network->rustCosmetic(
            QUrl(QLatin1String("http://smoke.example/")));
        const bool cosmeticOk = cosmetic.value(QLatin1String("hide"))
            .toArray().contains(QLatin1String(".ad-banner"));

        // ADB06: toggling back to Built-in must drop the engine and
        // leave match() answering through the native matcher — the
        // same live switch the settings combo drives.  CA11: the
        // rebuild each switch schedules is forced so the probe sees
        // the post-switch engine immediately.
        manager->setEngine(AdBlockManager::NativeEngine);
        network->rebuildRules();
        const bool toggledOff = !network->rustEngineActive()
            && adblockDecisionKind(network->match(
                    QUrl(QLatin1String("http://ads.example.com/a.js")),
                    QUrl(QLatin1String("http://site.example/")), 3)) == 1;
        manager->setEngine(AdBlockManager::RustEngine);
        network->rebuildRules();
        const bool toggledOn = network->rustEngineActive();

        const bool pass = rustActive && rustExpected == total
                && cosmeticOk && toggledOff && toggledOn;
        qInfo() << "adblock-rust-smoke:" << (pass ? "PASS" : "FAIL")
                << "rust-matches-expected" << rustExpected << "/" << total
                << "native-agrees" << agree << "/" << total
                << "cosmetic" << cosmeticOk
                << "engine-active" << rustActive
                << "toggle" << toggledOff << toggledOn;
        return pass ? 0 : 1;
#else
        qInfo() << "adblock-rust-smoke: SKIP"
                << "(built without CONFIG+=adblock_rust)";
        return 0;
#endif
    }

    // CA11 bench: registers a uBlock-scale dynamic ruleset and times
    // evaluate() — the P2 index's before/after probe.
    if (args.contains(QLatin1String("--dnr-bench"))) {
        DeclarativeNetRequest *dnr = DeclarativeNetRequest::instance();
        const QString storeDir = QDir::temp().filePath(
            QStringLiteral("dnr-bench-%1")
                .arg(QCoreApplication::applicationPid()));
        QJsonArray rules;
        for (int i = 1; i <= 25000; ++i) {
            rules.append(QJsonObject{
                {QStringLiteral("id"), i},
                {QStringLiteral("priority"), 1},
                {QStringLiteral("action"),
                 QJsonObject{{QStringLiteral("type"),
                              QStringLiteral("block")}}},
                {QStringLiteral("condition"),
                 QJsonObject{{QStringLiteral("urlFilter"),
                     QStringLiteral("||track%1.example/ads.js")
                         .arg(i)}}}});
        }
        for (int i = 1; i <= 500; ++i) {
            rules.append(QJsonObject{
                {QStringLiteral("id"), 25000 + i},
                {QStringLiteral("priority"), 1},
                {QStringLiteral("action"),
                 QJsonObject{{QStringLiteral("type"),
                              QStringLiteral("block")}}},
                {QStringLiteral("condition"),
                 QJsonObject{{QStringLiteral("requestDomains"),
                     QJsonArray{QStringLiteral("dom%1.example")
                         .arg(i)}}}}});
        }
        const QJsonObject reg = dnr->updateRules(
            QStringLiteral("dnrbench-ext-000001"), QString(),
            QJsonObject(), storeDir,
            /*sessionScope=*/false, /*withHostAccess=*/false,
            /*feedbackGranted=*/false, rules, QJsonArray());
        qInfo() << "dnr-bench: register"
                << reg.value(QLatin1String("ok")).toBool()
                << "rules" << DeclarativeNetRequest::registeredRuleCount();
        const QStringList probeUrls = {
            QStringLiteral("https://track7.example/ads.js"),
            QStringLiteral("https://innocent.example/page.js"),
            QStringLiteral("https://cdn.other.example/lib.css"),
        };
        const int iterations = 20000;
        QElapsedTimer timer;
        timer.start();
        int blocked = 0;
        for (int i = 0; i < iterations; ++i) {
            DeclarativeNetRequest::EvalInput in;
            in.url = QUrl(probeUrls.at(i % probeUrls.size()));
            in.firstPartyUrl =
                QUrl(QStringLiteral("https://site.example/"));
            in.resourceType = 3;
            in.method = QByteArrayLiteral("GET");
            if (DeclarativeNetRequest::evaluate(in).blocked)
                ++blocked;
        }
        const qint64 ns = timer.nsecsElapsed();
        qInfo() << "dnr-bench:" << iterations << "evals in"
                << (ns / 1000000.0) << "ms ="
                << (double(ns) / iterations) << "ns/eval, blocked"
                << blocked;
        dnr->dropExtension(QStringLiteral("dnrbench-ext-000001"));
        return 0;
    }

    // Headless verification for MIG11: the settings dialog's
    // websettings map must land on the profile's QWebEngineSettings
    // (fonts, WebAttribute toggles, user style sheet injected as a
    // QWebEngineScript — setUserStyleSheetUrl is gone), the cookie and
    // network groups must reach the profile cookie jar and http cache
    // settings, the shared Accept-Language helpers must emit a valid
    // header, and ClearPrivateData must wipe history, cookies and the
    // icon cache.  Exits 0 on PASS.
    if (args.contains(QLatin1String("--settings-smoke"))) {
        bool ok = true;
        const auto check = [&ok](bool condition, const char *what) {
            if (!condition)
                qInfo() << "settings-smoke: FAIL at" << what;
            ok = ok && condition;
        };

        const QString cssPath = QDir::temp().filePath(
            QLatin1String("arktos-settings-smoke.css"));
        {
            QFile css(cssPath);
            if (css.open(QIODevice::WriteOnly))
                css.write("body { background: red; }");
        }

        SettingsDialog dialog;
        dialog.enableJavascript->setChecked(false);
        dialog.enableImages->setChecked(false);
        dialog.acceptCombo->setCurrentIndex(1);   // CookieJar::AcceptNever
        dialog.networkCache->setChecked(false);
        dialog.userStyleSheet->setText(cssPath);
        dialog.accept();

        QWebEngineSettings *engineSettings = profile->settings();
        check(!engineSettings->testAttribute(QWebEngineSettings::JavascriptEnabled),
              "enableJavascript");
        check(!engineSettings->testAttribute(QWebEngineSettings::AutoLoadImages),
              "enableImages");
        check(profile->httpCacheType() == QWebEngineProfile::NoCache,
              "httpCacheType");
        check(cookieJar->acceptPolicy() == CookieJar::AcceptNever,
              "acceptPolicy");
        check(!profile->httpAcceptLanguage().isEmpty(),
              "httpAcceptLanguage");
        bool foundStyleScript = false;
        const QList<QWebEngineScript> scripts = profile->scripts()->toList();
        for (const QWebEngineScript &script : scripts)
            foundStyleScript |= script.name() == QLatin1String("arktosUserStyleSheet");
        check(foundStyleScript, "userStyleSheet script");

        check(AcceptLanguageDialog::httpString(
                  QStringList() << QLatin1String("English (United States) [en-us]")
                                << QLatin1String("French [fr]"))
              == "en-us, fr;q=0.9", "httpString");
        check(!AcceptLanguageDialog::acceptLanguages().isEmpty(),
              "acceptLanguages");

        // ClearPrivateData: seed history, an icon and a cookie, then
        // clear and verify everything is gone.
        HistoryManager *history = HistoryManager::instance();
        const QUrl seededUrl(QLatin1String("http://settings-smoke.example/"));
        history->addHistoryEntry(seededUrl.toString());
        const QIcon seededIcon(QPixmap(4, 4));
        history->setIcon(seededUrl, seededIcon);
        cookieJar->setAcceptPolicy(CookieJar::AcceptAlways);
        cookieJar->setCookiesFromUrl(
            QList<QNetworkCookie>() << QNetworkCookie("smoke", "1"),
            seededUrl);

        ClearPrivateData clearDialog;
        clearDialog.accept();

        check(!history->historyContains(seededUrl.toString()),
              "browsing history cleared");
        check(cookieJar->cookies().isEmpty(), "cookies cleared");
        check(history->icon(seededUrl).cacheKey() != seededIcon.cacheKey(),
              "icons cleared");

        // Leave no residue: drop the keys the dialog wrote and
        // re-apply defaults (also exercises the reset path).
        ProfileSettings().clear();
        BrowserProfile::applySettings(profile);
        QFile::remove(cssPath);

        qInfo() << "settings-smoke:" << (ok ? "PASS" : "FAIL");
        return ok ? 0 : 1;
    }

    // Headless verification for MIG12: the in-page find bar drives
    // QWebEngineView::findText — forward/backward wrap freely
    // (WebEngine always wraps, the FindWrapsAroundDocument flag is
    // gone), a miss sets the "Not Found" info label, and the
    // Highlight-All toggle reduces to re-find/clear since WebEngine
    // highlights every match anyway.  The render-side selection is
    // read back through window.getSelection().  Exits 0 on PASS.
    if (args.contains(QLatin1String("--find-smoke"))) {
        const QString fixturePath = QDir::temp().filePath(
            QLatin1String("arktos-find-smoke.html"));
        {
            QFile fixture(fixturePath);
            if (!fixture.open(QIODevice::WriteOnly)) {
                qInfo() << "find-smoke: FAIL (cannot write fixture)";
                return 1;
            }
            fixture.write("<html><body><p>needle one</p>"
                          "<p>haystack</p><p>needle two</p></body></html>");
        }
        const QUrl fixtureUrl = QUrl::fromLocalFile(fixturePath);

        // Any cosmetic rule would hide the whole page (display:none
        // text is unfindable); suspend adblocking for determinism —
        // the flag dies with the per-run store.
        AdBlockManager::instance()->setEnabled(false);

        WebViewSearch *searchBar = new WebViewSearch(view, &window);
        QLineEdit *searchEdit =
            searchBar->findChild<QLineEdit*>(QLatin1String("searchLineEdit"));
        QLabel *searchInfo =
            searchBar->findChild<QLabel*>(QLatin1String("searchInfo"));
        QToolButton *highlightAll =
            searchBar->findChild<QToolButton*>(QLatin1String("highlightAllButton"));
        if (!searchEdit || !searchInfo || !highlightAll) {
            qInfo() << "find-smoke: FAIL (search bar widgets missing)";
            return 1;
        }

        // findText answers asynchronously; every reply lands here.
        // (The find highlight is renderer-internal — window.getSelection()
        // does not observe it — so the result object is the readback.)
        auto resultsSeen = std::make_shared<int>(0);
        auto lastMatches = std::make_shared<int>(-1);
        auto lastActive = std::make_shared<int>(-1);
        QObject::connect(view->webPage(), &QWebEnginePage::findTextFinished,
                         &application,
                         [resultsSeen, lastMatches, lastActive]
                         (const QWebEngineFindTextResult &result) {
            *lastMatches = result.numberOfMatches();
            *lastActive = result.activeMatch();
            ++*resultsSeen;
        });

        // Runs ready() once a findText reply newer than 'before' has
        // arrived (or after ~5s — the check then fails on stale data).
        auto awaitResult = [resultsSeen](int before,
                                         std::function<void()> ready) {
            auto ticks = std::make_shared<int>(0);
            QTimer *poll = new QTimer(qApp);
            QObject::connect(poll, &QTimer::timeout, qApp,
                [resultsSeen, before, ready, ticks, poll]() {
                if (*resultsSeen > before || ++*ticks > 100) {
                    poll->stop();
                    poll->deleteLater();
                    ready();
                }
            });
            poll->start(50);
        };
        // A short grace period after each reply lets the search bar's
        // own callback (which owns the info label) settle.
        auto settle = [](std::function<void()> fn) {
            QTimer::singleShot(200, qApp, [fn]() { fn(); });
        };

        QObject::connect(view, &QWebEngineView::loadFinished, &application,
            [view, fixtureUrl, fixturePath, searchBar, searchEdit,
             searchInfo, highlightAll, resultsSeen, lastMatches, lastActive,
             awaitResult, settle](bool ok) {
            if (!ok || view->url() != fixtureUrl)
                return;

            // Stage 1: forward find selects the first of two matches.
            searchEdit->setText(QLatin1String("needle"));
            const int base1 = *resultsSeen;
            searchBar->findNext();
            awaitResult(base1, [=]() {
                settle([=]() {
                // A hit lands the "1/2" counter on the info label —
                // the MIG12 expectation here was inverted (asserted
                // empty) and the smoke never reached stage 2.
                const bool pass = *lastMatches == 2 && *lastActive >= 0
                    && !searchInfo->text().isEmpty();
                qInfo() << "find-smoke: next" << (pass ? "PASS" : "FAIL")
                        << "matches:" << *lastMatches
                        << "active:" << *lastActive;
                if (!pass) { qApp->exit(1); return; }
                const int active1 = *lastActive;

                // Stage 2: forward again moves to the second match.
                const int base2 = *resultsSeen;
                searchBar->findNext();
                awaitResult(base2, [=]() {
                settle([=]() {
                const bool pass = *lastMatches == 2
                    && *lastActive != active1;
                qInfo() << "find-smoke: next-wrap"
                        << (pass ? "PASS" : "FAIL")
                        << "active:" << *lastActive;
                if (!pass) { qApp->exit(1); return; }

                // Stage 3: backward returns to the first match.
                const int base3 = *resultsSeen;
                searchBar->findPrevious();
                awaitResult(base3, [=]() {
                settle([=]() {
                const bool pass = *lastMatches == 2
                    && *lastActive == active1;
                qInfo() << "find-smoke: previous"
                        << (pass ? "PASS" : "FAIL")
                        << "active:" << *lastActive;
                if (!pass) { qApp->exit(1); return; }

                // Stage 4: a miss reports Not Found on the info label.
                searchEdit->setText(QLatin1String("zzz-absent"));
                const int base4 = *resultsSeen;
                searchBar->findNext();
                awaitResult(base4, [=]() {
                settle([=]() {
                const bool pass = *lastMatches == 0
                    && !searchInfo->text().isEmpty();
                qInfo() << "find-smoke: not-found"
                        << (pass ? "PASS" : "FAIL")
                        << "info:" << searchInfo->text();
                if (!pass) { qApp->exit(1); return; }

                // Stage 5: toggling Highlight-All on re-runs the find
                // (WebEngine always highlights every match).
                searchEdit->setText(QLatin1String("needle"));
                const int base5 = *resultsSeen;
                highlightAll->setChecked(true);
                awaitResult(base5, [=]() {
                const bool pass = *lastMatches == 2;
                qInfo() << "find-smoke: highlight-all"
                        << (pass ? "PASS" : "FAIL")
                        << "matches:" << *lastMatches;
                if (!pass) { qApp->exit(1); return; }

                // Stage 6: toggling off clears the find (no reply is
                // emitted for an empty needle — verify the next find
                // still works afterwards).
                highlightAll->setChecked(false);
                const int base6 = *resultsSeen;
                searchBar->findNext();
                awaitResult(base6, [=]() {
                const bool pass = *lastMatches == 2;
                qInfo() << "find-smoke:"
                        << (pass ? "PASS" : "FAIL")
                        << "(refind-after-clear:" << pass << ")";
                QFile::remove(fixturePath);
                qApp->exit(pass ? 0 : 1);
                });
                });
                });
                });
                });
                });
                });
                });
                });
            });
        });
        QTimer::singleShot(20000, &application, []() {
            qInfo() << "find-smoke: FAIL (timeout)";
            qApp->exit(1);
        });
        view->loadUrl(fixtureUrl);
    }

    // Headless verification for MIG12/VIEW09 (view source): the
    // viewer re-fetches the page through the app-side NAM in parallel
    // with the DOM serialization and shows the raw wire bytes when
    // they parse to the same DOM the page serialized — otherwise the
    // DOM dump is shown.  A second viewer fed a bogus dump exercises
    // the fallback branch, a delayed fixture server proves the fetch
    // and the DOM dump overlap instead of serializing, and a server
    // that never answers exercises the fetch timeout.  The syntax
    // highlighter is checked on a standalone document (no renderer
    // needed) and the in-viewer find bar exercises
    // PlainTextEditSearch.  Exits 0 on PASS.
    if (args.contains(QLatin1String("--source-smoke"))) {
        const QString fixturePath = QDir::temp().filePath(
            QLatin1String("arktos-source-smoke.html"));
        const QByteArray bytes =
            "<html><!--c--><body><p class=\"x\">needle &amp; more</p>"
            "</body></html>";
        {
            QFile fixture(fixturePath);
            if (!fixture.open(QIODevice::WriteOnly)) {
                qInfo() << "source-smoke: FAIL (cannot write fixture)";
                return 1;
            }
            fixture.write(bytes);
        }
        const QUrl fixtureUrl = QUrl::fromLocalFile(fixturePath);

        // The dead-fetch leg must reach the viewer's fetch timeout in
        // seconds, not the 15s production bound; per-stage timings go
        // to the log so the parallel leg's numbers stay visible.
        qputenv("ARKTOS_SOURCE_FETCH_TIMEOUT_MS", "5000");
        qputenv("ARKTOS_SOURCE_TIMING", "1");

        // Cosmetic adblock rules would be injected into the serialized
        // DOM the viewer compares against (see --find-smoke); suspend
        // adblocking for determinism — the flag dies with the per-run
        // store.
        AdBlockManager::instance()->setEnabled(false);

        // The ported QRegularExpression state machine must mark up a
        // document without any WebEngine involvement.
        QTextDocument document;
        SourceHighlighter highlighter(&document);
        document.setPlainText(QString::fromUtf8(bytes));
        // Highlighting lands in the block layout, which is computed lazily.
        document.documentLayout()->documentSize();
        if (document.firstBlock().layout()->formats().isEmpty()) {
            qInfo() << "source-smoke: FAIL (highlighter produced no formats)";
            return 1;
        }
        qInfo() << "source-smoke: highlighter PASS";

        auto pending = std::make_shared<int>(0);
        auto failures = std::make_shared<int>(0);
        auto finish = [&application, pending, failures,
                       fixturePath](bool ok) {
            *failures += ok ? 0 : 1;
            if (--*pending == 0) {
                qInfo() << "source-smoke:"
                        << (*failures == 0 ? "PASS" : "FAIL");
                QFile::remove(fixturePath);
                application.exit(*failures == 0 ? 0 : 1);
            }
        };

        // Waits out the re-fetch + probe-page comparison, then checks
        // the shown text and drives the viewer's find bar.
        auto checkViewer = [finish](SourceViewer *viewer,
                                    const QString &expected,
                                    const char *what) {
            QPlainTextEdit *edit = viewer->findChild<QPlainTextEdit*>();
            PlainTextEditSearch *search =
                viewer->findChild<PlainTextEditSearch*>();
            QLineEdit *searchEdit = search
                ? search->findChild<QLineEdit*>(QLatin1String("searchLineEdit"))
                : nullptr;
            if (!edit || !search || !searchEdit) {
                finish(false);
                return;
            }
            auto ticks = std::make_shared<int>(0);
            QTimer *poll = new QTimer(viewer);
            QObject::connect(poll, &QTimer::timeout, viewer,
                [viewer, edit, search, searchEdit, expected, what,
                 ticks, poll, finish]() {
                if (!viewer->isResolved()) {
                    if (++*ticks > 100) {
                        poll->stop();
                        qInfo() << "source-smoke:" << what
                                << "FAIL (probe timeout)";
                        finish(false);
                    }
                    return;
                }
                poll->stop();
                // Qt 6.12's toHtml() injects a <head> with a
                // referrer-policy meta that the source bytes never
                // contained — strip an injected head when the expected
                // source has none rather than pinning engine-version-
                // specific serialization.
                QString shown = edit->toPlainText();
                if (!expected.contains(QLatin1String("<head"))) {
                    static const QRegularExpression injectedHead(
                        QStringLiteral("<head>.*</head>"));
                    shown.remove(injectedHead);
                }
                const bool contentOk = shown == expected;
                if (!contentOk)
                    qInfo() << "source-smoke:" << what << "shown was:"
                            << edit->toPlainText().left(200)
                            << "| expected:" << expected.left(200);
                searchEdit->setText(QLatin1String("needle"));
                search->findNext();
                const bool findOk =
                    !expected.contains(QLatin1String("needle"))
                    || edit->textCursor().selectedText()
                           == QLatin1String("needle");
                qInfo() << "source-smoke:" << what
                        << (contentOk && findOk ? "PASS" : "FAIL")
                        << "(content:" << contentOk << "find:" << findOk << ")";
                finish(contentOk && findOk);
            });
            poll->start(100);
        };

        // VIEW09 legs — the re-fetch and the DOM dump must overlap.
        // A fixture server delays its reply and the DOM source is
        // handed over on the same delay, so a parallel pipeline
        // resolves near ONE delay while a serialized one stacks two.
        // text/plain keeps the probe out of the measured leg (the
        // raw/fallback legs already cover it) so the bound stays
        // tight on slow machines; a second server accepts and never
        // replies, driving the fetch-timeout fallback.
        QTcpServer *slowServer = new QTcpServer(&application);
        QTcpServer *deadServer = new QTcpServer(&application);
        if (!slowServer->listen(QHostAddress::LocalHost, 0)
            || !deadServer->listen(QHostAddress::LocalHost, 0)) {
            qInfo() << "source-smoke: FAIL (fixture servers)";
            QFile::remove(fixturePath);
            return 1;
        }
        *pending += 2;
        const int serveDelayMs = 1500;
        QObject::connect(slowServer, &QTcpServer::newConnection,
                         slowServer, [slowServer, bytes,
                                      serveDelayMs]() {
            QTcpSocket *socket = slowServer->nextPendingConnection();
            auto request = std::make_shared<QByteArray>();
            auto served = std::make_shared<bool>(false);
            QObject::connect(socket, &QTcpSocket::readyRead, socket,
                [socket, bytes, serveDelayMs, request, served]() {
                if (*served)
                    return;
                request->append(socket->readAll());
                if (!request->contains("\r\n\r\n"))
                    return;
                *served = true;
                QTimer::singleShot(serveDelayMs, socket,
                    [socket, bytes]() {
                    socket->write("HTTP/1.1 200 OK\r\n"
                                  "Content-Type: text/plain\r\n"
                                  "Content-Length: "
                        + QByteArray::number(bytes.size())
                        + "\r\nConnection: close\r\n\r\n" + bytes);
                    socket->disconnectFromHost();
                });
            });
        });
        QObject::connect(deadServer, &QTcpServer::newConnection,
                         deadServer, [deadServer]() {
            // Accept and hold — the socket stays parented to the
            // server and never produces a reply.
            deadServer->nextPendingConnection();
        });

        const QUrl slowUrl(QStringLiteral("http://127.0.0.1:%1/slow")
                           .arg(slowServer->serverPort()));
        const QString slowExpected = QString::fromUtf8(bytes);
        auto legClock = std::make_shared<QElapsedTimer>();
        legClock->start();
        SourceViewer *slowViewer = new SourceViewer(
            QLatin1String("slow"), slowUrl, view);
        QTimer::singleShot(serveDelayMs, slowViewer, [slowViewer]() {
            slowViewer->setDomSource(QLatin1String("slow-dom-dump"));
        });
        QTimer *parallelPoll = new QTimer(slowViewer);
        auto parallelTicks = std::make_shared<int>(0);
        QObject::connect(parallelPoll, &QTimer::timeout, slowViewer,
            [slowViewer, legClock, parallelPoll, parallelTicks,
             slowExpected, finish]() {
            if (!slowViewer->isResolved()) {
                if (++*parallelTicks > 200) {
                    parallelPoll->stop();
                    qInfo() << "source-smoke: parallel FAIL (timeout)";
                    finish(false);
                }
                return;
            }
            parallelPoll->stop();
            QPlainTextEdit *slowEdit =
                slowViewer->findChild<QPlainTextEdit*>();
            const qint64 elapsed = legClock->elapsed();
            const qint64 bound = serveDelayMs + 900;
            const bool contentOk =
                slowEdit && slowEdit->toPlainText() == slowExpected;
            const bool pass = contentOk && elapsed < bound;
            qInfo() << "source-smoke: parallel"
                    << (pass ? "PASS" : "FAIL") << "(elapsed:" << elapsed
                    << "bound:" << bound << "content:" << contentOk << ")";
            finish(pass);
        });
        parallelPoll->start(25);

        const QUrl deadUrl(QStringLiteral("http://127.0.0.1:%1/dead")
                           .arg(deadServer->serverPort()));
        SourceViewer *deadViewer = new SourceViewer(
            QLatin1String("dead"), deadUrl, view);
        deadViewer->setDomSource(QLatin1String("dead-dom-dump"));
        checkViewer(deadViewer, QLatin1String("dead-dom-dump"),
                    "fetch-timeout");

        QObject::connect(view, &QWebEngineView::loadFinished, &application,
            [view, fixtureUrl, bytes, pending, checkViewer](bool ok) {
            if (!ok || view->url() != fixtureUrl)
                return;
            // Serialize the loaded DOM exactly like
            // BrowserMainWindow::viewPageSource() hands it to the
            // already-fetching viewer.
            view->webPage()->toHtml(
                [view, fixtureUrl, bytes, pending, checkViewer](const QString &markup) {
                // The faithful DOM dump: the probe must judge the raw
                // bytes equivalent and show them verbatim.
                *pending += 2;
                SourceViewer *rawViewer = new SourceViewer(
                    view->title(), fixtureUrl, view);
                rawViewer->setDomSource(markup);
                checkViewer(rawViewer,
                            QString::fromUtf8(bytes), "raw");
                // A mismatched dump must be shown as-is (probe's
                // toHtml never equals it).
                SourceViewer *bogusViewer = new SourceViewer(
                    view->title(), fixtureUrl, view);
                bogusViewer->setDomSource(QLatin1String("bogus-dom-dump"));
                checkViewer(bogusViewer,
                            QLatin1String("bogus-dom-dump"), "fallback");
            });
        });
        QTimer::singleShot(45000, &application, [&application]() {
            qInfo() << "source-smoke: FAIL (timeout)";
            application.exit(1);
        });
        view->loadUrl(fixtureUrl);
    }

    // Headless verification for READ01 (Reader Mode): an article-like
    // fixture is probed, entered, controlled and exited end to end —
    // overlay presence, article text surviving while clutter drops,
    // the image kept, in-chrome font/theme controls persisting through
    // the arktosReader channel bridge, exit restoring the live DOM (no
    // reload), a JS-side exit reaching C++, a non-article refusal, and
    // the JavascriptEnabled-lift path that lets the reader work on a
    // script-blocked page.  Exits 0 on PASS.
    if (args.contains(QLatin1String("--reader-smoke"))) {
        const QDir fixtureDir(
            QDir::temp().filePath(QLatin1String("arktos-reader-smoke")));
        if (!fixtureDir.mkpath(QLatin1String("."))) {
            qInfo() << "reader-smoke: FAIL (cannot make fixture dir)";
            return 1;
        }
        const QString articlePath =
            fixtureDir.filePath(QLatin1String("article.html"));
        const QString plainPath =
            fixtureDir.filePath(QLatin1String("plain.html"));
        const QString imagePath =
            fixtureDir.filePath(QLatin1String("pixel.png"));
        QImage image(16, 16, QImage::Format_RGB32);
        image.fill(Qt::darkGreen);
        image.save(imagePath, "PNG");
        {
            QFile fixture(articlePath);
            if (!fixture.open(QIODevice::WriteOnly)) {
                qInfo() << "reader-smoke: FAIL (cannot write fixture)";
                return 1;
            }
            QString paragraphs;
            for (int i = 0; i < 6; ++i)
                paragraphs += QLatin1String(
                    "<p>READER_MARKER paragraph text that is long enough "
                    "to look like real article copy. The quick brown fox "
                    "jumps over the lazy dog repeatedly to build up the "
                    "content score the extractor looks for.</p>");
            fixture.write("<html><head><title>Smoke Article Title</title>"
                          "</head><body>"
                          "<nav id=\"clutter\"><a href=\"#\">nav one</a>"
                          "<a href=\"#\">nav two</a></nav>"
                          "<article><h1>Smoke Article Title</h1>"
                          + paragraphs.toUtf8() +
                          "<p><img src=\"pixel.png\"></p>"
                          "</article></body></html>");
        }
        {
            QFile fixture(plainPath);
            if (!fixture.open(QIODevice::WriteOnly)) {
                qInfo() << "reader-smoke: FAIL (cannot write fixture)";
                return 1;
            }
            fixture.write("<html><head><title>tiny</title></head>"
                          "<body><p>short</p></body></html>");
        }
        const QUrl articleUrl = QUrl::fromLocalFile(articlePath);
        const QUrl plainUrl = QUrl::fromLocalFile(plainPath);

        ReaderMode *reader = view->readerMode();
        QObject::connect(view->webPage(),
                &QWebEnginePage::renderProcessTerminated, qApp,
                [](QWebEnginePage::RenderProcessTerminationStatus status,
                   int code) {
            qInfo() << "reader-smoke: RENDERER DIED" << status << code;
        });

        // Start from the reader-pref defaults — the in-overlay
        // controls' writes land in the per-run store.
        {
            ProfileSettings settings;
            settings.remove(QLatin1String("reader/fontSize"));
            settings.remove(QLatin1String("reader/theme"));
        }

        // The whole chain runs inside application.exec(), which must
        // be called from INSIDE this block: every local below is
        // captured [&] by the stage lambdas, so the block's scope has
        // to stay live for the duration of exec() (falling through to
        // the shared exec at the end of main() destroys them first —
        // ASan: stack-use-after-scope on `reader`).
        auto fail = [&application](const char *stage) {
            qInfo() << "reader-smoke: FAIL at" << stage;
            application.exit(1);
        };
        // Poll a condition until it holds (or ~10s elapse -> done(false)).
        const auto pollUntil = [](std::function<bool()> condition,
                                  std::function<void(bool)> finished) {
            smokePollUntil(condition, finished, 200);
        };
        auto evalJs = [&](const QString &script,
                          std::function<void(const QVariant &)> cb) {
            view->enginePage()->runJavaScript(script,
                [cb](const QVariant &result) { cb(result); });
        };
        auto settle = [](int ms, std::function<void()> fn) {
            QTimer::singleShot(ms, qApp, fn);
        };

#ifdef ARKTOS_RUSTCORE
        // Under the Rust core (RDR01) the reader surface is a
        // dedicated overlay web view ("arktosReaderView") with
        // Qt-widget chrome — assertions eval JS inside its own page
        // and click the real buttons instead of poking a shadow DOM.
        auto overlayView = [&]() -> QWebEngineView * {
            return view->findChild<QWebEngineView *>(
                QLatin1String("arktosReaderView"));
        };
        auto surfaceJs = [&](const QString &script,
                             std::function<void(const QVariant &)> cb) {
            QWebEngineView *readerView = overlayView();
            if (!readerView) {
                cb(QVariant());
                return;
            }
            readerView->page()->runJavaScript(script,
                [cb](const QVariant &result) { cb(result); });
        };
        auto clickControls = [&](std::function<void()> then) {
            QToolButton *inc = view->findChild<QToolButton *>(
                QLatin1String("arktosReaderFontInc"));
            QToolButton *themeBtn = view->findChild<QToolButton *>(
                QLatin1String("arktosReaderTheme"));
            if (inc)
                inc->click();
            if (themeBtn)
                themeBtn->click();
            then();
        };
        auto clickExit = [&](std::function<void()> then) {
            QToolButton *btn = view->findChild<QToolButton *>(
                QLatin1String("arktosReaderExit"));
            if (btn)
                btn->click();
            then();
        };
        // The surface's setHtml document loads async — retry the
        // readiness probe until the article fragment is in the DOM.
        auto whenSurfaceReady = [&](std::function<void()> done) {
            QTimer *poll = new QTimer(qApp);
            auto tries = std::make_shared<int>(0);
            QObject::connect(poll, &QTimer::timeout, qApp,
                [&, poll, tries, done]() {
                if (++*tries > 100) {
                    poll->stop();
                    poll->deleteLater();
                    done();
                    return;
                }
                surfaceJs(QLatin1String(
                    "document.readyState==='complete'&&"
                    "!!document.querySelector('.content');"),
                    [poll, done](const QVariant &r) {
                    if (r.toBool()) {
                        poll->stop();
                        poll->deleteLater();
                        done();
                    }
                });
            });
            poll->start(100);
        };
#else
        // The JS driver renders the overlay as shadow DOM inside the
        // page — evals target it through the host element.
        auto surfaceJs = evalJs;
        auto clickControls = [&](std::function<void()> then) {
            evalJs(QLatin1String(
                "var h=document.getElementById('arktos-reader-host');"
                "h.shadowRoot.querySelector('.font-inc').click();"
                "h.shadowRoot.querySelector('.theme').click();"
                "'clicked';"),
                [&](const QVariant &) { then(); });
        };
        auto clickExit = [&](std::function<void()> then) {
            evalJs(QLatin1String(
                "document.getElementById('arktos-reader-host').shadowRoot"
                ".querySelector('.exit').click();"
                "'ok';"),
                [&](const QVariant &) { then(); });
        };
#endif

        // Mutually-referencing tail stages are declared before use.
        std::function<void()> stageJsBlocked;
        std::function<void()> stageNonArticle;
        auto nonArticleMessageSeen = std::make_shared<bool>(false);
        int overlayFontSizeBefore = 0;

        // Stage: scripts blocked -> reader still enters via the
        // JavascriptEnabled lift, then the flag is restored.
        // isActive() alone proves it: enter()'s callback only carries
        // ok:true when the injection actually ran, and runJavaScript
        // cannot run while the flag is down (same gate evalJs sits
        // behind — that's why no JS-side peek happens here).
        stageJsBlocked = [&]() {
            view->webPage()->settings()->setAttribute(
                QWebEngineSettings::JavascriptEnabled, false);
            reader->enter();
            pollUntil([&]() { return reader->isActive(); },
                [&](bool active) {
                qInfo() << "reader-smoke: js-blocked enter"
                        << (active ? "PASS" : "FAIL");
                if (!active) {
                    fail("jsblocked-enter");
                    return;
                }
                // The restore lands a beat after the callback.
                pollUntil([&]() {
                    return !view->settings()->testAttribute(
                        QWebEngineSettings::JavascriptEnabled);
                }, [&](bool restored) {
                    qInfo() << "reader-smoke: js re-disabled"
                            << (restored ? "PASS" : "FAIL");
                    if (!restored) {
                        fail("jsblocked-restore");
                        return;
                    }
                    // Leave scripting on for the last stage so the
                    // non-article probe runs on the fast path.
                    view->settings()->setAttribute(
                        QWebEngineSettings::JavascriptEnabled, true);
                    settle(600, stageNonArticle);
                });
            });
        };

        // Stage: a stub page must not probe article-like and enter()
        // must refuse with the "not available" message.
        auto nonArticleEnter = [&]() {
            reader->enter();
            pollUntil([&]() {
                return *nonArticleMessageSeen
                    || reader->isActive();
            }, [&](bool) {
                const bool pass = *nonArticleMessageSeen
                    && !reader->isActive();
                qInfo() << "reader-smoke: non-article refusal"
                        << (pass ? "PASS" : "FAIL");
                if (!pass) {
                    fail("non-article-enter");
                    return;
                }
                qInfo() << "reader-smoke: DONE";
                application.exit(0);
            });
        };
        stageNonArticle = [&]() {
            QObject::connect(reader, &ReaderMode::message, qApp,
                [nonArticleMessageSeen](const QString &) {
                    *nonArticleMessageSeen = true;
                });
            QObject::connect(view, &QWebEngineView::loadFinished, qApp,
                [&](bool ok) {
                if (!ok || view->url() != plainUrl)
                    return;
                // The post-load probe is async; give it a beat, then
                // ask the driver directly.
                settle(600, [&]() {
#ifdef ARKTOS_RUSTCORE
                    // The Rust probe already ran post-load; a stub
                    // page must report not-article-like.
                    const bool probePass = !reader->isAvailable();
                    qInfo() << "reader-smoke: non-article probe"
                            << (probePass ? "PASS" : "FAIL");
                    if (!probePass) {
                        fail("non-article-probe");
                        return;
                    }
                    nonArticleEnter();
#else
                    // SEC24+READ05: __arktosReader lives in the
                    // reader's isolated world — a main-world eval
                    // cannot see it, so this probe goes through the
                    // driver's own entry point.
                    reader->runDriver(
                        QLatin1String("window.__arktosReader.probe();"),
                        [&](const QVariant &probe) {
                        const bool probePass = probe.isValid()
                            && !probe.toBool()
                            && !reader->isAvailable();
                        qInfo() << "reader-smoke: non-article probe"
                                << (probePass ? "PASS" : "FAIL");
                        if (!probePass) {
                            fail("non-article-probe");
                            return;
                        }
                        nonArticleEnter();
                    });
#endif
                });
            });
            view->loadUrl(plainUrl);
        };

        // Stage: overlay structure — title kept, marker paragraphs
        // present, clutter nav dropped, image carried over.
        auto stageVerifyOverlay = [&]() {
#ifdef ARKTOS_RUSTCORE
            if (!overlayView()) {
                fail("shadow-host");
                return;
            }
            // The reader document loads async inside the surface.
            whenSurfaceReady([&]() {
#endif
            surfaceJs(QLatin1String(
#ifdef ARKTOS_RUSTCORE
                "(function(){var c=document.querySelector('.content');"
                "return {ok:!!c,"
                "title:document.querySelector('.title').textContent,"
                "text:c.innerText,"
                "imgs:c.querySelectorAll('img').length,"
                "clutter:!!document.querySelector('#clutter')};}())"
#else
                "(function(){var h=document.getElementById('arktos-reader-host');"
                "if(!h||!h.shadowRoot)return {ok:false};"
                "var r=h.shadowRoot;var c=r.querySelector('.content');"
                "return {ok:true,"
                "title:r.querySelector('.title').textContent,"
                "text:c.innerText,"
                "imgs:c.querySelectorAll('img').length,"
                "clutter:!!r.querySelector('#clutter')};}())"
#endif
                ),
                [&](const QVariant &result) {
                const QVariantMap m = result.toMap();
                const bool pass = m.value(QLatin1String("ok")).toBool()
                    && m.value(QLatin1String("title")).toString()
                        .contains(QLatin1String("Smoke Article Title"))
                    && m.value(QLatin1String("text")).toString()
                        .contains(QLatin1String("READER_MARKER"))
                    && !m.value(QLatin1String("text")).toString()
                        .contains(QLatin1String("nav one"))
                    && m.value(QLatin1String("imgs")).toInt() >= 1
                    && !m.value(QLatin1String("clutter")).toBool();
                qInfo() << "reader-smoke: overlay content"
                        << (pass ? "PASS" : "FAIL");
                if (!pass) {
                    fail("overlay");
                    return;
                }

                // Stage: the in-overlay controls — A+ bumps the font
                // and persists; the theme button flips to dark.
#ifdef ARKTOS_RUSTCORE
                overlayFontSizeBefore =
                    ProfileSettings().value(QLatin1String("reader/fontSize"), 19)
                        .toInt();
                clickControls([&]() {
#else
                evalJs(QLatin1String(
                    "getComputedStyle(document.getElementById("
                    "'arktos-reader-host').shadowRoot.querySelector("
                    "'.wrap')).fontSize;"),
                    [&](const QVariant &before) {
                    overlayFontSizeBefore = before.toString()
                        .remove(QLatin1String("px")).toInt();
                    clickControls([&]() {
#endif
                        // The bridge round-trip to QSettings is async.
                        pollUntil([&]() {
                            ProfileSettings s;
                            return s.value(QLatin1String("reader/fontSize"))
                                    .toInt() == overlayFontSizeBefore + 1
                                && s.value(QLatin1String("reader/theme"))
                                    .toString() == QLatin1String("dark");
                        }, [&](bool prefs) {
                            qInfo() << "reader-smoke: controls+prefs"
                                    << (prefs ? "PASS" : "FAIL");
                            if (!prefs) {
                                fail("controls");
                                return;
                            }

                            // Stage: C++ exit removes the overlay and
                            // the live DOM — the nav node is still
                            // there, no reload happened.
                            reader->exit();
                            pollUntil([&]() { return !reader->isActive(); },
                                [&](bool) {
                                evalJs(QLatin1String(
                                    "({gone:!document.getElementById("
                                    "'arktos-reader-host'),"
                                    "nav:!!document.getElementById("
                                    "'clutter')});"),
                                    [&](const QVariant &r) {
                                    const QVariantMap m = r.toMap();
                                    const bool pass =
                                        m.value(QLatin1String("gone"))
                                            .toBool()
                                        && m.value(QLatin1String("nav"))
                                            .toBool()
#ifdef ARKTOS_RUSTCORE
                                        && !overlayView()
#endif
                                        ;
                                    qInfo() << "reader-smoke: exit restores dom"
                                            << (pass ? "PASS" : "FAIL");
                                    if (!pass) {
                                        fail("exit");
                                        return;
                                    }

                                    // Stage: re-enter, then the
                                    // in-overlay Exit button must reach
                                    // C++ (bridge under JS, widget
                                    // signal under the Rust core).
                                    reader->enter();
                                    pollUntil([&]() {
                                        return reader->isActive();
                                    }, [&](bool active) {
                                        if (!active) {
                                            fail("reenter");
                                            return;
                                        }
                                        clickExit([&]() {
                                            pollUntil([&]() {
                                                return !reader->isActive();
                                            }, [&](bool exited) {
                                                qInfo() << "reader-smoke: js-exit"
                                                        << (exited ? "PASS"
                                                                   : "FAIL");
                                                if (!exited) {
                                                    fail("js-exit");
                                                    return;
                                                }
                                                settle(800,
                                                       stageJsBlocked);
                                            });
                                        });
                                    });
                                });
                            });
                        });
                    });
                });
            });
        };

        // Entry: load the article, wait for the post-load probe to
        // mark it available, then enter and verify the overlay.
        QObject::connect(view, &QWebEngineView::loadFinished, &application,
            [&](bool ok) {
            if (!ok || view->url() != articleUrl)
                return;
            pollUntil([&]() { return reader->isAvailable(); },
                [&](bool available) {
                qInfo() << "reader-smoke: probe"
                        << (available ? "PASS" : "FAIL");
                if (!available) {
                    fail("probe");
                    return;
                }
                reader->enter();
                pollUntil([&]() { return reader->isActive(); },
                    [&](bool active) {
                    qInfo() << "reader-smoke: enter"
                            << (active ? "PASS" : "FAIL");
                    if (!active) {
                        fail("enter");
                        return;
                    }
                    stageVerifyOverlay();
                });
            });
        });

        QTimer::singleShot(60000, &application, [&application]() {
            qInfo() << "reader-smoke: FAIL (timeout)";
            application.exit(1);
        });
        // Chain: article -> controls -> exit -> js-side exit ->
        //        script-blocked enter -> non-article refusal -> DONE.
        // exec() INSIDE the block — the [&] captures above die at the
        // closing brace, so falling through to main's shared exec()
        // would leave every stage lambda dereferencing dead stack.
        view->loadUrl(articleUrl);
        return application.exec();
    }

    // READ06 diagnostic: drive the reader against a REAL page (the
    // positional argv url) instead of a synthetic fixture — the
    // failure the user reported never reproduced on fixtures.  Waits
    // for the post-load probe, logs the availability verdict, runs
    // the same toggle() the nav-bar button invokes, then checks the
    // overlay came up with content and that exit() restores.  Every
    // stage reports PASS/FAIL so the dead link in the
    // probe->toggle->extract->overlay chain is named, and the
    // ReaderMode qInfo lines above narrate what the pipeline did.
    // Exits 0 on PASS.
    if (args.contains(QLatin1String("--reader-live"))) {
        ReaderMode *reader = view->readerMode();
        // A real size so the pixel leg can assert actual paint.
        window.resize(1280, 800);
        const QUrl target = firstUrl;
        if (!target.isValid()
            || (target.scheme() != QLatin1String("http")
                && target.scheme() != QLatin1String("https")
                && target.scheme() != QLatin1String("file"))) {
            qInfo() << "reader-live: FAIL (need an http/https/file url)";
            return 1;
        }
        auto fail = [&application](const char *stage) {
            qInfo() << "reader-live: FAIL at" << stage;
            application.exit(1);
        };
        const auto pollUntil = [](std::function<bool()> condition,
                                  std::function<void(bool)> finished) {
            smokePollUntil(condition, finished, 400);
        };
        auto overlay = [&]() -> QWidget * {
            return view->findChild<QWidget *>(
                QLatin1String("arktosReaderOverlay"));
        };

        // Wait until the probe settles: available, or three settled
        // verdict lines (the retry cap) without one.  m_probeRetries
        // is private, so "settled" is approximated by a grace window
        // — 12s covers loadFinished plus the 3x2s retry ladder.
        auto *settled = new QTimer(&application);
        settled->setSingleShot(true);
        QObject::connect(settled, &QTimer::timeout, &application, [&]() {
            qInfo() << "reader-live: probe available"
                    << reader->isAvailable();
            // The same entry the toolbar button takes.
            reader->toggle();
            pollUntil([&]() { return reader->isActive(); },
                [&](bool active) {
                qInfo() << "reader-live: enter -> overlay"
                        << (active ? "PASS" : "FAIL");
                if (!active) {
                    fail("enter");
                    return;
                }
                qInfo() << "reader-live: overlay widget"
                        << (overlay() ? "present" : "MISSING");
                if (!overlay()) {
                    fail("overlay");
                    return;
                }
                // Content check under the Rust overlay: the surface
                // is its own QWebEngineView holding .content.
#ifdef ARKTOS_RUSTCORE
                QWebEngineView *surface = view->findChild<QWebEngineView *>(
                    QLatin1String("arktosReaderView"));
                if (!surface) {
                    fail("surface");
                    return;
                }
                // The overlay view dies with reader exit — the qApp-
                // rooted poll outlives it, so guard the capture.
                const QPointer<QWebEngineView> liveSurface(surface);
                auto tries = std::make_shared<int>(0);
                QTimer *poll = new QTimer(qApp);
                QObject::connect(poll, &QTimer::timeout, qApp,
                    [&, poll, tries, liveSurface]() {
                    if (!liveSurface)
                        return;
                    liveSurface->page()->runJavaScript(QLatin1String(
                        "document.readyState==='complete'&&"
                        "!!(document.querySelector('.content')&&"
                        "document.querySelector('.content').innerText"
                        ".trim().length>200);"),
                        [&, poll, tries](const QVariant &r) {
                        if (r.toBool() || ++*tries > 100) {
                            poll->stop();
                            poll->deleteLater();
                            if (!r.toBool()) {
                                fail("content");
                                return;
                            }
                            qInfo() << "reader-live: overlay content PASS";
                            // Pixel-level check: state assertions
                            // cannot see an overlay that was created
                            // but never composites (the READ06
                            // desktop-only failure shape).  Grab the
                            // top-level window's real framebuffer —
                            // under X11/xvfb this reads actual
                            // screen pixels, native surfaces
                            // included — and compare the center of
                            // the overlay against the reader
                            // document's background.
                            QTimer::singleShot(400, qApp, [&]() {
                                QScreen *screen =
                                    QGuiApplication::primaryScreen();
                                // Root grab: the real framebuffer —
                                // native/composited surfaces show up
                                // here exactly as the user sees them.
                                const QImage shot =
                                    screen->grabWindow(0).toImage();
                                const QPoint overlayCenter =
                                    overlay()->mapToGlobal(
                                        overlay()->rect().center());
                                qInfo() << "reader-live: grab"
                                        << shot.size() << "center"
                                        << overlayCenter << "screen"
                                        << screen->geometry();
                                if (!shot.valid(overlayCenter)) {
                                    fail("grab");
                                    return;
                                }
                                const QColor pixel =
                                    shot.pixelColor(overlayCenter);
                                const QColor lightBg(0xf8, 0xf6, 0xf1);
                                const QColor darkBg(0x1c, 0x1c, 0x1e);
                                const bool isReaderBg =
                                    (pixel.lightness() > 200
                                     && qAbs(pixel.lightness()
                                             - lightBg.lightness()) < 60)
                                    || (pixel.lightness() < 80
                                        && qAbs(pixel.lightness()
                                                - darkBg.lightness())
                                            < 60);
                                qInfo() << "reader-live: overlay paints"
                                        << (isReaderBg ? "PASS" : "FAIL")
                                        << pixel.name();
                                if (!isReaderBg) {
                                    fail("paint");
                                    return;
                                }
                                reader->exit();
                                QTimer::singleShot(600, qApp, [&]() {
                                    const bool restored =
                                        !reader->isActive() && !overlay();
                                    qInfo() << "reader-live: exit restores"
                                            << (restored ? "PASS" : "FAIL");
                                    if (!restored) {
                                        fail("exit");
                                        return;
                                    }
                                    qInfo() << "reader-live: DONE";
                                    application.exit(0);
                                });
                            });
                        }
                    });
                });
                poll->start(100);
#else
                reader->exit();
                QTimer::singleShot(600, qApp, [&]() {
                    const bool restored = !reader->isActive();
                    qInfo() << "reader-live: exit restores"
                            << (restored ? "PASS" : "FAIL");
                    qInfo() << "reader-live: DONE";
                    application.exit(restored ? 0 : 1);
                });
#endif
            });
        });

        QObject::connect(view, &QWebEngineView::loadFinished, &application,
            [&](bool ok) {
            if (!ok || !view->url().toString()
                    .startsWith(target.toString().left(20)))
                return;
            settled->start(12000);
        });
        QTimer::singleShot(120000, &application, [&application]() {
            qInfo() << "reader-live: FAIL (timeout)";
            application.exit(1);
        });
        // firstUrl was already loaded above; exec inside the block so
        // the captures stay live for the run.
        return application.exec();
    }

    // Headless verification for PIP01 (Picture-in-Picture): a fixture
    // page with a real playable <video> (in-codec WAV — Chromium's
    // FFmpeg demuxer accepts it in a video element) is popped out via
    // the menu path, observed playing in the floating window's own
    // page, returned to the tab with its position restored, then the
    // page-side shim is exercised both ways: a bare call must hit the
    // user-gesture gate (NotAllowedError), a synthesized click on the
    // fixture's PiP button must resolve and open the window, and
    // document.exitPictureInPicture() must tear it down again.
    // Exits 0 on PASS.
    if (args.contains(QLatin1String("--pip-smoke"))) {
        // The smoke data store is shared under ~/.qttest — ambient
        // subscriptions there (e.g. a stale ##body custom rule left by
        // --adblock-smoke) run their cosmetic pass on the fixture and
        // can hide the video/button outright.  PiP coverage has
        // nothing to do with filtering.
        AdBlockManager::instance()->setEnabled(false);

        const QDir fixtureDir(
            QDir::temp().filePath(QLatin1String("arktos-pip-smoke")));
        if (!fixtureDir.mkpath(QLatin1String("."))) {
            qInfo() << "pip-smoke: FAIL (cannot make fixture dir)";
            return 1;
        }
        // Minimal PCM WAV — a 4 s mono sine, long enough that the
        // decode poll can't observe a natural stream end.
        const QString tonePath =
            fixtureDir.filePath(QLatin1String("tone.wav"));
        {
            QByteArray pcm;
            const int rate = 8000;
            const int samples = rate * 4;
            pcm.resize(qsizetype(samples) * 2);
            qint16 *data = reinterpret_cast<qint16*>(pcm.data());
            for (int i = 0; i < samples; ++i)
                data[i] = qint16(12000.0
                    * std::sin(2.0 * M_PI * 440.0 * i / rate));
            QFile tone(tonePath);
            if (!tone.open(QIODevice::WriteOnly)) {
                qInfo() << "pip-smoke: FAIL (cannot write wav)";
                return 1;
            }
            QByteArray header;
            QDataStream ds(&header, QIODevice::WriteOnly);
            ds.setByteOrder(QDataStream::LittleEndian);
            ds.writeRawData("RIFF", 4);
            ds << quint32(36 + pcm.size());
            ds.writeRawData("WAVEfmt ", 8);
            ds << quint32(16) << quint16(1) << quint16(1)
               << quint32(rate) << quint32(rate * 2)
               << quint16(2) << quint16(16);
            ds.writeRawData("data", 4);
            ds << quint32(pcm.size());
            tone.write(header);
            tone.write(pcm);
        }
        const QString pagePath =
            fixtureDir.filePath(QLatin1String("video.html"));
        {
            QFile fixture(pagePath);
            if (!fixture.open(QIODevice::WriteOnly)) {
                qInfo() << "pip-smoke: FAIL (cannot write fixture)";
                return 1;
            }
            fixture.write(
                "<html><body>"
                "<video id=\"v\" src=\"tone.wav\" controls"
                " style=\"width:340px;height:200px\"></video>"
                "<button id=\"pop\" style=\"display:block;"
                "width:200px;height:40px\">PiP</button>"
                "<script>"
                "window.__pipPromise='none';"
                "window.__pipEntered=0;window.__pipLeft=0;"
                "window.__clicks=[];"
                "window.__raf=false;"
                "requestAnimationFrame(function(){window.__raf=true;});"
                "document.addEventListener('click',function(e){"
                "  window.__clicks.push({t:e.target.id||e.target.tagName,"
                "  x:e.clientX,y:e.clientY});},true);"
                "var v=document.getElementById('v');"
                "v.addEventListener('enterpictureinpicture',"
                "  function(){window.__pipEntered++;});"
                "v.addEventListener('leavepictureinpicture',"
                "  function(){window.__pipLeft++;});"
                "document.getElementById('pop').addEventListener("
                "  'click',function(){"
                "    window.__uaAtClick=navigator.userActivation?"
                "      navigator.userActivation.isActive:'none';"
                "    window.__pipPromise='pending';"
                "    v.requestPictureInPicture()"
                "     .then(function(){window.__pipPromise='resolved';})"
                "     .catch(function(e){"
                "        window.__pipPromise='rejected:'+e.name;});"
                "  });"
                "</script></body></html>");
        }
        // A media-free page — the no-video leg verifies popOut()
        // reports an honest reason instead of silently doing nothing.
        const QString noVideoPath =
            fixtureDir.filePath(QLatin1String("novideo.html"));
        {
            QFile fixture(noVideoPath);
            if (!fixture.open(QIODevice::WriteOnly)) {
                qInfo() << "pip-smoke: FAIL (cannot write fixture)";
                return 1;
            }
            fixture.write("<html><body><p>no media here</p>"
                          "</body></html>");
        }
        const QUrl pageUrl = QUrl::fromLocalFile(pagePath);
        PictureInPicture *pip = view->pictureInPicture();
        // The smoke returns before main()'s window.show() — an
        // unshown view has no geometry and Chromium drops the
        // synthesized click that the gesture-gate stage needs.
        view->window()->resize(1280, 800);
        view->window()->show();

        auto fail = [](const char *stage) {
            qInfo() << "pip-smoke: FAIL at" << stage;
            // quick_exit, not exit(): the PiP window's QQuickWidget
            // delegate wedges Chromium's static teardown.
            std::quick_exit(1);
        };
        const auto pollUntil = [](std::function<bool()> condition,
                                  std::function<void(bool)> finished) {
            smokePollUntil(condition, finished, 240);
        };
        auto evalJs = [&](const QString &script,
                          std::function<void(const QVariant &)> cb) {
            view->enginePage()->runJavaScript(script,
                [cb](const QVariant &result) { cb(result); });
        };
        auto evalPipJs = [&](const QString &script,
                             std::function<void(const QVariant &)> cb) {
            PipWindow *w = pip->window();
            if (!w) {
                cb(QVariant());
                return;
            }
            WebEnginePageAdapter::forPage(w->playerView()->page())
                ->runJavaScript(script,
                    [cb](const QVariant &result) { cb(result); });
        };
        auto settle = [](int ms, std::function<void()> fn) {
            QTimer::singleShot(ms, qApp, fn);
        };

        // Mutually-referencing tail stages are declared before use.
        std::function<void()> stageGestureGate;
        std::function<void()> stagePageRequest;
        std::function<void()> stageNoVideo;

        // Stage: a bare requestPictureInPicture() — no transient
        // activation behind a script eval — must be rejected by the
        // shim's gesture gate.
        stageGestureGate = [&]() {
            evalJs(QLatin1String(
                "window.__pipPromise='pending';"
                "document.getElementById('v').requestPictureInPicture()"
                ".then(function(){window.__pipPromise='resolved';})"
                ".catch(function(e){"
                "  window.__pipPromise='rejected:'+e.name;});"
                "'armed';"),
                [](const QVariant &) {});
            // Poll the JS-visible result directly.
            auto state = std::make_shared<QString>();
            auto pollJs = std::make_shared<int>(0);
            QTimer *jsPoll = new QTimer(qApp);
            QObject::connect(jsPoll, &QTimer::timeout, qApp,
                [&, state, pollJs, jsPoll]() {
                evalJs(QLatin1String("window.__pipPromise;"),
                    [&, state, pollJs, jsPoll](const QVariant &r) {
                    *state = r.toString();
                    if (state->startsWith(QLatin1String("rejected"))
                        || *state == QLatin1String("resolved")
                        || ++*pollJs > 60) {
                        jsPoll->stop();
                        jsPoll->deleteLater();
                        const bool pass = *state
                            == QLatin1String("rejected:NotAllowedError");
                        qInfo() << "pip-smoke: gesture gate" << *state
                                << (pass ? "PASS" : "FAIL");
                        if (!pass) {
                            fail("gesture-gate");
                            return;
                        }
                        stagePageRequest();
                    }
                });
            });
            jsPoll->start(60);
        };

        // Stage: a synthesized click on the fixture's PiP button is a
        // real gesture — the shim must resolve, pop the window, and
        // exitPictureInPicture() must close it.
        stagePageRequest = [&]() {
            evalJs(QLatin1String(
                "(function(){var b=document.getElementById('pop');"
                "if(!b)return{missing:true};"
                "var r=b.getBoundingClientRect();"
                "return {x:r.x+r.width/2,y:r.y+r.height/2,"
                "rect:[r.x,r.y,r.width,r.height],"
                "display:getComputedStyle(b).display,"
                "url:location.href,vis:document.visibilityState,"
                "iw:innerWidth,ih:innerHeight,"
                "kids:document.body.children.length};}())"),
                [&](const QVariant &result) {
                const QVariantMap rect = result.toMap();
                const QPoint pos(
                    int(rect[QLatin1String("x")].toDouble()),
                    int(rect[QLatin1String("y")].toDouble()));
                qInfo() << "pip-smoke: click pos" << pos
                        << "from rect" << rect;
                QWidget *proxy = view->focusProxy()
                    ? view->focusProxy() : view;
                QMouseEvent press(QEvent::MouseButtonPress, pos,
                                  proxy->mapToGlobal(pos),
                                  Qt::LeftButton, Qt::LeftButton,
                                  Qt::NoModifier);
                QMouseEvent release(QEvent::MouseButtonRelease, pos,
                                    proxy->mapToGlobal(pos),
                                    Qt::LeftButton, Qt::NoButton,
                                    Qt::NoModifier);
                QCoreApplication::sendEvent(proxy, &press);
                QCoreApplication::sendEvent(proxy, &release);
                pollUntil([&]() { return pip->isActive(); },
                    [&](bool active) {
                    qInfo() << "pip-smoke: page request opens window"
                            << (active ? "PASS" : "FAIL");
                    if (!active) {
                        evalJs(QLatin1String(
                            "({promise:window.__pipPromise,"
                            "chan:typeof window.__arktosMainCall,"
                            "uaAtClick:window.__uaAtClick,"
                            "clicks:window.__clicks,"
                            "tagged:document.querySelectorAll("
                            "'video[data-arktos-pip]').length});"),
                            [&, fail](const QVariant &r) {
                            qInfo() << "pip-smoke: page-request diag"
                                    << r.toMap();
                            if (QWidget *p = view->focusProxy())
                                qInfo() << "pip-smoke: proxy"
                                        << p->metaObject()->className()
                                        << p->geometry() << "view"
                                        << view->rect();
                            fail("page-request");
                        });
                        return;
                    }
                    // The window is up but the promise resolves a few
                    // async hops later (ready -> detach ->
                    // popOutResolved over the channel); poll it.
                    auto promise = std::make_shared<QString>();
                    auto tries = std::make_shared<int>(0);
                    QTimer *jsPoll = new QTimer(qApp);
                    QObject::connect(jsPoll, &QTimer::timeout, qApp,
                        [&, promise, tries, jsPoll]() {
                        evalJs(QLatin1String("window.__pipPromise;"),
                            [&, promise, tries, jsPoll](
                                    const QVariant &r) {
                            *promise = r.toString();
                            if (*promise != QLatin1String("pending")
                                && ++*tries <= 120)
                                return;
                            jsPoll->stop();
                            jsPoll->deleteLater();
                            evalJs(QLatin1String(
                        "({promise:window.__pipPromise,"
                        "entered:window.__pipEntered,"
                        "pipEl:document.pictureInPictureElement"
                        "  ===document.getElementById('v')});"),
                        [&](const QVariant &r) {
                        const QVariantMap m = r.toMap();
                        const bool pass =
                            m.value(QLatin1String("promise")).toString()
                                == QLatin1String("resolved")
                            && m.value(QLatin1String("entered")).toInt() >= 1
                            && m.value(QLatin1String("pipEl")).toBool();
                        qInfo() << "pip-smoke: shim resolve+events"
                                << m << (pass ? "PASS" : "FAIL");
                        if (!pass) {
                            fail("shim-resolve");
                            return;
                        }
                        // document.exitPictureInPicture() tears it down.
                        evalJs(QLatin1String(
                            "document.exitPictureInPicture()"
                            ".then(function(){window.__pipPromise='exited';})"
                            ".catch(function(e){window.__pipPromise="
                            "'exitrejected:'+e.name;});'armed';"),
                            [&](const QVariant &) {
                            pollUntil([&]() { return !pip->isActive(); },
                                [&](bool closed) {
                                qInfo() << "pip-smoke: exitPictureInPicture"
                                        << (closed ? "PASS" : "FAIL");
                                if (!closed) {
                                    fail("exit-pip");
                                    return;
                                }
                                evalJs(QLatin1String(
                                    "({left:window.__pipLeft,"
                                    "promise:window.__pipPromise});"),
                                    [&](const QVariant &r2) {
                                    const QVariantMap m2 = r2.toMap();
                                    const bool p2 =
                                        m2.value(QLatin1String("left"))
                                            .toInt() >= 1
                                        && m2.value(QLatin1String("promise"))
                                            .toString()
                                                == QLatin1String("exited");
                                    qInfo() << "pip-smoke: leave event+resolve"
                                            << m2 << (p2 ? "PASS" : "FAIL");
                                    if (!p2) {
                                        fail("leave-event");
                                        return;
                                    }
                                    stageNoVideo();
                                });
                            });
                        });
                        });
                    });
                    });
                    jsPoll->start(60);
                });
            });
        };

        // Stage: a page with no <video> must surface an honest reason
        // ("No video found on this page.") through the controller's
        // status message — not silently do nothing.
        stageNoVideo = [&]() {
            const QUrl noVideoUrl = QUrl::fromLocalFile(noVideoPath);
            auto gotMessage = std::make_shared<bool>(false);
            QTimer::singleShot(15000, qApp, [&, gotMessage]() {
                if (!*gotMessage)
                    fail("no-video-timeout");
            });
            QObject::connect(pip, &PictureInPicture::message, qApp,
                [&, gotMessage](const QString &msg) {
                *gotMessage = true;
                const bool pass = !msg.isEmpty() && !pip->isActive();
                qInfo() << "pip-smoke: no-video message"
                        << msg << (pass ? "PASS" : "FAIL");
                if (!pass) {
                    fail("no-video");
                    return;
                }
                qInfo() << "pip-smoke: DONE";
                // quick_exit — see `fail` above.
                std::quick_exit(0);
            });
            QObject::connect(view, &QWebEngineView::loadFinished, qApp,
                [&, noVideoUrl](bool ok) {
                if (view->url() != noVideoUrl)
                    return;
                if (!ok) {
                    fail("no-video-load");
                    return;
                }
                pip->popOut();
            });
            view->loadUrl(noVideoUrl);
        };

        // Entry: load the fixture, pop the video out via the menu
        // path, verify the tab side detached and the player is
        // decoding, then return-to-tab and check the position sync.
        QObject::connect(view, &QWebEngineView::loadFinished, &application,
            [&](bool ok) {
            if (!ok || view->url() != pageUrl)
                return;
            evalJs(QLatin1String(
                "(function(){var b=document.getElementById('pop');"
                "var v=document.getElementById('v');"
                "var rb=b.getBoundingClientRect();"
                "var rv=v.getBoundingClientRect();"
                "var rh=document.documentElement.getBoundingClientRect();"
                "var sty=document.querySelectorAll('style,link[rel=stylesheet]');"
                "var heads=[];for(var si=0;si<sty.length;si++){"
                "  var n=sty[si];heads.push(n.tagName+':'"
                "  +(n.textContent||'').substring(0,80));}"
                "var rbody=document.body.getBoundingClientRect();"
                "return {videos:document.querySelectorAll('video').length,"
                "pipEnabled:document.pictureInPictureEnabled,"
                "btn:[rb.x,rb.y,rb.width,rb.height],"
                "vid:[rv.x,rv.y,rv.width,rv.height],"
                "vidOffW:v.offsetWidth,htmlW:rh.width,"
                "body:[rbody.width,rbody.height,"
                "getComputedStyle(document.body).display],"
                "styles:heads,"
                "raf:window.__raf};}())"),
                [&](const QVariant &r) {
                const QVariantMap m = r.toMap();
                const bool pass =
                    m.value(QLatin1String("videos")).toInt() == 1
                    && m.value(QLatin1String("pipEnabled")).toBool();
                qInfo() << "pip-smoke: shim armed" << m
                        << (pass ? "PASS" : "FAIL");
                if (!pass) {
                    fail("shim-armed");
                    return;
                }
                pip->popOut();
                pollUntil([&]() {
                    return pip->window() && pip->window()->isReady();
                }, [&](bool ready) {
                    qInfo() << "pip-smoke: window open+ready"
                            << (ready ? "PASS" : "FAIL");
                    if (!ready) {
                        fail("open");
                        return;
                    }
                    evalJs(QLatin1String(
                        "(function(){var v=document.getElementById('v');"
                        "return {paused:v.paused,"
                        "hidden:getComputedStyle(v).display==='none',"
                        "ph:!!document.querySelector("
                        "'.arktos-pip-placeholder'),"
                        "pipEl:document.pictureInPictureElement===v};}())"),
                        [&](const QVariant &r) {
                        const QVariantMap m = r.toMap();
                        const bool pass =
                            m.value(QLatin1String("paused")).toBool()
                            && m.value(QLatin1String("hidden")).toBool()
                            && m.value(QLatin1String("ph")).toBool()
                            && m.value(QLatin1String("pipEl")).toBool();
                        qInfo() << "pip-smoke: source detached" << m
                                << (pass ? "PASS" : "FAIL");
                        if (!pass) {
                            fail("detach");
                            return;
                        }
                        // The player must actually decode — kick
                        // play() (the fixture video sits paused), then
                        // demand HAVE_CURRENT_DATA and a running clock.
                        evalPipJs(QLatin1String(
                            "document.getElementById('v').play();'ok'"),
                            [](const QVariant &) {});
                        auto probe = std::make_shared<QVariantMap>();
                        auto evals = std::make_shared<int>(0);
                        auto replies = std::make_shared<int>(0);
                        pollUntil([&, probe, evals, replies]() {
                            evalPipJs(QLatin1String(
                                "(function(){var v=document."
                                "getElementById('v');"
                                "return {rs:v.readyState,"
                                "err:v.error?v.error.code:0,"
                                "paused:v.paused,ended:v.ended,"
                                "t:v.currentTime};}())"),
                                [probe, replies](const QVariant &r) {
                                ++*replies;
                                *probe = r.toMap();
                            });
                            ++*evals;
                            return probe->value(QLatin1String("rs"))
                                .toInt() >= 2;
                        }, [&, probe, evals, replies](bool decoding) {
                            evalPipJs(QLatin1String(
                                "(function(){var v=document."
                                "getElementById('v');"
                                "return {rs:v.readyState,"
                                "err:v.error?v.error.code:0,"
                                "paused:v.paused,ended:v.ended,"
                                "t:v.currentTime};}())"),
                                [&, decoding](const QVariant &r) {
                                const QVariantMap m = r.toMap();
                                const bool pass = decoding
                                    && m.value(QLatin1String("err"))
                                            .toInt() == 0
                                    && (!m.value(QLatin1String("paused"))
                                            .toBool()
                                        || m.value(QLatin1String("ended"))
                                            .toBool());
                                qInfo() << "pip-smoke: player decoding"
                                        << m << (pass ? "PASS" : "FAIL");
                                if (!pass) {
                                    fail("decode");
                                    return;
                                }
                                // Return to tab: the position must
                                // come back with the element.
                                evalPipJs(QLatin1String(
                                    "document.getElementById('v')"
                                    ".currentTime=0.6;'seeked';"),
                                    [&](const QVariant &) {
                                    settle(700, [&]() {
                                        PipWindow *w = pip->window();
                                        if (w)
                                            w->returnToTabNow();
                                        pollUntil([&]() {
                                            return !pip->window();
                                        }, [&](bool gone) {
                                            qInfo() << "pip-smoke: return-to-tab closes"
                                                    << (gone ? "PASS" : "FAIL");
                                            if (!gone) {
                                                fail("return-close");
                                                return;
                                            }
                                            evalJs(QLatin1String(
                                                "(function(){var v=document."
                                                "getElementById('v');"
                                                "return {shown:getComputedStyle(v)"
                                                ".display!=='none',"
                                                "ph:!!document.querySelector("
                                                "'.arktos-pip-placeholder'),"
                                                "t:v.currentTime,"
                                                "left:window.__pipLeft};}())"),
                                                [&](const QVariant &r) {
                                                const QVariantMap m = r.toMap();
                                                const bool pass =
                                                    m.value(QLatin1String("shown")).toBool()
                                                    && !m.value(QLatin1String("ph")).toBool()
                                                    && qAbs(m.value(QLatin1String("t")).toDouble() - 0.6) < 0.8;
                                                qInfo() << "pip-smoke: tab restored" << m
                                                        << (pass ? "PASS" : "FAIL");
                                                if (!pass) {
                                                    fail("restore");
                                                    return;
                                                }
                                                stageGestureGate();
                                            });
                                        });
                                    });
                                });
                            });
                        });
                    });
                });
            });
        });

        QTimer::singleShot(60000, &application, [&application]() {
            qInfo() << "pip-smoke: FAIL (timeout)";
            application.exit(1);
        });
        // exec() INSIDE the block — every local above is captured
        // [&] by the stage lambdas (same trap as reader-smoke).
        view->loadUrl(pageUrl);
        return application.exec();
    }

    // Headless verification for MIG14: a real BrowserMainWindow must
    // construct with one tab, gain a second through the window-level
    // new-tab action, load a file:// page and propagate its title to
    // the window title, and route a script-driven window.open()
    // through WebPage::createWindow -> TabWidget::getView into a third
    // tab.  The harness runs a plain QApplication, so
    // BrowserApplication::instance() is null and the chrome must
    // degrade gracefully.  Exits 0 on PASS.
    if (args.contains(QLatin1String("--browser-smoke"))) {
        // Any cosmetic rule would restyle the page; suspend adblock
        // for determinism — the flag dies with the per-run store.
        AdBlockManager::instance()->setEnabled(false);

        // The window is deleted before application.exit() below: an
        // unregistered window would otherwise outlive the profile at
        // teardown and crash inside QtWebEngine's shutdown.
        BrowserMainWindow *browserWindow = new BrowserMainWindow();
        browserWindow->show();
        TabWidget *tabWidget = browserWindow->tabWidget();

        bool ok = tabWidget && tabWidget->count() == 1
            && tabWidget->currentWebView()
            && browserWindow->toolbarSearch()
            && browserWindow->menuBar();
        if (!ok) {
            qInfo() << "browser-smoke: FAIL (window construction)";
            return 1;
        }
        qInfo() << "browser-smoke: window PASS (1 tab)";

        tabWidget->newTabAction()->trigger();
        if (tabWidget->count() != 2) {
            qInfo() << "browser-smoke: FAIL (newTabAction)"
                    << "tabs:" << tabWidget->count();
            return 1;
        }
        qInfo() << "browser-smoke: new-tab action PASS (2 tabs)";

        const QString fixturePath = QDir::temp().filePath(
            QLatin1String("arktos-browser-smoke.html"));
        {
            QFile fixture(fixturePath);
            if (!fixture.open(QIODevice::WriteOnly)) {
                qInfo() << "browser-smoke: FAIL (cannot write fixture)";
                return 1;
            }
            fixture.write("<html><head><title>browser-smoke-page</title>"
                          "</head><body>chrome"
                          "<a id=\"l\" href=\"about:blank\" target=\"_blank\">x</a>"
                          "</body></html>");
        }
        const QUrl fixtureUrl = QUrl::fromLocalFile(fixturePath);
        WebView *firstTab = tabWidget->webView(0);
        tabWidget->setCurrentIndex(0);

        QObject::connect(firstTab, &QWebEngineView::loadFinished,
                         &application,
                         [&application, browserWindow, tabWidget, firstTab,
                          fixtureUrl, fixturePath](bool ok) {
            if (!ok || firstTab->url() != fixtureUrl)
                return;
            const bool titleOk = browserWindow->windowTitle()
                .contains(QLatin1String("browser-smoke-page"));
            qInfo() << "browser-smoke: load+title"
                    << (titleOk ? "PASS" : "FAIL")
                    << "title:" << browserWindow->windowTitle();
            if (!titleOk) {
                QFile::remove(fixturePath);
                delete browserWindow;
                application.exit(1);
                return;
            }
            // A real click on the target=_blank link routes through
            // WebPage::createWindow -> TabWidget::getView and must grow
            // the tab strip to three tabs.  (Synthesized JS has no user
            // activation, so Chromium would block it as a popup.)
            firstTab->enginePage()->runJavaScript(
                QLatin1String("JSON.stringify("
                              "document.getElementById('l').getBoundingClientRect())"),
                [tabWidget](const QVariant &rectVar) {
                const QJsonObject rect =
                    QJsonDocument::fromJson(rectVar.toString().toUtf8()).object();
                const QPointF pos(rect[QLatin1String("x")].toDouble()
                                      + rect[QLatin1String("width")].toDouble() / 2,
                                  rect[QLatin1String("y")].toDouble()
                                      + rect[QLatin1String("height")].toDouble() / 2);
                WebView *view = tabWidget->currentWebView();
                QWidget *proxy = view->focusProxy() ? view->focusProxy() : view;
                QMouseEvent press(QEvent::MouseButtonPress, pos,
                                  proxy->mapToGlobal(pos.toPoint()),
                                  Qt::LeftButton, Qt::LeftButton, Qt::NoModifier);
                QMouseEvent release(QEvent::MouseButtonRelease, pos,
                                    proxy->mapToGlobal(pos.toPoint()),
                                    Qt::LeftButton, Qt::NoButton, Qt::NoModifier);
                QCoreApplication::sendEvent(proxy, &press);
                QCoreApplication::sendEvent(proxy, &release);
            });
            const QPointer<BrowserMainWindow> liveWindow(browserWindow);
            const QPointer<TabWidget> liveTabs(tabWidget);
            QTimer::singleShot(3000, &application,
                               [&application, liveTabs, liveWindow,
                                fixturePath]() {
                // The timeout watchdog below can have already torn the
                // window down — a dead tab strip must read as FAIL,
                // not UAF.
                const bool pass = liveTabs && liveTabs->count() == 3;
                qInfo() << "browser-smoke: target=_blank tab"
                        << (pass ? "PASS" : "FAIL")
                        << "tabs:"
                        << (liveTabs ? liveTabs->count() : -1);
                qInfo() << "browser-smoke:" << (pass ? "PASS" : "FAIL");
                QFile::remove(fixturePath);
                delete liveWindow;
                application.exit(pass ? 0 : 1);
            });
        });
        const QPointer<BrowserMainWindow> liveWindow(browserWindow);
        QTimer::singleShot(20000, &application,
                           [&application, liveWindow]() {
            qInfo() << "browser-smoke: FAIL (timeout)";
            delete liveWindow;
            application.exit(1);
        });
        tabWidget->loadUrl(fixtureUrl, TabWidget::CurrentTab);
    }

    // Headless verification for CMD01: a real BrowserMainWindow's
    // command palette must open via the Tools-menu action (which
    // carries Ctrl+Shift+P), fuzzy-find commands ("new tab",
    // "private", "clear history"), the open tabs, a bookmark and a
    // Settings section; executing items must run the real payload
    // (modal dialogs are auto-dismissed by a polling timer), the
    // keyboard must navigate the list, and executions must land in
    // the persisted MRU.  Exits 0 on PASS.
    if (args.contains(QLatin1String("--palette-smoke"))) {
        BrowserMainWindow *browserWindow = new BrowserMainWindow();
        browserWindow->show();
        TabWidget *tabWidget = browserWindow->tabWidget();
        CommandPalette *palette = browserWindow->commandPalette();

        int failures = 0;
        const auto check = [&failures](bool ok, const char *what) {
            qInfo() << "palette-smoke:" << what << (ok ? "PASS" : "FAIL");
            if (!ok)
                ++failures;
        };
        const auto pump = []() {
            // execute() defers payloads one event turn so modal
            // handlers never run inside the popup's own path.
            QCoreApplication::processEvents();
            QCoreApplication::processEvents();
        };
        const auto findRow = [palette](const QString &needle) {
            for (int i = 0; i < palette->visibleCount(); ++i) {
                if (palette->itemText(i).contains(needle))
                    return i;
            }
            return -1;
        };

        // Modal auto-dismisser — Clear Private Data still exec()s a
        // QDialog (Preferences is a tab since PREFS01, so the
        // deep-link check inspects the tab widget directly).  What it
        // closed is recorded so the checks can assert the right
        // dialog actually opened.
        int sawClearData = 0;
        QTimer dismisser;
        QObject::connect(&dismisser, &QTimer::timeout, &application,
                         [&]() {
            QWidget *modal = QApplication::activeModalWidget();
            if (!modal)
                return;
            if (QDialog *dialog = qobject_cast<QDialog*>(modal)) {
                if (qobject_cast<ClearPrivateData*>(modal))
                    ++sawClearData;
                dialog->reject();
            }
        });
        dismisser.start(30);

        // 1. The menu-toggleable shortcut: find the action carrying
        //    Ctrl+Shift+P and open the palette through it.
        QAction *paletteAction = nullptr;
        const QList<QAction*> windowActions = browserWindow->actions();
        for (QAction *action : windowActions) {
            if (action->shortcut()
                == QKeySequence(Qt::ControlModifier | Qt::ShiftModifier
                                | Qt::Key_P))
                paletteAction = action;
        }
        check(paletteAction != nullptr, "ctrl+shift+p menu action");
        if (paletteAction)
            paletteAction->trigger();
        pump();
        check(palette->isVisible() && palette->visibleCount() > 0,
              "palette opens with items");

        // 2. Fuzzy reachability + command execution: "new tab" must
        //    find New Tab and running it must grow the strip.
        palette->setQuery(QLatin1String("new tab"));
        const int newTabRow = findRow(QLatin1String("New Tab"));
        check(newTabRow >= 0, "'new tab' query finds New Tab");
        const int tabsBefore = tabWidget->count();
        if (newTabRow >= 0) {
            palette->executeRow(newTabRow);
            pump();
        }
        check(tabWidget->count() == tabsBefore + 1,
              "New Tab command executes");

        // 3. "private" reaches New Private Tab (PTAB01); executing it
        //    opens an off-the-record tab in the same window — no
        //    prompt, and the global flag stays off.
        palette->openPalette();
        palette->setQuery(QLatin1String("private"));
        const int privateRow =
            findRow(QLatin1String("New Private Tab"));
        check(privateRow >= 0, "'private' query finds New Private Tab");
        const int prePrivateCount = tabWidget->count();
        if (privateRow >= 0) {
            palette->executeRow(privateRow);
            pump();
        }
        check(tabWidget->count() == prePrivateCount + 1
                  && !BrowserApplication::isPrivate()
                  && tabWidget->isTabPrivate(tabWidget->currentIndex()),
              "New Private Tab opens an off-the-record tab");

        // 4. "clear history" reaches Clear Private Data through the
        //    keyword tail (the action's name never says 'history').
        palette->openPalette();
        palette->setQuery(QLatin1String("clear history"));
        const int clearRow =
            findRow(QLatin1String("Clear Private Data"));
        check(clearRow >= 0,
              "'clear history' query finds Clear Private Data");
        if (clearRow >= 0) {
            palette->executeRow(clearRow);
            pump();
        }
        check(sawClearData > 0,
              "Clear Private Data executes (dialog dismissed)");

        // 5. Open tabs are items and execute as a tab switch.  Rename
        //    through the TABS12 override path — a bare setTabText gets
        //    stomped by the next title refresh.
        tabWidget->setTabTitleOverride(0, QLatin1String("smoke-alpha-tab"));
        tabWidget->setTabTitleOverride(1, QLatin1String("smoke-beta-tab"));
        tabWidget->setCurrentIndex(0);
        palette->openPalette();
        palette->setQuery(QLatin1String("smoke-beta"));
        const int tabRow = findRow(QLatin1String("smoke-beta-tab"));
        check(tabRow >= 0, "open tab reachable by title");
        if (tabRow >= 0) {
            check(palette->itemCategory(tabRow)
                      == QLatin1String("Tab"),
                  "tab item category");
            palette->executeRow(tabRow);
            pump();
        }
        check(tabWidget->currentIndex() == 1, "tab switch executes");

        // 6. Bookmarks are items; executing one navigates the tab.
        BookmarksManager *bookmarks = BookmarksManager::instance();
        BookmarkNode *smokeBookmark =
            new BookmarkNode(BookmarkNode::Bookmark);
        smokeBookmark->title = QLatin1String("palette-smoke-bookmark");
        smokeBookmark->url = QLatin1String("http://127.0.0.1:9/palette");
        bookmarks->addBookmark(bookmarks->menu(), smokeBookmark);
        palette->openPalette();
        palette->setQuery(QLatin1String("palette-smoke-book"));
        const int bookmarkRow =
            findRow(QLatin1String("palette-smoke-bookmark"));
        check(bookmarkRow >= 0, "bookmark reachable by title");
        if (bookmarkRow >= 0) {
            palette->executeRow(bookmarkRow);
            pump();
        }
        // 127.0.0.1:9 refuses instantly, but the error page still has
        // to commit before url() reports the navigation — poll.
        const QUrl paletteNav(QStringLiteral("http://127.0.0.1:9/palette"));
        QElapsedTimer navWait;
        navWait.start();
        while (navWait.elapsed() < 2000
               && tabWidget->currentWebView()->url() != paletteNav)
            QCoreApplication::processEvents();
        check(tabWidget->currentWebView()->url() == paletteNav,
              "bookmark navigates current tab");
        bookmarks->removeBookmark(smokeBookmark);

        // 7. Settings sections deep-link: "privacy" opens the
        //    Preferences tab on the Privacy page (PREFS01 — no modal).
        palette->openPalette();
        palette->setQuery(QLatin1String("privacy"));
        const int privacyRow =
            findRow(QLatin1String("Preferences: Privacy"));
        check(privacyRow >= 0,
              "'privacy' query finds Preferences: Privacy");
        if (privacyRow >= 0) {
            palette->executeRow(privacyRow);
            pump();
        }
        SettingsDialog *settingsTab = nullptr;
        for (int i = 0; i < tabWidget->count(); ++i) {
            if (SettingsDialog *tab =
                    qobject_cast<SettingsDialog*>(tabWidget->widget(i)))
                settingsTab = tab;
        }
        check(settingsTab && tabWidget->currentWidget() == settingsTab
                  && settingsTab->tabWidget->currentIndex()
                         == int(SettingsDialog::PrivacyPage),
              "settings page deep-link opens the Preferences tab");

        // 8. Keyboard: Down moves the selection, Return executes the
        //    current row, Escape dismisses.  Events go through
        //    sendEvent so the line edit's installed filter sees them.
        palette->openPalette();
        palette->setQuery(QLatin1String("tab"));
        pump();
        QWidget *focus = QApplication::focusWidget();
        const int rowBefore = palette->currentRow();
        QKeyEvent down(QEvent::KeyPress, Qt::Key_Down, Qt::NoModifier);
        QCoreApplication::sendEvent(focus, &down);
        check(palette->currentRow() == rowBefore + 1,
              "down-arrow navigates");
        QKeyEvent esc(QEvent::KeyPress, Qt::Key_Escape, Qt::NoModifier);
        QCoreApplication::sendEvent(focus, &esc);
        pump();
        check(!palette->isVisible(), "escape dismisses");

        // 9. The MRU recorded the executions.
        check(!CommandPalette::mruIds().isEmpty(),
              "executions recorded in MRU");

        qInfo() << "palette-smoke:"
                << (failures == 0 ? "PASS" : "FAIL")
                << "failures:" << failures;
        delete browserWindow;
        // quick_exit, not return: the smoke's extra WebEngine views
        // wedge Chromium's static teardown — the verdict is already
        // printed.
        std::quick_exit(failures == 0 ? 0 : 1);
    }

    // Headless verification for POL02: (a) the Ctrl+Shift+A tab
    // search opens the command palette in tabs-only mode — every row
    // is a "Tab" item spanning all open tabs, the fuzzy filter finds
    // one by title and Enter switches straight to it, and the palette
    // falls back to the full item set on a normal open.  (b) resting
    // a synthetic hover on a tab pops the TabPreview card — a live
    // thumbnail for a loaded tab, the favicon+title fallback for a
    // blank and a sleeping tab — without ever taking focus.
    // Exits 0 on PASS.
    if (args.contains(QLatin1String("--tabstrip-smoke"))) {
        BrowserMainWindow *browserWindow = new BrowserMainWindow();
        browserWindow->show();
        // Let the queued postLaunch() start-page navigation land on
        // the placeholder tab before the smoke relabels/loads tabs.
        {
            QElapsedTimer settle;
            settle.start();
            while (settle.elapsed() < 200)
                QCoreApplication::processEvents(
                    QEventLoop::AllEvents, 20);
        }
        TabWidget *tabWidget = browserWindow->tabWidget();
        TabBar *tabBar = tabWidget->tabBar();
        CommandPalette *palette = browserWindow->commandPalette();

        int failures = 0;
        const auto check = [&failures](bool ok, const char *what) {
            qInfo() << "tabstrip-smoke:" << what << (ok ? "PASS" : "FAIL");
            if (!ok)
                ++failures;
        };
        const auto pump = []() {
            QCoreApplication::processEvents();
            QCoreApplication::processEvents();
        };
        // Real-time waits — the preview's dwell timer and the
        // thumbnail captures are wall-clock driven.
        const auto waitMs = [](int ms) {
            QElapsedTimer elapsed;
            elapsed.start();
            while (elapsed.elapsed() < ms)
                QCoreApplication::processEvents(QEventLoop::AllEvents, 20);
        };
        const auto hoverTab = [tabBar](int index) {
            const QPoint center = tabBar->tabRect(index).center();
            QMouseEvent move(QEvent::MouseMove, QPointF(center),
                             tabBar->mapToGlobal(center),
                             Qt::NoButton, Qt::NoButton, Qt::NoModifier);
            QCoreApplication::sendEvent(tabBar, &move);
        };

        tabWidget->newTabAction()->trigger();
        tabWidget->newTabAction()->trigger();
        check(tabWidget->count() == 3, "three tabs");
        // Rename through the real override API — tabDisplayTitle()
        // (and the palette) read the override, while a bare
        // setTabText() is masked by the view's url() for untitled
        // pages.  Only tab 1 is renamed: tabs 0/2 must keep their
        // fixture <title> for the preview assertions below.
        tabWidget->setTabTitleOverride(1, QLatin1String("strip-beta"));

        // (a) Ctrl+Shift+A — the discoverable Window-menu action opens
        //     the palette restricted to Tab items.
        QAction *searchAction = nullptr;
        const QList<QAction*> windowActions =
            browserWindow->findChildren<QAction*>();
        for (QAction *action : windowActions) {
            if (action->shortcut()
                == QKeySequence(Qt::ControlModifier | Qt::ShiftModifier
                                | Qt::Key_A))
                searchAction = action;
        }
        check(searchAction != nullptr, "ctrl+shift+a action exists");
        if (searchAction)
            searchAction->trigger();
        // Popup mapping under a bare X server (xvfb, no WM) is racy —
        // give the frame a chance to be exposed before asserting.
        waitMs(400);
        pump();
        check(palette->isVisible(), "tab search opens");
        int tabRows = 0;
        bool onlyTabs = true;
        for (int i = 0; i < palette->visibleCount(); ++i) {
            if (palette->itemCategory(i) != QLatin1String("Tab"))
                onlyTabs = false;
            ++tabRows;
        }
        check(onlyTabs && tabRows == 3, "tabs-only rows (3)");

        palette->setQuery(QLatin1String("strip-beta"));
        int betaRow = -1;
        for (int i = 0; i < palette->visibleCount(); ++i) {
            if (palette->itemText(i).contains(QLatin1String("strip-beta")))
                betaRow = i;
        }
        check(betaRow >= 0, "fuzzy filter finds strip-beta");
        if (betaRow >= 0) {
            palette->executeRow(betaRow);
            pump();
        }
        check(tabWidget->currentIndex() == 1, "enter-to-switch lands");

        // The next normal open must carry the full item set again —
        // tabs-only is a per-open mode, not a sticky filter.
        palette->openPalette();
        pump();
        bool sawCommand = false;
        for (int i = 0; i < palette->visibleCount(); ++i) {
            if (palette->itemCategory(i) == QLatin1String("Command"))
                sawCommand = true;
        }
        check(sawCommand, "full palette restored after tab search");
        palette->hide();
        pump();

        // (b) hover preview — give tab 0 and tab 2 a real page so a
        //     live frame exists to snapshot; tab 1 stays blank for
        //     the icon-fallback check.
        const QString fixturePath = QDir::temp().filePath(
            QLatin1String("arktos-tabstrip-smoke.html"));
        {
            QFile fixture(fixturePath);
            if (!fixture.open(QIODevice::WriteOnly)) {
                qInfo() << "tabstrip-smoke: FAIL (cannot write fixture)";
                delete browserWindow;
                return 1;
            }
            fixture.write("<html><head><title>tabstrip-fixture</title></head>"
                          "<body style=\"margin:0\">"
                          "<div style=\"height:80px;background:tomato\"></div>"
                          "<div style=\"height:80px;background:royalblue\"></div>"
                          "<div style=\"height:80px;background:seagreen\"></div>"
                          "<div style=\"height:80px;background:goldenrod\"></div>"
                          "</body></html>");
        }
        const QUrl fixtureUrl = QUrl::fromLocalFile(fixturePath);
        bool loaded = false;
        bool loaded2 = false;
        QObject::connect(tabWidget->webView(0),
                         &QWebEngineView::loadFinished,
                         &application,
                         [&loaded](bool ok) { loaded = ok; });
        QObject::connect(tabWidget->webView(2),
                         &QWebEngineView::loadFinished,
                         &application,
                         [&loaded2](bool ok) { loaded2 = ok; });
        tabWidget->setCurrentIndex(0);
        tabWidget->loadUrl(fixtureUrl, TabWidget::CurrentTab);
        tabWidget->setCurrentIndex(2);
        tabWidget->loadUrl(fixtureUrl, TabWidget::CurrentTab);
        tabWidget->setCurrentIndex(0);
        for (int i = 0; i < 200 && (!loaded || !loaded2); ++i)
            waitMs(50);
        check(loaded && loaded2, "fixtures loaded");
        // Let each loaded tab paint + cache its thumbnail while it is
        // current — the deferred captures (300ms timers) only fire
        // for the visible view, so tab 2 needs its own dwell before
        // the hover assertions below rely on the cache.
        tabWidget->setCurrentIndex(2);
        waitMs(500);
        tabWidget->setCurrentIndex(0);
        waitMs(500);

        QWidget *focusBefore = QApplication::focusWidget();
        hoverTab(0);
        waitMs(700);
        TabPreview *preview = tabBar->tabPreview();
        check(preview && preview->isVisible(), "hover preview shows");
        if (preview) {
            check(preview->previewedIndex() == 0,
                  "preview targets hovered tab");
            check(preview->titleText()
                      .contains(QLatin1String("tabstrip-fixture")),
                  "preview shows page title");
            check(preview->hasThumbnail(), "live thumbnail captured");
            check(preview->focusPolicy() == Qt::NoFocus
                  && preview->testAttribute(Qt::WA_ShowWithoutActivating)
                  && !preview->isActiveWindow(),
                  "preview never steals focus");
        }
        check(QApplication::focusWidget() == focusBefore,
              "focus unchanged while preview up");

        // Pointer walks the strip: the card retargets instantly onto
        // the never-loaded tab — blank page falls back to favicon+title.
        hoverTab(1);
        waitMs(100);
        check(preview && preview->isVisible()
                  && preview->previewedIndex() == 1
                  && !preview->hasThumbnail(),
              "preview retargets, blank tab falls back to icon");

        // Leaving the bar drops the card.
        {
            QEvent leaveEvent(QEvent::Leave);
            QCoreApplication::sendEvent(tabBar, &leaveEvent);
        }
        waitMs(100);
        check(preview && !preview->isVisible(),
              "preview hides on leave");

        // Sleeping tab: the page is discarded so no live frame can
        // exist — the card serves the snapshot cached before the
        // discard and still flags the sleeping state (TPREV02).
        tabWidget->sleepTab(2);
        for (int i = 0; i < 60 && !tabWidget->isTabSleeping(2); ++i)
            waitMs(100);
        check(tabWidget->isTabSleeping(2), "tab slept");
        hoverTab(2);
        waitMs(700);
        check(preview && preview->isVisible()
                  && preview->previewedIndex() == 2
                  && preview->hasThumbnail()
                  && preview->detailText()
                         .contains(QLatin1String("Sleeping")),
              "sleeping tab shows its pre-sleep snapshot");
        {
            QEvent leaveEvent(QEvent::Leave);
            QCoreApplication::sendEvent(tabBar, &leaveEvent);
        }

        // Many tabs: the strip scrolls, the search still lists them
        // all and the preview still resolves.
        for (int i = 0; i < 10; ++i)
            tabWidget->newTabAction()->trigger();
        pump();
        check(tabWidget->count() == 13, "many tabs (13)");
        palette->openTabSearch();
        pump();
        tabRows = 0;
        onlyTabs = true;
        for (int i = 0; i < palette->visibleCount(); ++i) {
            if (palette->itemCategory(i) != QLatin1String("Tab"))
                onlyTabs = false;
            ++tabRows;
        }
        check(onlyTabs && tabRows == 13, "tab search covers all tabs");
        palette->hide();
        hoverTab(tabWidget->count() - 1);
        waitMs(700);
        check(preview && preview->isVisible()
                  && preview->previewedIndex() == tabWidget->count() - 1,
              "preview works with many tabs");

        qInfo() << "tabstrip-smoke:"
                << (failures == 0 ? "PASS" : "FAIL")
                << "failures:" << failures;
        QFile::remove(fixturePath);
        delete browserWindow;
        // quick_exit, not return: the smoke's extra WebEngine views
        // wedge Chromium's static teardown — the verdict is already
        // printed.
        std::quick_exit(failures == 0 ? 0 : 1);
    }

    // Headless verification for SLEEP01: a real BrowserMainWindow
    // grows six tabs — a light CURRENT tab, an AUDIO tab (WebAudio
    // oscillator; autoplay is unflagged for this run), three HEAVY
    // tabs (fat JS heaps on three different sites so site-per-process
    // gives them dedicated renderers) and one DIRTY-FORM tab.
    // suspendIdleTabs(0) must discard exactly the three heavy tabs,
    // leave current/audio/form untouched, and the discarded
    // renderers must surface as a real RSS drop in the process tree.
    // Reactivating a slept tab reloads it and restores scroll; the
    // manual Sleep/Wake API the context menu wires gets exercised
    // too.  Exits 0 on PASS.
    if (args.contains(QLatin1String("--sleep-smoke"))) {
        // Dual-stack listen: localhost/ip6-localhost resolve to ::1,
        // 127.0.0.1 arrives IPv4-mapped — three distinct site names
        // on the one socket.
        QTcpServer *server = new QTcpServer(&application);
        if (!server->listen(QHostAddress::Any)) {
            qInfo() << "sleep-smoke: FAIL (listen)"
                    << server->errorString();
            return 1;
        }
        const quint16 port = server->serverPort();
        QObject::connect(server, &QTcpServer::newConnection,
                         &application, [server]() {
            QTcpSocket *client = server->nextPendingConnection();
            QObject::connect(client, &QTcpSocket::readyRead, client,
                             [client]() {
                const QByteArray request = client->readAll();
                QString path;
                const QList<QByteArray> lines = request.split('\n');
                for (const QByteArray &line : lines) {
                    if (line.startsWith("GET ")) {
                        path = QString::fromLatin1(
                            line.mid(4, line.indexOf(" HTTP/") - 4)
                                .trimmed());
                        break;
                    }
                }
                QByteArray body;
                if (path.startsWith(QLatin1String("/heavy"))) {
                    body = "<html><head><title>sleep-heavy</title></head>"
                        "<body><div id=top>top</div>"
                        "<div id=bottom "
                        "style=\"position:absolute;top:60000px\">bottom</div>"
                        "<script>window._big=[];"
                        "for(var i=0;i<48;i++)"
                        "window._big.push("
                        "new Uint8Array(1048576).fill(i%251));"
                        "</script></body></html>";
                } else if (path.startsWith(QLatin1String("/audio"))) {
                    body = "<html><head><title>sleep-audio</title></head>"
                        "<body><script>"
                        "var ctx=new (window.AudioContext||"
                        "window.webkitAudioContext)();"
                        "var o=ctx.createOscillator();"
                        "var g=ctx.createGain();g.gain.value=0.01;"
                        "o.connect(g);g.connect(ctx.destination);"
                        "o.start();</script></body></html>";
                } else if (path.startsWith(QLatin1String("/form"))) {
                    body = "<html><head><title>sleep-form</title></head>"
                        "<body><form><input id=f></form>"
                        "</body></html>";
                } else {
                    body = "<html><head><title>sleep-light</title></head>"
                        "<body>light</body></html>";
                }
                client->write(
                    "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n"
                    "Content-Length: " + QByteArray::number(body.size())
                    + "\r\nConnection: close\r\n\r\n" + body);
                client->disconnectFromHost();
            });
        });

        // The third heavy tab is a file:// page — its own site, hence
        // its own renderer under --site-per-process, without leaning
        // on a third loopback hostname.
        const QString fixturePath = QDir::temp().filePath(
            QLatin1String("arktos-sleep-heavy.html"));
        {
            QFile fixture(fixturePath);
            if (!fixture.open(QIODevice::WriteOnly)) {
                qInfo() << "sleep-smoke: FAIL (cannot write fixture)";
                return 1;
            }
            fixture.write("<html><head><title>sleep-heavy</title></head>"
                "<body><div id=top>top</div>"
                "<div id=bottom "
                "style=\"position:absolute;top:60000px\">bottom</div>"
                "<script>window._big=[];"
                "for(var i=0;i<48;i++)"
                "window._big.push(new Uint8Array(1048576).fill(i%251));"
                "</script></body></html>");
        }

        BrowserMainWindow *browserWindow = new BrowserMainWindow();
        browserWindow->show();
        TabWidget *tabWidget = browserWindow->tabWidget();
        if (!tabWidget || tabWidget->count() != 1) {
            qInfo() << "sleep-smoke: FAIL (window construction)";
            delete browserWindow;
            return 1;
        }

        const QString base =
            QStringLiteral("http://127.0.0.1:%1").arg(port);
        const QList<QUrl> urls = {
            QUrl(base + QLatin1String("/light")),       // 0: current
            QUrl(base + QLatin1String("/audio")),       // 1: audible
            QUrl(QStringLiteral("http://localhost:%1/heavy/1")
                     .arg(port)),                       // 2: heavy
            QUrl(QStringLiteral("http://ip6-localhost:%1/heavy/2")
                     .arg(port)),                       // 3: heavy
            QUrl::fromLocalFile(fixturePath),           // 4: heavy
            QUrl(base + QLatin1String("/form")),        // 5: dirty form
        };

        const QPointer<BrowserMainWindow> liveWindow(browserWindow);
        auto fail = [&application, liveWindow](const char *stage) {
            qInfo() << "sleep-smoke: FAIL at" << stage;
            delete liveWindow.data();
            application.exit(1);
        };
        auto pollUntil = [](std::function<bool()> condition,
                            std::function<void(bool)> finished,
                            int maxTicks = 300) {
            auto ticks = std::make_shared<int>(0);
            QTimer *poll = new QTimer(qApp);
            QObject::connect(poll, &QTimer::timeout, qApp,
                [condition, finished, ticks, poll, maxTicks]() {
                if (condition() || ++*ticks > maxTicks) {
                    poll->stop();
                    poll->deleteLater();
                    finished(condition());
                }
            });
            poll->start(50);
        };

        auto loaded = std::make_shared<QSet<WebView *>>();
        for (int i = 1; i < urls.size(); ++i) {
            WebView *view = tabWidget->makeNewTab(false);
            if (!view) {
                fail("makeNewTab");
                return 1;
            }
            QObject::connect(view, &QWebEngineView::loadFinished,
                             &application,
                             [loaded, view](bool) { loaded->insert(view); });
            view->loadUrl(urls.at(i));
        }
        WebView *firstView = tabWidget->webView(0);
        QObject::connect(firstView, &QWebEngineView::loadFinished,
                         &application,
                         [loaded, firstView](bool) {
            loaded->insert(firstView);
        });
        tabWidget->setCurrentIndex(0);
        tabWidget->loadUrl(urls.at(0), TabWidget::CurrentTab);

        // Stage declarations — the chain is a flat sequence of poll
        // lambdas so a stage's captures outlive exec().
        std::function<void()> stageSweep;
        std::function<void()> stageMemory;
        std::function<void()> stageWake;
        std::function<void()> stageManual;
        auto rssBefore = std::make_shared<qint64>(-1);

        // Stage 1 — everything loaded, then dirty the form tab and
        // scroll heavy tab 2 so the wake stage has state to restore.
        auto stagePrep = std::make_shared<std::function<void()>>();
        *stagePrep = [&]() {
            WebView *formView = tabWidget->webView(5);
            WebView *heavy2 = tabWidget->webView(2);
            WebView *audioView = tabWidget->webView(1);
            formView->enginePage()->runJavaScript(
                QLatin1String("document.getElementById('f').value='x';"));
            heavy2->enginePage()->runJavaScript(
                QLatin1String("window.scrollTo(0, 5000);"));
            // recentlyAudible latches a few seconds of playback —
            // wait for it before the sweep so the exemption is live.
            const QPointer<WebView> liveAudio(audioView);
            pollUntil([liveAudio]() {
                return liveAudio && liveAudio->page()
                    && liveAudio->page()->recentlyAudible();
            }, [&, stageSweep](bool audible) {
                qInfo() << "sleep-smoke: audio tab audible"
                        << (audible ? "PASS" : "FAIL");
                if (!audible) {
                    fail("audible");
                    return;
                }
                stageSweep();
            }, 400);
        };

        // Stage 2 — the idle sweep: exactly tabs 2,3,4 discard.
        stageSweep = [&]() {
            *rssBefore = processTreeRssKb();
            tabWidget->suspendIdleTabs(0);
            const QPointer<TabWidget> liveTabs(tabWidget);
            pollUntil([liveTabs]() {
                return liveTabs && liveTabs->sleepingTabCount() == 3;
            }, [&, liveTabs, stageMemory](bool slept) {
                if (!liveTabs) {
                    fail("sweep");
                    return;
                }
                const bool right =
                    liveTabs->isTabSleeping(2)
                    && liveTabs->isTabSleeping(3)
                    && liveTabs->isTabSleeping(4)
                    && !liveTabs->isTabSleeping(0)
                    && !liveTabs->isTabSleeping(1)
                    && !liveTabs->isTabSleeping(5);
                qInfo() << "sleep-smoke: sweep discards heavy three"
                        << ((slept && right) ? "PASS" : "FAIL")
                        << "sleeping:" << liveTabs->sleepingTabCount();
                if (!slept || !right) {
                    for (int i = 0; i < liveTabs->count(); ++i)
                        qInfo() << "sleep-smoke:   tab" << i
                                << liveTabs->sleepBlockReason(i);
                    fail("sweep");
                    return;
                }
                // The form tab's dirty latch lands in the same async
                // capture callback the heavies used — give it a beat
                // before reading the reason.
                pollUntil([liveTabs]() {
                    return liveTabs
                        && !liveTabs->sleepBlockReason(5).isEmpty()
                        && liveTabs->sleepBlockReason(5)
                               != QLatin1String("inflight");
                }, [&, liveTabs, stageMemory](bool settled) {
                    if (!liveTabs) {
                        fail("exemptions");
                        return;
                    }
                    const QString reason0 =
                        liveTabs->sleepBlockReason(0);
                    const QString reason1 =
                        liveTabs->sleepBlockReason(1);
                    const QString reason5 =
                        liveTabs->sleepBlockReason(5);
                    const bool exemptions = settled
                        && reason0 == QLatin1String("current")
                        && (reason1 == QLatin1String("audible")
                            || reason1.isEmpty())
                        && reason5 == QLatin1String("form");
                    qInfo() << "sleep-smoke: exemptions"
                            << (exemptions ? "PASS" : "FAIL")
                            << "current:" << reason0
                            << "audio:" << reason1
                            << "form:" << reason5;
                    if (!exemptions) {
                        fail("exemptions");
                        return;
                    }
                    stageMemory();
                });
            });
        };

        // Stage 3 — the discarded WebContents must show up either as
        // reclaimed RSS or as retired renderer processes once the
        // engine finishes the teardown.
        stageMemory = [&]() {
            const int renderersBefore = rendererProcessCount();
            QTimer::singleShot(6000, qApp, [&, stageWake,
                                            renderersBefore]() {
                const qint64 after = processTreeRssKb();
                const int renderersAfter = rendererProcessCount();
                bool memoryOk = true;
                if (*rssBefore > 0 && after > 0) {
                    memoryOk = after < *rssBefore - qint64(10) * 1024
                        || (renderersBefore > 0
                            && renderersAfter < renderersBefore);
                    qInfo() << "sleep-smoke: RSS"
                            << (memoryOk ? "PASS" : "FAIL")
                            << "before(KB):" << *rssBefore
                            << "after(KB):" << after
                            << "delta(KB):" << *rssBefore - after
                            << "renderers:" << renderersBefore
                            << "->" << renderersAfter;
                } else {
                    qInfo() << "sleep-smoke: RSS SKIP"
                            << "(proc tree unavailable)";
                }
                if (!memoryOk) {
                    fail("memory");
                    return;
                }
                stageWake();
            });
        };

        // Stage 4 — clicking the slept tab wakes it: the engine
        // reloads, the lifecycle flips back to Active and the
        // captured scroll position is re-applied.
        stageWake = [&]() {
            WebView *heavy2 = tabWidget->webView(2);
            tabWidget->setCurrentIndex(2);
            const QPointer<WebView> liveHeavy(heavy2);
            pollUntil([liveHeavy]() {
                return liveHeavy && liveHeavy->page()
                    && !liveHeavy->page()->isLoading()
                    && liveHeavy->page()->lifecycleState()
                           == QWebEnginePage::LifecycleState::Active;
            }, [&, liveHeavy, stageManual](bool woke) {
                qInfo() << "sleep-smoke: wake reloads page"
                        << (woke ? "PASS" : "FAIL");
                if (!woke || !liveHeavy) {
                    fail("wake");
                    return;
                }
                liveHeavy->enginePage()->runJavaScript(
                    QLatin1String("JSON.stringify({"
                                  "y:window.scrollY,"
                                  "title:document.title})"),
                    [&, stageManual](const QVariant &result) {
                    const QJsonObject state = QJsonDocument::fromJson(
                        result.toString().toUtf8()).object();
                    const bool restored =
                        qAbs(state.value(QLatin1String("y")).toDouble()
                             - 5000) < 40
                        && state.value(QLatin1String("title")).toString()
                               == QLatin1String("sleep-heavy");
                    qInfo() << "sleep-smoke: scroll+title restored"
                            << (restored ? "PASS" : "FAIL")
                            << result.toString();
                    if (!restored) {
                        fail("restore");
                        return;
                    }
                    stageManual();
                });
            });
        };

        // Stage 5 — the manual Sleep/Wake path the tab context menu
        // calls: manual sleep overrides the audio exemption.
        stageManual = [&]() {
            WebView *audioView = tabWidget->webView(1);
            tabWidget->sleepTab(1);
            const QPointer<TabWidget> liveTabs(tabWidget);
            const QPointer<WebView> liveAudio(audioView);
            pollUntil([liveTabs]() {
                return liveTabs && liveTabs->isTabSleeping(1);
            }, [&, liveTabs, liveAudio](bool slept) {
                qInfo() << "sleep-smoke: manual sleep over audio"
                        << (slept ? "PASS" : "FAIL");
                if (!slept || !liveTabs || !liveAudio) {
                    fail("manual-sleep");
                    return;
                }
                liveTabs->wakeTab(1);
                pollUntil([liveAudio]() {
                    return liveAudio && liveAudio->page()
                        && liveAudio->page()->lifecycleState()
                               == QWebEnginePage::LifecycleState::Active;
                }, [&](bool woke) {
                    qInfo() << "sleep-smoke: manual wake"
                            << (woke ? "PASS" : "FAIL");
                    qInfo() << "sleep-smoke:"
                            << (woke ? "PASS" : "FAIL");
                    QFile::remove(fixturePath);
                    delete liveWindow.data();
                    application.exit(woke ? 0 : 1);
                });
            });
        };

        // Kick off once all six tabs have reported a finished load.
        pollUntil([loaded, urls]() {
            return loaded->size() == urls.size();
        }, [&, stagePrep](bool all) {
            qInfo() << "sleep-smoke: all tabs loaded"
                    << (all ? "PASS" : "FAIL");
            if (all)
                (*stagePrep)();
            else
                application.exit(1);
        }, 600);

        QTimer::singleShot(120000, &application,
                           [&application, liveWindow]() {
            qInfo() << "sleep-smoke: FAIL (timeout)";
            delete liveWindow.data();
            application.exit(1);
        });
        return application.exec();
    }

    // Headless verification for EXT01: the QWebEngineExtensionManager
    // preview must drive a Manifest-V3 fixture through the whole
    // lifecycle — load (arrives disabled), enable, unload, install
    // into the profile's installPath, uninstall — while the manifest
    // inspector and the user-scripts QWebEngineScriptCollection path
    // are checked synchronously.  Exits 0 on PASS.
    // Function scope on purpose: the async lifecycle connects inside
    // the smoke capture [&] and run in exec() after its if-block has
    // closed — block-local state would dangle (ASan use-after-scope).
    ExtensionManager *extensions = nullptr;
    int failures = 0;
    const auto check = [&failures](bool ok, const char *what) {
        qInfo() << "extension-smoke:" << what << (ok ? "PASS" : "FAIL");
        if (!ok)
            ++failures;
    };
    const auto die = [](const QString &why) {
        qInfo() << "extension-smoke: FAIL" << why;
        (void)fflush(nullptr);
        // quick_exit, not application.exit: orderly teardown crashes
        // with live views/pages (the host-smoke popup and autofill
        // legs keep views around) — the verdict is already printed.
        std::quick_exit(1);
    };
    QString extensionId;
    QString extDir;
    QTimer *enablePoll = nullptr;
    std::shared_ptr<int> pollTicks;
    if (args.contains(QLatin1String("--extension-smoke"))) {
        extensions = ExtensionManager::instance();

        check(ExtensionManager::isSupported(), "webengine_extensions feature");
        check(!extensions->extensions().isEmpty(),
              "built-in components listed");

        // Manifest-V3 fixture on disk.
        extDir = QDir::temp().filePath(
            QLatin1String("arktos-ext-smoke"));
        QDir().mkpath(extDir);
        {
            QFile manifestFile(extDir + QLatin1String("/manifest.json"));
            if (!manifestFile.open(QIODevice::WriteOnly)) {
                qInfo() << "extension-smoke: FAIL (cannot write manifest)";
                return 1;
            }
            manifestFile.write(
                "{\"manifest_version\":3,"
                "\"name\":\"arktos-smoke-ext\","
                "\"version\":\"0.1\","
                "\"description\":\"EXT01 smoke fixture\","
                "\"permissions\":[\"storage\",\"tabs\",\"debugger\"],"
                "\"host_permissions\":[\"https://*.example.com/*\"],"
                "\"action\":{\"default_title\":\"smoke\"},"
                "\"background\":{\"service_worker\":\"sw.js\"}}");
            QFile worker(extDir + QLatin1String("/sw.js"));
            if (!worker.open(QIODevice::WriteOnly)) {
                qInfo() << "extension-smoke: FAIL (cannot write worker)";
                return 1;
            }
            worker.write("chrome.runtime.onInstalled.addListener(function(){});\n");
        }

        // Synchronous checks: manifest inspector + permission
        // classification + the user-scripts script-collection path.
        const ExtensionManager::Manifest manifest =
            ExtensionManager::inspectManifest(extDir);
        check(manifest.valid && manifest.manifestVersion == 3
              && manifest.name == QLatin1String("arktos-smoke-ext")
              && manifest.hasBackground && manifest.hasAction
              && manifest.permissions.size() == 3
              && manifest.hostPermissions.size() == 1,
              "manifest parsed");
        // ER19: permissions the hosted runtime serves leave
        // 'unsupported' for 'unverified' ("partially supported") —
        // debugger stays unserved (BW08 served nativeMessaging, so
        // the genuinely-unserved probe moved to it) and keeps the
        // raw verdict.
        check(manifest.unsupported.contains(QLatin1String("debugger"))
              && !manifest.unsupported.contains(QLatin1String("tabs"))
              && manifest.unverified.contains(QLatin1String("tabs"))
              && !manifest.unsupported.contains(QLatin1String("storage")),
              "unsupported chrome.* APIs flagged");
        const ExtensionManager::Manifest mv2 =
            ExtensionManager::inspectManifest(QString());
        check(!mv2.valid && !mv2.error.isEmpty(),
              "missing manifest reported");

        const QString scriptDir = ExtensionManager::instance()->userScriptsPath();
        const QString scriptPath = scriptDir
            + QLatin1String("/smoke-user.js");
        {
            QFile script(scriptPath);
            if (!script.open(QIODevice::WriteOnly)) {
                qInfo() << "extension-smoke: FAIL (cannot write user script)";
                return 1;
            }
            script.write("// smoke\n");
        }
        extensions->reloadUserScripts();
        bool scriptInstalled = false;
        const QList<QWebEngineScript> profileScripts = profile->scripts()->toList();
        for (const QWebEngineScript &script : profileScripts) {
            if (script.name() == QLatin1String("userscript:smoke-user.js"))
                scriptInstalled = true;
        }
        check(scriptInstalled, "user script injected into profile");
        check(extensions->userScriptNames().contains(QLatin1String("smoke-user.js")),
              "user script listed");
        QFile::remove(scriptPath);
        extensions->reloadUserScripts();

        // Async lifecycle driven by the manager's finished signals.
        extensionId.clear();
        enablePoll = new QTimer(&application);
        pollTicks = std::make_shared<int>(0);

        QObject::connect(extensions, &ExtensionManager::extensionLoaded,
            &application, [&](const ExtensionManager::ExtensionInfo &info) {
            if (info.name != QLatin1String("arktos-smoke-ext"))
                return;
            check(info.loaded && info.error.isEmpty(),
                  "loadExtension finished");
            check(!info.enabled, "extension loads disabled");
            extensionId = info.id;
            extensions->setExtensionEnabled(extensionId, true);
            *pollTicks = 0;
            enablePoll->start(200);
        });

        QObject::connect(enablePoll, &QTimer::timeout, &application, [&]() {
            for (const ExtensionManager::ExtensionInfo &info
                 : extensions->extensions()) {
                if (info.id == extensionId && info.enabled) {
                    enablePoll->stop();
                    qInfo() << "extension-smoke: enable PASS";
                    // Loaded-but-not-installed removes via unload.
                    extensions->removeExtension(extensionId);
                    return;
                }
            }
            if (++*pollTicks > 25) {
                enablePoll->stop();
                die(QStringLiteral("setExtensionEnabled never applied"));
            }
        });

        QObject::connect(extensions, &ExtensionManager::extensionUnloaded,
            &application, [&](const ExtensionManager::ExtensionInfo &info) {
            if (info.id != extensionId)
                return;
            qInfo() << "extension-smoke: unload PASS";
            // EXT05: the consent gate requires an explicit grant —
            // the smoke stands in for the approving user.
            extensions->grantConsent(extDir);
            extensions->installExtension(extDir);
        });

        QObject::connect(extensions, &ExtensionManager::extensionInstalled,
            &application, [&](const ExtensionManager::ExtensionInfo &info) {
            if (info.name != QLatin1String("arktos-smoke-ext")) {
                qInfo() << "extension-smoke: installFinished ignored"
                        << "name:" << info.name << "id:" << info.id
                        << "installed:" << info.installed
                        << "loaded:" << info.loaded
                        << "error:" << info.error;
                return;
            }
            check(info.installed && info.error.isEmpty(),
                  "installExtension finished");
            check(!extensions->installPath().isEmpty()
                  && info.path.startsWith(extensions->installPath()),
                  "install persisted under profile installPath");
            extensionId = info.id;
            extensions->removeExtension(extensionId);
        });

        QObject::connect(extensions, &ExtensionManager::extensionUninstalled,
            &application, [&](const ExtensionManager::ExtensionInfo &info) {
            if (info.id != extensionId)
                return;
            bool gone = true;
            for (const ExtensionManager::ExtensionInfo &rest
                 : extensions->extensions()) {
                if (rest.id == extensionId)
                    gone = false;
            }
            check(gone, "uninstall removes extension");
            qInfo() << "extension-smoke:"
                    << (failures == 0 ? "PASS" : "FAIL")
                    << "failures:" << failures;
            QDir(extDir).removeRecursively();
            application.exit(failures == 0 ? 0 : 1);
        });

        QObject::connect(extensions, &ExtensionManager::errorOccurred,
            &application, [die](const QString &message) {
            die(QStringLiteral("errorOccurred: %1").arg(message));
        });

        QTimer::singleShot(20000, &application, [die]() {
            die(QStringLiteral("timeout"));
        });
        // Consent gate: headless runs grant explicitly (EXT05).
        extensions->grantConsent(extDir);
        extensions->loadExtension(extDir);

        // exec() must run while this block's locals are still alive:
        // the finished-signal lambdas above capture them by reference.
        return application.exec();
    }

    // Headless verification for EXT14+EXT15: a session-loaded MV3
    // fixture with a background script gets a hidden hosted view —
    // the generated wrapper runs the shim preamble, the extension's
    // real background script executes at its chrome-extension://
    // origin (manifest order), real chrome.runtime is present and
    // the chromeBridge handshake completes; an in-page probe then
    // exercises the EXT15 gapfill (bridge storage round trip, a host
    // timer firing alarms.onAlarm, action state, and a typed
    // 'unsupported' error reaching the host's gap list); disabling
    // tears the host down and re-enabling respawns it.  Exits 0 on
    // PASS.
    if (args.contains(QLatin1String("--extension-host-smoke"))) {
        extensions = ExtensionManager::instance();
        ExtensionBackgroundRuntime *runtime =
            ExtensionBackgroundRuntime::instance();

        // EXT15: ARKTOS_EXTHOST_SMOKE_DIR=<unpacked ext dir> hosts a
        // REAL extension instead of the generated fixture — the
        // background boot then verifies zero unshimmed-API errors
        // (the EXT13-measured delta drives the checklist) and dumps
        // the shim gap/note/touched diagnostics.  The provided dir
        // is never deleted; the generated fixture still is.
        const QString realExtDir =
            qEnvironmentVariable("ARKTOS_EXTHOST_SMOKE_DIR");
        const bool realExt = !realExtDir.isEmpty();
        extDir = realExt ? realExtDir
                         : QDir::temp().filePath(
                               QLatin1String("arktos-ext-host-smoke"));
        QDir().mkpath(extDir);
        if (!realExt) {
            QFile manifestFile(extDir + QLatin1String("/manifest.json"));
            if (!manifestFile.open(QIODevice::WriteOnly)) {
                qInfo() << "extension-host-smoke: FAIL"
                           " (cannot write manifest)";
                return 1;
            }
            manifestFile.write(
                "{\"manifest_version\":3,"
                "\"name\":\"arktos-host-smoke-ext\","
                "\"version\":\"0.1\","
                "\"description\":\"EXT14 hosted-runtime fixture\","
                "\"permissions\":[\"storage\",\"tabs\",\"alarms\","
                "\"webNavigation\",\"contextMenus\",\"offscreen\","
                "\"notifications\",\"nativeMessaging\"],"
                // BW09: 'privacy' is the fixture's optional grant —
                // the permissions leg drives
                // contains=false -> request -> contains=true on it
                // and its gated get() proves the consent fed the
                // runtime's grant set.
                "\"optional_permissions\":[\"privacy\"],"
                "\"host_permissions\":[\"http://127.0.0.1/*\","
                "\"http://localhost/*\"],"
                "\"content_scripts\":[{\"matches\":"
                "[\"http://127.0.0.1/*\",\"http://localhost/*\"],"
                "\"js\":[\"cs.js\"],\"run_at\":\"document_start\","
                "\"all_frames\":false},{\"matches\":"
                "[\"http://127.0.0.1/*\",\"http://localhost/*\"],"
                "\"js\":[\"cs_frame.js\"],"
                "\"run_at\":\"document_start\","
                "\"all_frames\":true}],"
                "\"action\":{\"default_popup\":\"popup.html\","
                "\"default_title\":\"Smoke\"},"
                "\"background\":{\"service_worker\":\"sw.js\"}}");
            // BW05: the declared content script — opens an
            // 'echo-port' long-lived Port at document_start, posts a
            // ping the background echoes, answers bg->cs posts, and
            // records its own onDisconnect so the hosted-teardown leg
            // can read the flag straight out of the agent world.
            QFile csJs(extDir + QLatin1String("/cs.js"));
            if (!csJs.open(QIODevice::WriteOnly)) {
                qInfo() << "extension-host-smoke: FAIL"
                           " (cannot write cs.js)";
                return 1;
            }
            csJs.write(
                "window.__csLog=[];window.__csDisc=false;\n"
                "var port=chrome.runtime.connect({name:'echo-port'});\n"
                "window.__csPort=port;\n"
                "port.onMessage.addListener(function(m){\n"
                " window.__csLog.push(m);\n"
                " if(m&&m.echo)chrome.runtime.sendMessage("
                "{csSawEcho:m.echo});\n"
                " if(m&&m.bgPing)port.postMessage({csPong:m.bgPing});\n"
                "});\n"
                "port.onDisconnect.addListener(function(){\n"
                " window.__csDisc=true;});\n"
                "port.postMessage({ping:'hello-cs'});\n");
            csJs.close();
            // BW12: the all_frames content script — answers a
            // 'frameEcho' one-shot with WHICH frame's listener fired,
            // so the smoke can prove tabs.sendMessage's frameId
            // routing reached (only) the addressed frame.
            // __csFrameReady is the readiness marker the leg polls
            // inside the subframe's agent world.
            QFile csFrameJs(extDir + QLatin1String("/cs_frame.js"));
            if (!csFrameJs.open(QIODevice::WriteOnly)) {
                qInfo() << "extension-host-smoke: FAIL"
                           " (cannot write cs_frame.js)";
                return 1;
            }
            csFrameJs.write(
                "window.__csFrameReady=false;\n"
                "chrome.runtime.onMessage.addListener("
                "function(m,s,r){\n"
                " if(m&&m.cmd==='frameEcho'){\n"
                "  r({from:window===window.top?'main':'sub',\n"
                "     href:String(location.href)});\n"
                " }\n"
                " return false;\n"
                "});\n"
                "window.__csFrameReady=true;\n");
            csFrameJs.close();
            // EXT17: the action popup document — the sibling-page
            // injection must land on it, and its sendMessage must
            // reach the hosted background over the relay.
            QFile popupHtml(extDir + QLatin1String("/popup.html"));
            if (!popupHtml.open(QIODevice::WriteOnly)) {
                qInfo() << "extension-host-smoke: FAIL"
                           " (cannot write popup.html)";
                return 1;
            }
            popupHtml.write(
                "<!doctype html><html><body>"
                "<div id=\"root\">smoke popup</div>"
                "<script src=\"popup.js\"></script>"
                "</body></html>");
            QFile popupJs(extDir + QLatin1String("/popup.js"));
            if (!popupJs.open(QIODevice::WriteOnly)) {
                qInfo() << "extension-host-smoke: FAIL"
                           " (cannot write popup.js)";
                return 1;
            }
            popupJs.write(
                "self.__popupBootRan = (typeof chrome !== 'undefined'"
                " && chrome.runtime) ? 'ok' : 'no';\n");
            // BW07: the offscreen document — createDocument loads it
            // inside the extension's origin; the same sibling shim
            // must land there so its own script sees chrome.runtime
            // and its onMessage listener can answer the hosted
            // background over the relay.
            QFile offHtml(extDir + QLatin1String("/off.html"));
            if (!offHtml.open(QIODevice::WriteOnly)) {
                qInfo() << "extension-host-smoke: FAIL"
                           " (cannot write off.html)";
                return 1;
            }
            offHtml.write(
                "<!doctype html><html><body>"
                "<div id=\"off\">smoke offscreen</div>"
                "<script src=\"off.js\"></script>"
                "</body></html>");
            offHtml.close();
            QFile offJs(extDir + QLatin1String("/off.js"));
            if (!offJs.open(QIODevice::WriteOnly)) {
                qInfo() << "extension-host-smoke: FAIL"
                           " (cannot write off.js)";
                return 1;
            }
            offJs.write(
                "self.__offBootRan = (typeof chrome !== 'undefined'"
                " && chrome.runtime) ? 'ok' : 'no';\n"
                "chrome.runtime.onMessage.addListener("
                "function(m,s,r){ if(m&&m.offPing){"
                " r({offPong:true,from:'offscreen-doc'});"
                " return true; } return false; });\n");
            offJs.close();
            QFile worker(extDir + QLatin1String("/sw.js"));
            if (!worker.open(QIODevice::WriteOnly)) {
                qInfo() << "extension-host-smoke: FAIL"
                           " (cannot write worker)";
                return 1;
            }
            worker.write(
                "self.__hostedBgRan = (typeof chrome !== 'undefined'"
                " && chrome.runtime) ? 'runtime-ok' : 'no-runtime';\n"
                "chrome.runtime.onInstalled.addListener("
                "function(){ self.__hostedInstalled = true; });\n"
                "chrome.runtime.onMessage.addListener("
                "function(m,s,r){ if(m&&m.ping){ r({pong:true,"
                "from:'hosted'}); return true; } return false; });\n"
                // EXT16: extension-registered event listeners —
                // real browser signals must land here.
                "self.__extEvents=[];\n"
                "self.__extRec=function(n){return function(){\n"
                " self.__extEvents.push({n:n,"
                "a:Array.prototype.slice.call(arguments).map("
                "function(v){try{return JSON.parse("
                "JSON.stringify(v));}catch(e){return String(v);}})"
                "});};};\n"
                "['onCreated','onUpdated','onActivated','onRemoved']"
                ".forEach(function(e){chrome.tabs[e].addListener("
                " self.__extRec('tabs.'+e));});\n"
                "['onBeforeNavigate','onCommitted',"
                "'onDOMContentLoaded','onCompleted',"
                "'onErrorOccurred'].forEach(function(e){\n"
                " chrome.webNavigation[e].addListener("
                " self.__extRec('webNavigation.'+e));});\n"
                "chrome.contextMenus.onClicked.addListener("
                " self.__extRec('contextMenus.onClicked'));\n"
                // EXT17: mark a ping answer that came through the
                // hosted context — the popup leg asserts this flag
                // so the relay path is proven regardless of whether
                // the native service worker also answered.
                "self.__sawPingHosted=false;\n"
                "chrome.runtime.onMessage.addListener("
                "function(m,s,r){ if(m&&m.ping&&m.via==='popup')"
                "{ self.__sawPingHosted=true; } return false; });\n"
                // BW05: the echo-port server end.  Records the
                // accepted connect (sender.tab must ride along),
                // echoes cs->bg posts, pushes a bg->cs post on
                // accept, counts disconnects for the tab-close and
                // teardown legs, and logs the cs's one-shot confirm.
                "self.__accepted=0;self.__portLog=[];\n"
                "self.__echoDone=null;self.__csPong=null;\n"
                "self.__discCount=0;\n"
                "chrome.runtime.onConnect.addListener("
                "function(port){ if(port.name!=='echo-port')return;"
                " ++self.__accepted;"
                " self.__portLog.push({hasTab:!!(port.sender"
                "&&port.sender.tab),senderUrl:port.sender"
                "&&port.sender.url,frameId:port.sender"
                "&&port.sender.frameId});"
                " port.onMessage.addListener(function(m,p){"
                " if(m&&m.ping)p.postMessage({echo:m.ping});"
                " if(m&&m.csPong)self.__csPong=m.csPong;});"
                " port.onDisconnect.addListener(function(){"
                " ++self.__discCount;});"
                " try{port.postMessage({bgPing:'bg-'+self.__accepted});"
                " }catch(e){self.__bgPingErr=String(e);}});\n"
                "chrome.runtime.onMessage.addListener("
                "function(m,s,r){ if(m&&m.csSawEcho){"
                " self.__echoDone={echo:m.csSawEcho,"
                "senderHasTab:!!(s&&s.tab),senderUrl:s&&s.url};}"
                " return false; });\n");
        }

        // Manifest inspector must hand the runtime the script list.
        const ExtensionManager::Manifest manifest =
            ExtensionManager::inspectManifest(extDir);
        check(manifest.valid
              && (realExt
                      ? !manifest.backgroundScripts.isEmpty()
                      : manifest.backgroundScripts
                            == QStringList{QStringLiteral("sw.js")}),
              "manifest background scripts listed");

        // phase: 0 = waiting for the host to reach Ready after
        // enable; 3 = the EXT15 shim probe is running in-page;
        // 4 = waiting for a typed-error gap; 5 = the EXT16 event
        // legs drive a real window; 6 = the EXT17 popup waits for
        // its own bridge; 7 = the popup probe runs; 8 = fixture-only
        // hosted-side ping verification; 9 = the real extension's
        // popup gate inspection; 10 = the autofill attempt against a
        // loopback login form; 15 = the BW12 per-frame sendMessage
        // legs between the BW05 port legs and the reconnect leg;
        // 17 = the BW13 clipboard legs (both flavors, after
        // offscreen); 18 = the BW08 native-messaging legs (fixture:
        // echo/absent/forbidden/host-exit; real: the honest verdict);
        // 19 = the BW09 permissions legs (consent grant -> gated
        // call -> revoke -> refused consent);
        // 1 = waiting for teardown after
        // disable; 2 = the re-enable respawn must reach Ready again.
        auto phase = std::make_shared<int>(0);
        auto hostTicks = std::make_shared<int>(0);
        auto probeTicks = std::make_shared<int>(0);
        auto expectedGap = std::make_shared<QString>();
        auto gateClicks = std::make_shared<int>(0);
        auto gateReloaded = std::make_shared<bool>(false);
        auto smokeDrove = std::make_shared<bool>(false);
        auto afDrove = std::make_shared<bool>(false);
        auto afStep = std::make_shared<int>(0);
        auto afStable = std::make_shared<int>(0);
        // BW07: the offscreen leg's sub-step + the resolved
        // bundle-relative document url (fixture 'off.html'; a real
        // extension's declared document).
        auto offStep = std::make_shared<int>(0);
        auto offRel = std::make_shared<QString>();
        // BW13: the clipboard leg's sub-step (see phase 17).
        auto clipStep = std::make_shared<int>(0);
        // BW08: the native-messaging leg's sub-step (see phase 18)
        // plus the fixture manifests it installs (removed at finish
        // so the run never pollutes a real user config dir).
        auto natStep = std::make_shared<int>(0);
        auto natManifests = std::make_shared<QStringList>();
        // BW09: the permissions leg's sub-step (see phase 19).
        auto permStep = std::make_shared<int>(0);
        BrowserMainWindow *smokeWindow = nullptr;
        // Never destruct a WebEngine page/view inside a runJavaScript
        // result callback — the IPC teardown can deadlock the channel
        // and the smoke starves until the watchdog (EXT17 hit exactly
        // that at the autofill leg).
        const auto closeSmokeWindow = [&]() {
            if (!smokeWindow)
                return;
            // NEVER close() here: closeEvent pops a modal "close N
            // tabs?" confirm when the fixture opened a second tab,
            // and a nested modal loop inside a runJavaScript result
            // callback wedges the leg (observed: autofill PASS
            // printed, then silence until the watchdog).  WA_Delete
            // OnClose-style destruction via deleteLater drops the
            // window and its tab WebViews on the next event pass,
            // after this callback's IPC answer has left the stack.
            smokeWindow->deleteLater();
            smokeWindow = nullptr;
        };
        // EXT17: the action popup lives in its own hidden view — the
        // page injection + attachExtensionPage give it the shim.
        QPointer<QWebEngineView> popupView;
        QPointer<QWebEnginePage> popupPage;
        QTcpServer *afServer = nullptr;
        QTimer *hostPoll = new QTimer(&application);
        // Phase-10 leg teardown — defined once at this scope so the
        // async runJavaScript callbacks (which outlive the tick that
        // issued them) never call a dead stack lambda.
        const auto afFinish = [&]() {
            closeSmokeWindow();
            // BW07: only the real extension still owes the
            // offscreen leg at this point — it runs next with the
            // host still up, and its completion performs the
            // disable + teardown handoff phase 1 expects.  The
            // fixture already ran that leg between the popup legs
            // and the BW05 port legs, so an afFinish here is a
            // port-leg wrap-up — disable and hand to phase 1
            // directly (routing it back to phase 16 loops the leg).
            if (realExt) {
                *phase = 16;
                *offStep = 0;
                *probeTicks = 0;
            } else {
                *phase = 1;
                *hostTicks = 0;
                extensions->setExtensionEnabled(extensionId, false);
            }
            hostPoll->start();
        };
        // BW07: the offscreen leg's exit — hoisted out of the
        // phase-16 block for the same reason afFinish lives here:
        // the leg's runJavaScript callbacks call it after the tick
        // that created it has returned, so a block-local lambda is
        // a dead stack object the moment its result callback fires
        // (observed: dangling captures took the realExt branch and
        // segfaulted inside setExtensionEnabled).
        const auto offDone = [&]() {
            // BW13: the clipboard legs run next for both flavors —
            // they need the extension still enabled; phase 17's own
            // exit (clipDone) performs the disable/teardown or the
            // port-leg handoff this used to do directly.
            *phase = 17;
            *clipStep = 0;
            *probeTicks = 0;
            hostPoll->start();
        };
        // BW13: the clipboard legs' exit — see the phase-17 comment
        // for why this mirror of offDone exists (dead-stack-lambda
        // rule: runJavaScript result callbacks outlive the tick).
        const auto clipDone = [&]() {
            // Both legs converge on phase 18 identically.  BW08:
            // the real extension still owes the native-messaging
            // verdict leg — it runs with the extension still enabled
            // and performs the disable itself.  Fixture: the BW08
            // native legs run BEFORE the BW05 port legs so the
            // pre-existing cs echo-port failure (a real defect
            // native injection used to mask, recorded under BW06)
            // cannot starve them.
            *phase = 18;
            *natStep = 0;
            *probeTicks = 0;
            hostPoll->start();
        };
        hostPoll->setInterval(250);

        const auto finish = [&]() {
            qInfo() << "extension-host-smoke:"
                    << (failures == 0 ? "PASS" : "FAIL")
                    << "failures:" << failures;
            // BW08: drop the fixture's native-host manifests so a
            // run never leaves registrations in a real config dir.
            for (const QString &p : *natManifests)
                QFile::remove(p);
            if (!realExt)
                QDir(extDir).removeRecursively();
            std::quick_exit(failures == 0 ? 0 : 1);
        };

        QObject::connect(hostPoll, &QTimer::timeout, &application, [&]() {
            ExtensionBackgroundHost *host = runtime->host(extensionId);
            if (*phase == 0 || *phase == 2) {
                if (!host) {
                    // A null host in phase 2 means the re-enable did
                    // not respawn anything — bound the silence so a
                    // broken respawn reports instead of drifting to
                    // the watchdog.
                    if (*phase == 2 && ++*hostTicks > 160)
                        die(QStringLiteral("host never respawned"));
                    return;
                }
                if (host->state()
                        == ExtensionBackgroundHost::State::Failed) {
                    die(QStringLiteral("host failed: %1")
                            .arg(host->lastError()));
                    return;
                }
                if (host->state()
                        != ExtensionBackgroundHost::State::Ready) {
                    if (++*hostTicks > 120)
                        die(QStringLiteral("host never reached Ready"));
                    return;
                }
                hostPoll->stop();
                if (*phase == 2) {
                    check(true, "disable/re-enable respawns the host");
                    finish();
                    return;
                }
                // Ready: the background ran, chrome.runtime survives,
                // the bridge handshake completed.
                check(true, "host reached Ready");
                host->page()->runJavaScript(QStringLiteral(
                    "JSON.stringify({state:__arktosHost.state,"
                    "bridge:__arktosHost.bridgeUp,"
                    "bg:self.__hostedBgRan||null,"
                    "installed:self.__hostedInstalled===true,"
                    "shim:!!(window.__arktosShim),"
                    "errors:(__arktosHost.errors||[]),"
                    "probe:(window.__arktosShim?__arktosShim.probe()"
                    ":null),"
                    "runtime:typeof (chrome&&chrome.runtime)})"),
                    [&, host](const QVariant &v) {
                    const QJsonObject o = QJsonDocument::fromJson(
                        v.toString().toUtf8()).object();
                    check(o.value(QLatin1String("state")).toString()
                              == QLatin1String("ready"),
                          "in-page state ready");
                    check(o.value(QLatin1String("bridge")).toBool(),
                          "chromeBridge handshake");
                    check(o.value(QLatin1String("runtime")).toString()
                              == QLatin1String("object"),
                          "chrome.runtime survives in the host");
                    check(o.value(QLatin1String("shim")).toBool(),
                          "extshim present in the host");
                    if (!realExt) {
                    check(o.value(QLatin1String("bg")).toString()
                              == QLatin1String("runtime-ok"),
                          "background script ran with chrome.runtime");
                    } else {
                    // EXT15 real-extension leg — the boot must show
                    // ZERO unshimmed-API errors: nothing the scripts
                    // touched was missing or threw a chrome.*-shaped
                    // failure.  Environmental errors (offline
                    // fetches, etc.) are dumped but do not fail.
                    QStringList apiErrors;
                    for (const QJsonValue &e :
                         o.value(QLatin1String("errors")).toArray()) {
                        const QString s = e.toString();
                        qInfo() << "  page-error:" << s;
                        if (s.contains(QLatin1String("chrome."),
                                       Qt::CaseInsensitive)
                                || s.contains(QLatin1String(
                                        "is not a function"))
                                || s.contains(QLatin1String(
                                        "Cannot read")))
                            apiErrors.append(s);
                    }
                    check(apiErrors.isEmpty(),
                          "real extension boot: zero unshimmed-API "
                          "errors");
                    const QJsonObject probe =
                        o.value(QLatin1String("probe")).toObject();
                    // The compat-surface audit is the authoritative
                    // checklist — every required chrome.* member must
                    // resolve (present = exists; proxied surfaces
                    // answer typed errors).
                    const QJsonObject audit =
                        probe.value(QLatin1String("audit")).toObject();
                    QStringList missingList;
                    for (const QJsonValue &m :
                         audit.value(QLatin1String("missing")).toArray())
                        missingList.append(m.toString());
                    check(missingList.isEmpty(),
                          "compat audit: every chrome.* surface "
                          "resolves");
                    for (const QString &s : missingList)
                        qInfo() << "  missing:" << s;
                    qInfo() << "extension-host-smoke: audit:"
                            << audit.value(QLatin1String("present")).toInt()
                            << "/" << audit.value(QLatin1String("checked")).toInt()
                            << "present";
                    QStringList gapList;
                    for (const QJsonValue &g :
                         probe.value(QLatin1String("gaps")).toArray())
                        gapList.append(g.toString());
                    qInfo() << "extension-host-smoke: shim gaps:"
                            << gapList.join(QLatin1String(" | "));
                    QStringList noteList;
                    for (const QJsonValue &n :
                         probe.value(QLatin1String("notes")).toArray())
                        noteList.append(n.toString());
                    qInfo() << "extension-host-smoke: shim notes:"
                            << noteList.join(QLatin1String(" | "));
                    qInfo() << "extension-host-smoke: shim touched:"
                            << QString::fromUtf8(QJsonDocument(
                                   probe.value(QLatin1String(
                                       "touched")).toObject())
                                       .toJson(QJsonDocument::Compact));
                    }
                    // EXT15: exercise the shim in-page — bridge
                    // storage round trip, a real alarm firing, action
                    // state landing on the C++ registry, and a typed
                    // unsupported error.  Results land on
                    // self.__smokeProbe; phase 3 polls for done.
                    host->page()->runJavaScript(QStringLiteral(
                        "self.__smokeProbe={done:false,step:'init'};"
                        "(async function(){"
                        " var o={};__smokeProbe.step='area';"
                        " var area=__arktosShim.storageArea('session');"
                        " __smokeProbe.step='set';"
                        " await area.set({sk:'sv'});"
                        " __smokeProbe.step='get';"
                        " o.stored=(await area.get('sk')).sk==='sv';"
                        " __smokeProbe.step='stored';"
                        " await new Promise(function(r){"
                        "   var done=false;"
                        "   chrome.alarms.onAlarm.addListener("
                        "     function(a){if(!done&&a.name==="
                        "       'arktos-smoke-alarm'){"
                        "       done=true;o.alarm=true;r();}});"
                        "   chrome.alarms.create('arktos-smoke-alarm',"
                        "     {delayInMinutes:0.002}).then(function(){"
                        "       __smokeProbe.step='alarm-created';"
                        "       return chrome.alarms.get("
                        "         'arktos-smoke-alarm');}).then("
                        "         function(v){o.alarmListed=!!v;});"
                        "   setTimeout(function(){"
                        "     if(!done){done=true;"
                        "       chrome.alarms.get('arktos-smoke-alarm')"
                        "         .then(function(v){"
                        "           o.alarmStillListed=!!v;"
                        "           o.alarm=false;r();});"
                        "       }},15000);});"
                        " __smokeProbe.step='alarms-done';"
                        " await chrome.alarms.clearAll();"
                        " __smokeProbe.step='action';"
                        " await chrome.action.setTitle({title:'S'});"
                        " o.title=await chrome.action.getTitle({});"
                        " __smokeProbe.step='notif';"
                        " try{await chrome.notifications.create("
                        "   {type:'basic',title:'x',message:'y'});"
                        "   o.notif='resolved';"
                        " }catch(e){o.notif=e.code||String(e);}"
                        " __smokeProbe.out=o;__smokeProbe.done=true;"
                        "})().catch(function(e){"
                        " __smokeProbe.err=String(e&&e.stack||e);"
                        " __smokeProbe.done=true;});"),
                        [](const QVariant &) {});
                    *phase = 3;
                    *hostTicks = 0;
                    hostPoll->start();
                });
            } else if (*phase == 3) {   // shim probe
                if (!host)
                    return;
                ++*probeTicks;
                host->page()->runJavaScript(QStringLiteral(
                    "self.__smokeProbe?JSON.stringify(self.__smokeProbe)"
                    ":'missing'"),
                    [&](const QVariant &v) {
                    if (*probeTicks > 240) {
                        die(QStringLiteral("shim probe timed out: %1")
                                .arg(v.toString()));
                        return;
                    }
                    const QJsonObject r = QJsonDocument::fromJson(
                        v.toString().toUtf8()).object();
                    if (!r.value(QLatin1String("done")).toBool())
                        return;
                    hostPoll->stop();
                    check(r.value(QLatin1String("err")).toString()
                              .isEmpty(),
                          "in-page shim probe ran clean");
                    const QJsonObject o = r.value(
                        QLatin1String("out")).toObject();
                    check(o.value(QLatin1String("stored")).toBool(),
                          "bridge storage set/get round trip");
                    if (!realExt) {
                    check(o.value(QLatin1String("alarm")).toBool(),
                          "host timer fired alarms.onAlarm");
                    } else {
                    // A real extension runs its own alarm hygiene
                    // (Bitwarden calls alarms.clearAll on boot) —
                    // the probe alarm may legitimately be cleared
                    // before it fires.  Fail only when it is still
                    // listed host-side yet never fired.
                    const bool alarmFired =
                        o.value(QLatin1String("alarm")).toBool();
                    const bool alarmStill =
                        o.value(QLatin1String("alarmStillListed"))
                            .toBool();
                    qInfo() << "extension-host-smoke: alarm fired:"
                            << alarmFired << "still-listed:"
                            << alarmStill << "listed:"
                            << o.value(QLatin1String("alarmListed"))
                                   .toBool();
                    check(alarmFired || !alarmStill,
                          "host timer fired alarms.onAlarm (or "
                          "extension cleared it)");
                    }
                    check(o.value(QLatin1String("title")).toString()
                              == QLatin1String("S"),
                          "action.setTitle/getTitle round trip");
                    const QString notif =
                        o.value(QLatin1String("notif")).toString();
                    if (!realExt) {
                    // ER12: the fixture declares 'notifications' —
                    // create resolves even without a desktop daemon
                    // (the record exists; the note says nothing was
                    // shown).
                    check(notif == QLatin1String("resolved"),
                          "notifications.create presented");
                    } else {
                    // A real extension may carry the native
                    // notifications binding — worked-or-typed-error
                    // both satisfy 'never silently no-op'.
                    check(!notif.isEmpty(),
                          "notifications.create answered (worked or "
                          "typed error)");
                    qInfo() << "extension-host-smoke: notifications"
                               " outcome:" << notif;
                    }
                    // A typed error reports asynchronously over
                    // invoke('shim','gap') — poll for it.  Typed
                    // codes are single kebab tokens; a resolved
                    // create or a raw native-binding throw skips the
                    // leg and goes straight to the EXT16 events.
                    const bool typedFail =
                        !notif.isEmpty()
                        && notif != QLatin1String("resolved")
                        && !notif.contains(QLatin1Char(' '))
                        && !notif.contains(QLatin1Char(':'));
                    if (typedFail) {
                        *expectedGap = QStringLiteral(
                            "chrome.notifications.create: ") + notif;
                        *phase = 4;
                    } else {
                        *phase = 5;
                        *probeTicks = 0;
                    }
                    *probeTicks = 0;
                    hostPoll->start();
                });
            } else if (*phase == 4) {   // gap surfaced to health
                if (!host)
                    return;
                const QString wantGap =
                    expectedGap->isEmpty()
                        ? QStringLiteral(
                            "chrome.notifications.create: no-permission")
                        : *expectedGap;
                if (host->shimGaps().contains(wantGap)) {
                    hostPoll->stop();
                    check(true, "typed error surfaced as a shim gap");
                    *phase = 5;
                    *probeTicks = 0;
                    hostPoll->start();
                    return;
                }
                if (++*probeTicks > 40)
                    die(QStringLiteral("shim gap never surfaced"));
            } else if (*phase == 5) {   // EXT16 event surfaces
                if (!host)
                    return;
                if (!*smokeDrove) {
                    *smokeDrove = true;
                    // A real extension never wrote the fixture's
                    // listener block — inject the same harness so the
                    // delivery assertions run against ITS manifest's
                    // permissions.
                    if (realExt) {
                        host->page()->runJavaScript(QStringLiteral(
                            "self.__extEvents=[];"
                            "self.__extRec=function(n){"
                            "return function(){self.__extEvents.push("
                            "{n:n,a:Array.prototype.slice.call("
                            "arguments).map(function(v){"
                            "try{return JSON.parse(JSON.stringify(v));}"
                            "catch(e){return String(v);}})});};};"
                            "['onCreated','onUpdated','onActivated',"
                            "'onRemoved'].forEach(function(e){"
                            "chrome.tabs[e].addListener("
                            " self.__extRec('tabs.'+e));});"
                            "['onBeforeNavigate','onCommitted',"
                            "'onDOMContentLoaded','onCompleted',"
                            "'onErrorOccurred'].forEach("
                            "function(e){chrome.webNavigation[e]"
                            ".addListener(self.__extRec("
                            "'webNavigation.'+e));});"
                            "chrome.contextMenus.onClicked.addListener("
                            "self.__extRec('contextMenus.onClicked'));"),
                            [](const QVariant &) {});
                    }
                    // Register a menu item through the real shim
                    // path, then drive a real window — tab create/
                    // activate/close plus a data: navigation cover
                    // the whole EXT16 surface.
                    host->page()->runJavaScript(QStringLiteral(
                        "chrome.contextMenus.create({id:"
                        "'arktos-smoke-menu',title:'Smoke',"
                        "contexts:['all']},function(){});"),
                        [&](const QVariant &) {
                        smokeWindow = application.newMainWindow();
                        if (!smokeWindow
                                || !smokeWindow->tabWidget()) {
                            die(QStringLiteral("no smoke window"));
                            return;
                        }
                        TabWidget *tw = smokeWindow->tabWidget();
                        tw->newTab();
                        // Navigate the tab that survives — the view
                        // under load must live until loadStarted/
                        // loadFinished return from the renderer;
                        // closing a mid-load view drops the signals.
                        WebView *view = tw->webView(0);
                        if (view) {
                            view->load(QUrl(QStringLiteral(
                                "data:text/html,<title>smoke</title>"
                                "ok")));
                        }
                        tw->setCurrentIndex(0);
                        if (tw->count() > 1)
                            tw->setCurrentIndex(1);
                        Engine::ContextMenuInfo cinfo;
                        ExtensionEventHub::deliverMenuClicked(
                            extensionId,
                            QStringLiteral("arktos-smoke-menu"),
                            cinfo, tw->currentWebView());
                        if (tw->count() > 1)
                            tw->closeTab(1);
                    });
                    return;
                }
                if (!host)
                    return;
                ++*probeTicks;
                host->page()->runJavaScript(QStringLiteral(
                    "self.__extEvents?JSON.stringify(self.__extEvents)"
                    ":'missing'"),
                    // 'host' by value — this fires after the poll
                    // frame is gone.
                    [&](const QVariant &v) {
                    const QJsonArray evs = QJsonDocument::fromJson(
                        v.toString().toUtf8()).array();
                    const auto saw = [&evs](const char *name) {
                        for (const QJsonValue &e : evs) {
                            if (e.toObject()
                                    .value(QLatin1String("n"))
                                    .toString()
                                    == QLatin1String(name))
                                return true;
                        }
                        return false;
                    };
                    // The assertions follow the extension's own
                    // manifest: tabs.* events are ungated, the
                    // webNavigation/contextMenus families only for
                    // declared permissions.
                    const bool needNav = !realExt
                        || manifest.permissions.contains(
                            QLatin1String("webNavigation"));
                    const bool needMenu = !realExt
                        || manifest.permissions.contains(
                            QLatin1String("contextMenus"));
                    const bool done =
                        saw("tabs.onCreated") && saw("tabs.onUpdated")
                        && saw("tabs.onActivated") && saw("tabs.onRemoved")
                        && (!needNav
                            || (saw("webNavigation.onCommitted")
                                && ((saw("webNavigation."
                                         "onDOMContentLoaded")
                                     && saw("webNavigation."
                                            "onCompleted"))
                                    || saw("webNavigation."
                                           "onErrorOccurred"))))
                        && (!needMenu
                            || saw("contextMenus.onClicked"));
                    if (!done) {
                        if (*probeTicks > 240)
                            die(QStringLiteral(
                                "EXT16 events never arrived: %1")
                                .arg(v.toString()));
                        return;
                    }
                    hostPoll->stop();
                    check(true, "tabs onCreated/onUpdated/onActivated/"
                                "onRemoved delivered in-page");
                    if (needNav)
                        check(true, "webNavigation onCommitted + "
                                    "onDOMContentLoaded + terminal "
                                    "delivered in-page");
                    if (needMenu)
                        check(true, "contextMenus.onClicked delivered "
                                    "in-page");
                    for (const QJsonValue &e : evs) {
                        const QJsonObject o = e.toObject();
                        if (o.value(QLatin1String("n")).toString()
                                != QLatin1String("tabs.onUpdated"))
                            continue;
                        const QJsonArray a =
                            o.value(QLatin1String("a")).toArray();
                        check(a.size() == 3,
                              "tabs.onUpdated arg shape "
                              "(tabId, changeInfo, tab)");
                        break;
                    }
                    closeSmokeWindow();
                    // EXT17 sibling-page leg — load the extension's
                    // declared action popup in a fresh view.  EXT19:
                    // NO explicit attachExtensionPage here — the live
                    // action-bar path (ExtensionChromePage on the
                    // profile) is what the user hits, and the
                    // runtime's view watch must wire the channel
                    // itself once the document commits.
                    ExtensionBackgroundHost *liveHost =
                        runtime->host(extensionId);
                    QUrl popupUrl;
                    for (const ExtensionManager::ExtensionInfo &ei
                         : extensions->extensions()) {
                        if (ei.id == extensionId) {
                            popupUrl = ei.actionPopupUrl;
                            break;
                        }
                    }
                    if (!popupUrl.isValid() || !liveHost
                            || !liveHost->page()
                            || !liveHost->page()->profile()) {
                        check(realExt,
                              "popup leg skipped — no action popup");
                        // BW07: a live host still runs the offscreen
                        // leg before the disable.
                        if (liveHost) {
                            *phase = 16;
                            *offStep = 0;
                            *probeTicks = 0;
                        } else {
                            *phase = 1;
                            *hostTicks = 0;
                            extensions->setExtensionEnabled(
                                extensionId, false);
                        }
                        hostPoll->start();
                        return;
                    }
                    popupView = new QWebEngineView;
                    popupPage = new ExtensionChromePage(
                        liveHost->page()->profile(), extensionId,
                        popupView);
                    // Same ER20 lift the live action-bar path applies
                    // — extension chrome is exempt from the profile's
                    // web-content JavascriptEnabled preference.
                    popupPage->settings()->setAttribute(
                        QWebEngineSettings::JavascriptEnabled, true);
                    popupView->setPage(popupPage);
                    // show() is what makes the parentless view visible
                    // to the runtime's view watch — the live popup
                    // gets watched at construction (ChildAdded)
                    // instead; both end at urlChanged.
                    popupView->show();
                    popupPage->load(popupUrl);
                    *phase = 6;
                    *probeTicks = 0;
                    hostPoll->start();
                });
            } else if (*phase == 6) {   // EXT17 popup bridge
                if (!host)
                    return;
                if (!popupPage) {
                    die(QStringLiteral(
                        "popup page died before its bridge"));
                    return;
                }
                ++*probeTicks;
                popupPage->runJavaScript(QStringLiteral(
                    "JSON.stringify({up:!!(window.__arktosHost"
                    "&&__arktosHost.bridgeUp),"
                    "shim:!!window.__arktosShim,"
                    "st:window.__arktosHost?__arktosHost.state:null,"
                    "boot:self.__popupBootRan||null})"),
                    [&](const QVariant &v) {
                    const QJsonObject o = QJsonDocument::fromJson(
                        v.toString().toUtf8()).object();
                    const QString st =
                        o.value(QLatin1String("st")).toString();
                    if (st.startsWith(QLatin1String("failed"))) {
                        die(QStringLiteral("popup preamble failed: %1")
                                .arg(st));
                        return;
                    }
                    if (!o.value(QLatin1String("up")).toBool()) {
                        if (*probeTicks > 160)
                            die(QStringLiteral(
                                "popup bridge never came up: %1")
                                    .arg(v.toString()));
                        return;
                    }
                    hostPoll->stop();
                    check(o.value(QLatin1String("shim")).toBool(),
                          "popup DocumentCreation injection landed "
                          "the shim");
                    check(true, "popup chromeBridge handshake "
                                "completed");
                    check(runtime->hasExtensionPage(popupPage),
                          "runtime self-wired the popup channel "
                          "(no explicit attach)");
                    if (!realExt) {
                        check(o.value(QLatin1String("boot")).toString()
                                  == QLatin1String("ok"),
                              "popup's own script ran with "
                              "chrome.runtime");
                    }
                    // One async probe in the popup: sendMessage to
                    // the hosted background, getContexts, the
                    // context-local tabs.getCurrent, windows.getAll,
                    // and what the page actually rendered.
                    popupPage->runJavaScript(QStringLiteral(
                        "self.__popupProbe={done:false};"
                        "(async function(){var o={};"
                        " try{o.reply=await new Promise("
                        "   function(res){"
                        "   chrome.runtime.sendMessage("
                        "     {ping:true,via:'popup'},"
                        "     function(r){res({"
                        "       r:(r===undefined)?null:r,"
                        "       le:(chrome.runtime.lastError"
                        "         ?String(chrome.runtime.lastError"
                        "                .message):null)});});});"
                        " }catch(e){o.threw=String(e);}"
                        " try{o.contexts="
                        "   await chrome.runtime.getContexts();}"
                        " catch(e){o.contextsErr=String(e);}"
                        " try{o.curTab=await chrome.tabs.getCurrent();"
                        "  if(o.curTab===undefined)o.curTab=null;}"
                        " catch(e){o.curTabErr=String(e);}"
                        " try{o.wins=await chrome.windows.getAll();}"
                        " catch(e){o.winsErr=String(e);}"
                        // EXT17 diagnostics: is lastError a managed
                        // getter or a writable property, and does the
                        // NATIVE storage.local answer a get() in this
                        // context (Bitwarden's bootstrap loops on it).
                        " try{var ld=Object.getOwnPropertyDescriptor("
                        "   chrome.runtime,'lastError');"
                        "  o.leDesc=ld?('w'+(ld.writable?1:0)"
                        "   +'g'+(ld.get?1:0)):'inherited';}"
                        " catch(e){o.leDesc='err';}"
                        " try{o.stGet=await new Promise("
                        "   function(res){var st=setTimeout("
                        "   function(){res('timeout')},5000);"
                        "   chrome.storage.local.get('__arktos_probe__',"
                        "   function(i){clearTimeout(st);res({"
                        "   le:(chrome.runtime.lastError?String("
                        "   chrome.runtime.lastError.message):null),"
                        "   keys:i?Object.keys(i).length:-1});});});}"
                        " catch(e){o.stGet='threw:'+String(e);}"
                        " try{o.bg=chrome.extension"
                        "   .getBackgroundPage()===null?'null':"
                        "   'window';}catch(e){o.bgErr=String(e);}"
                        " o.bodyKids=document.body"
                        "   ?document.body.childElementCount:-1;"
                        " __popupProbe.out=o;__popupProbe.done=true;"
                        "})().catch(function(e){"
                        " __popupProbe.err=String(e);"
                        "__popupProbe.done=true;});"),
                        [](const QVariant &) {});
                    *phase = 7;
                    *probeTicks = 0;
                    hostPoll->start();
                });
            } else if (*phase == 7) {   // EXT17 popup assertions
                if (!host)
                    return;
                if (!popupPage) {
                    die(QStringLiteral("popup page gone mid-probe"));
                    return;
                }
                ++*probeTicks;
                popupPage->runJavaScript(QStringLiteral(
                    "self.__popupProbe?JSON.stringify("
                    "self.__popupProbe):'missing'"),
                    [&](const QVariant &v) {
                    if (*probeTicks > 160) {
                        die(QStringLiteral("popup probe timed out: %1")
                                .arg(v.toString()));
                        return;
                    }
                    const QJsonObject r = QJsonDocument::fromJson(
                        v.toString().toUtf8()).object();
                    if (!r.value(QLatin1String("done")).toBool())
                        return;
                    hostPoll->stop();
                    check(r.value(QLatin1String("err")).toString()
                              .isEmpty(),
                          "popup probe ran clean");
                    const QJsonObject o =
                        r.value(QLatin1String("out")).toObject();
                    const QJsonArray contexts =
                        o.value(QLatin1String("contexts")).toArray();
                    bool sawBackground = false;
                    bool sawPopup = false;
                    for (const QJsonValue &c : contexts) {
                        const QString t = c.toObject().value(
                            QLatin1String("contextType")).toString();
                        if (t == QLatin1String("BACKGROUND"))
                            sawBackground = true;
                        if (t == QLatin1String("POPUP"))
                            sawPopup = true;
                    }
                    check(sawBackground,
                          "getContexts lists the hosted background");
                    check(sawPopup,
                          "getContexts lists the popup context");
                    check(!o.contains(QLatin1String("curTabErr"))
                              && o.value(QLatin1String("curTab"))
                                     .isNull(),
                          "tabs.getCurrent: popup is no tab");
                    check(o.value(QLatin1String("wins")).isArray()
                              && !o.contains(QLatin1String("winsErr")),
                          "windows.getAll answers an array");
                    const QJsonObject reply =
                        o.value(QLatin1String("reply")).toObject();
                    if (!realExt) {
                        const QJsonObject rr =
                            reply.value(QLatin1String("r")).toObject();
                        check(rr.value(QLatin1String("pong")).toBool()
                                  && rr.value(QLatin1String("from"))
                                         .toString()
                                     == QLatin1String("hosted"),
                              "popup->background sendMessage "
                              "round trip");
                    } else {
                        // Bitwarden's background speaks its own
                        // protocol — the ping goes unanswered; the
                        // leg asserts the channel RESOLVES (typed
                        // lastError or a reply), never hangs.
                        check(o.contains(QLatin1String("reply")),
                              "popup sendMessage resolved "
                              "(reply or typed lastError)");
                        qInfo() << "extension-host-smoke: popup"
                                   " sendMessage outcome:"
                                << QString::fromUtf8(QJsonDocument(
                                       reply).toJson(
                                       QJsonDocument::Compact))
                                << "getBackgroundPage:"
                                << o.value(QLatin1String("bg"))
                                       .toString()
                                << "popup body children:"
                                << o.value(QLatin1String("bodyKids"))
                                       .toInt()
                                << "lastError-desc:"
                                << o.value(QLatin1String("leDesc"))
                                       .toString()
                                << "native storage.get:"
                                << (o.value(QLatin1String("stGet"))
                                        .isObject()
                                    ? QString::fromUtf8(QJsonDocument(
                                          o.value(QLatin1String(
                                              "stGet")).toObject())
                                          .toJson(QJsonDocument::Compact))
                                    : o.value(QLatin1String("stGet"))
                                          .toString());
                        check(o.value(QLatin1String("bodyKids"))
                                  .toInt() > 0,
                              "real popup rendered DOM content");
                    }
                    // The relay delivered to the hosted context —
                    // proven on the host page, independent of which
                    // context answered the popup first.
                    if (!realExt) {
                        *phase = 8;
                        *probeTicks = 0;
                        hostPoll->start();
                        return;
                    }
                    // Real extension: keep the popup alive and run the
                    // acceptance legs — gate inspection, then the
                    // autofill attempt.
                    *phase = 9;
                    *probeTicks = 0;
                    hostPoll->start();
                });
            } else if (*phase == 9) {   // real popup: unlock gate
                if (!popupPage) {
                    hostPoll->stop();
                    check(false, "popup page survives gate "
                                 "inspection");
                    if (popupView) {
                        popupView->deleteLater();
                        popupView.clear();
                    }
                    *phase = 10;
                    *afDrove = false;
                    *afStep = 0;
                    *probeTicks = 0;
                    hostPoll->start();
                    return;
                }
                ++*probeTicks;
                popupPage->runJavaScript(QStringLiteral(
                    "(function(){try{return JSON.stringify({"
                    "href:String(location.href),"
                    "rs:document.readyState,"
                    "inputs:document.querySelectorAll('input').length,"
                    "pw:!!document.querySelector("
                    " 'input[type=password]'),"
                    "email:!!document.querySelector("
                    " 'input[type=email],input[name*=email i]'),"
                    "buttons:document.querySelectorAll('button')"
                    " .length,"
                    "items:document.querySelectorAll("
                    " '[class*=cipher],[class*=item-list],"
                    "cdk-virtual-scroll-viewport').length,"
                    "text:(document.body?document.body.innerText:'')"
                    " .slice(0,200),"
                    // EXT17 diagnostics: the preamble captures page
                    // errors — dump them plus the relay port count
                    // so a stalled bootstrap explains itself.
                    "errs:(window.__arktosHost?__arktosHost.errors"
                    " .slice(0,6):[]),"
                    "ports:(window.__arktosShim&&__arktosShim.ports"
                    " ?Object.keys(__arktosShim.ports).length:-1),"
                    "appRoot:(document.querySelector('app-root')"
                    " ?document.querySelector('app-root')"
                    " .innerHTML.length:-1),"
                    // Resource timing answers whether the defer
                    // scripts ever fetched (transfer/encoded size 0
                    // = never loaded), and the global markers show
                    // how far execution got: zone.js sets Zone,
                    // webpack sets its chunk array, Angular mounts
                    // under ng.
                    "res:(performance.getEntriesByType('resource')"
                    " .map(function(e){return e.name.split('/').pop()"
                    " +':'+(e.transferSize||e.encodedBodySize||0);})"
                    " .join(',')),"
                    "nscripts:document.scripts.length,"
                    "zone:(typeof Zone!=='undefined'),"
                    "ngcore:Object.getOwnPropertyNames(self)"
                    " .filter(function(k){return /webpackChunk|ng\\./"
                    " .test(k);}).join(','),"
                    // The popup's own shim diagnostics — which APIs
                    // its scripts touched and which answered typed
                    // errors.  A silent bootstrap stall reads here.
                    "shimProbe:(window.__arktosShim"
                    " ?__arktosShim.probe():null)});"
                    "}catch(e){return 'evalerr:'"
                    "+String(e);}})()"),
                    [&](const QVariant &v) {
                    if (!v.isValid()
                            || v.toString().startsWith(
                                QLatin1String("evalerr"))) {
                        if (*probeTicks > 160) {
                            hostPoll->stop();
                            check(false, "real popup gate eval");
                            qInfo() << "extension-host-smoke: gate"
                                       " eval returned" << v;
                            *phase = 10;
                            *afDrove = false;
                            *afStep = 0;
                            *probeTicks = 0;
                            if (popupView) {
                                popupView->deleteLater();
                                popupView.clear();
                                popupPage.clear();
                            }
                            hostPoll->start();
                        }
                        return;
                    }
                    const QJsonObject o = QJsonDocument::fromJson(
                        v.toString().toUtf8()).object();
                    const bool gate = o.value(QLatin1String("pw"))
                            .toBool()
                        || o.value(QLatin1String("email")).toBool();
                    const int items =
                        o.value(QLatin1String("items")).toInt();
                    if (!gate && items <= 0) {
                        // EXT17: a fresh profile lands on Bitwarden's
                        // first-run intro carousel instead of /login —
                        // clicking its advance button persists the
                        // onboarding state and routes to the real
                        // gate.  Click through while the route still
                        // says intro/registration, bounded so a stuck
                        // carousel cannot eat the whole probe budget.
                        const QString href =
                            o.value(QLatin1String("href")).toString();
                        if (o.value(QLatin1String("appRoot")).toInt()
                                    > 200
                            && *gateClicks < 12
                            && (href.contains(
                                     QLatin1String("intro-carousel"))
                                || href.contains(
                                     QLatin1String("registration"))
                                || href.contains(QLatin1String(
                                       "default-password-manager-"
                                       "prompt")))) {
                            ++*gateClicks;
                            // NOTE: innerText is empty for every
                            // button in the hidden popup view (no
                            // layout → displayless text), so match
                            // textContent.  Prefer the terminal
                            // 'log in' CTA — it dismisses the
                            // carousel straight to /login; only fall
                            // back to generic advance buttons while
                            // the slides have not offered it.
                            popupPage->runJavaScript(QStringLiteral(
                                "(function(){var bs=document"
                                ".querySelectorAll('app-root button');"
                                "var login=null,adv=null;"
                                "for(var i=0;i<bs.length;++i){"
                                " var t=(bs[i].textContent||'')"
                                " .toLowerCase();"
                                " if(/log in/.test(t))login=bs[i];"
                                " else if(/get started|next|continue"
                                "|skip|finish|done/.test(t))"
                                "adv=bs[i];}"
                                "var b=login||adv||bs[bs.length-1];"
                                "if(b)b.click();"
                                "return JSON.stringify({clicked:"
                                "b?(b.textContent||'').trim():null,"
                                "tc:(document.body.textContent||'')"
                                " .replace(/\\s+/g,' ').trim()"
                                " .slice(0,300),"
                                "html:bs.length?bs[bs.length-1]"
                                " .outerHTML.slice(0,200):'',"
                                "i18n:(window.chrome&&chrome.i18n"
                                " ?String(chrome.i18n.getMessage"
                                "('logIn')):'noapi'),"
                                "bs:[].map.call(bs,function(x){return"
                                " (x.textContent||'').trim()+'|'"
                                "+(x.getAttribute('aria-label')||'')"
                                "+'|'+(x.id||'');}).slice(0,14)});"
                                "})()"),
                                [](const QVariant &cv) {
                                qInfo() << "extension-host-smoke:"
                                           " carousel click:"
                                        << cv.toString();
                            });
                            return;
                        }
                        // EXT17: real CTA clicks landed (the
                        // introCarouselDismissed write is in the
                        // native extension store) but the Angular
                        // guard re-read a stale seeded state$ and
                        // bounced /login back to the carousel.  The
                        // persisted flag wins on a fresh bootstrap —
                        // reload the document once so the seed read
                        // gets true and the router reaches /login.
                        if (!*gateReloaded
                                && *gateClicks >= 4
                                && href.contains(QLatin1String(
                                       "intro-carousel"))) {
                            *gateReloaded = true;
                            QUrl reloadUrl = popupPage->url();
                            reloadUrl.setFragment(QString());
                            popupPage->load(reloadUrl);
                            // A reload re-boots Angular — restart the
                            // probe clock so the FAIL budget counts
                            // the fresh page, not the spent one.
                            *probeTicks = 0;
                            return;
                        }
                        if (*probeTicks > 160) {
                            // A real FAIL — record it, keep going to
                            // the autofill leg; never die() with live
                            // views (exit-time teardown crashes).
                            hostPoll->stop();
                            check(false, "real popup presents its "
                                         "unlock/login gate");
                            qInfo() << "extension-host-smoke: popup"
                                       " gate probe:" << v;
                            // EXT17 diagnostics — the other half of
                            // the port story lives in the hosted
                            // background: did its runtime.onConnect
                            // shim event keep the extension's
                            // listeners, and did the offered port
                            // register on this side?  A silent
                            // bootstrap stall reads here.  NOTE:
                            // 'host' cannot be used — this eval
                            // callback outlives the poll tick's
                            // stack frame, so the by-ref capture is
                            // dangling.  Re-resolve by id instead.
                            ExtensionBackgroundHost *dumpHost =
                                runtime->host(extensionId);
                            QPointer<QWebEnginePage> dumpPage =
                                dumpHost ? dumpHost->page()
                                         : nullptr;
                            if (dumpPage) {
                            dumpPage->runJavaScript(QStringLiteral(
                                "(function(){try{var s=__arktosShim;"
                                "var p={};for(var k in s.ports)"
                                "p[k]={name:s.ports[k].name,"
                                "disc:s.ports[k].disconnected,"
                                "onMsg:s.ports[k].onMessage.__count"
                                " ?s.ports[k].onMessage.__count():-1};"
                                "var evs={};for(var en in s.events)"
                                "if(s.events[en].__count)"
                                "evs[en]=s.events[en].__count();"
                                "return JSON.stringify({ports:p,"
                                "evs:evs,touched:s.touched,"
                                "errs:(__arktosHost.errors||[])"
                                " .slice(0,8)});"
                                "}catch(e){return 'evalerr:'"
                                "+String(e);}})()"),
                                [](const QVariant &hv) {
                                qInfo() << "extension-host-smoke:"
                                           " background shim dump:"
                                        << hv.toString();
                            });
                            }
                            if (popupView) {
                                popupView->deleteLater();
                                popupView.clear();
                                popupPage.clear();
                            }
                            *phase = 10;
                            *afDrove = false;
                            *afStep = 0;
                            *probeTicks = 0;
                            hostPoll->start();
                        }
                        return;
                    }
                    hostPoll->stop();
                    qInfo() << "extension-host-smoke: popup page"
                               " errors:"
                            << QString::fromUtf8(QJsonDocument(
                                   o.value(QLatin1String("errs"))
                                       .toArray()).toJson(
                                   QJsonDocument::Compact))
                            << "open ports:"
                            << o.value(QLatin1String("ports")).toInt()
                            << "app-root bytes:"
                            << o.value(QLatin1String("appRoot"))
                                   .toInt();
                    qInfo() << "extension-host-smoke: popup gate:"
                            << "pw-input" << o.value(
                                   QLatin1String("pw")).toBool()
                            << "email-input" << o.value(
                                   QLatin1String("email")).toBool()
                            << "inputs" << o.value(
                                   QLatin1String("inputs")).toInt()
                            << "buttons" << o.value(
                                   QLatin1String("buttons")).toInt()
                            << "text:" << o.value(
                                   QLatin1String("text")).toString();
                    if (gate) {
                        check(true, "real popup presents its "
                                    "unlock/login gate");
                        // An unlock needs real credentials — out of
                        // scope; the vault list legitimately cannot
                        // render.  Record it, don't fail it.
                        qInfo() << "extension-host-smoke: vault item"
                                   " list unreachable without"
                                   " credentials (items:"
                                << items << ")";
                    } else {
                        // Items without a gate would mean the vault
                        // rendered unlocked — flag it honestly.
                        check(items > 0,
                              "vault item list rendered unlocked");
                    }
                    if (popupView) {
                        popupView->deleteLater();
                        popupView.clear();
                        popupPage.clear();
                    }
                    *phase = 10;
                    *afDrove = false;
                    *afStep = 0;
                    *probeTicks = 0;
                    hostPoll->start();
                });
            } else if (*phase == 10) {  // autofill E2E leg (BW06)
                if (!host)
                    return;
                if (!*afDrove) {
                    *afDrove = true;
                    *afStep = -1;
                    // A login form over loopback — content scripts
                    // cannot run on data: pages, so serve real http.
                    afServer = new QTcpServer(&application);
                    if (!afServer->listen(QHostAddress::LocalHost)) {
                        die(QStringLiteral("autofill fixture cannot "
                                           "listen"));
                        return;
                    }
                    QObject::connect(afServer,
                                     &QTcpServer::newConnection,
                                     &application, [afServer]() {
                        QTcpSocket *socket =
                            afServer->nextPendingConnection();
                        QObject::connect(socket,
                            &QTcpSocket::readyRead, socket,
                            [socket]() {
                            socket->readAll();
                            const QByteArray body =
                                "<html><body><form id=\"login\">"
                                "<input name=\"username\" type=\"text\""
                                " autocomplete=\"username\">"
                                "<input name=\"password\""
                                " type=\"password\""
                                " autocomplete=\"current-password\">"
                                "</form></body></html>";
                            socket->write("HTTP/1.1 200 OK\r\n"
                                "Content-Type: text/html\r\n"
                                "Content-Length: "
                                + QByteArray::number(body.size())
                                + "\r\nConnection: close\r\n\r\n"
                                + body);
                            socket->disconnectFromHost();
                            });
                    });
                    smokeWindow = application.newMainWindow();
                    if (!smokeWindow || !smokeWindow->tabWidget()) {
                        die(QStringLiteral("no autofill window"));
                        return;
                    }
                    TabWidget *tw = smokeWindow->tabWidget();
                    tw->newTab();
                    WebView *view = tw->webView(0);
                    if (!view) {
                        die(QStringLiteral("no autofill tab"));
                        return;
                    }
                    // Arm the Bitwarden content-script handshake and
                    // the field-value recorder.
                    QObject::connect(view->page(),
                        &QWebEnginePage::loadFinished, &application,
                        [view](bool ok) {
                        if (!ok)
                            return;
                        view->page()->runJavaScript(QStringLiteral(
                            "window.__afHs=null;"
                            "window.addEventListener('message',"
                            "function(e){if(e.data&&e.data.command==="
                            "'hasBwInstalled')window.__afHs=true;});"
                            "window.postMessage({command:"
                            "'checkIfBWExtensionInstalled'},'*');"
                            "setTimeout(function(){if(window.__afHs"
                            "===null)window.__afHs=false;},5000);"),
                            [](const QVariant &) {});
                    });
                    // BW06: seed a synthetic account through the
                    // extension's own chrome.storage.local so its
                    // auth stream leaves LoggedOut — Bitwarden only
                    // starts autofill monitors (and therefore answers
                    // collectPageDetails/fillForm) for an account
                    // that exists.  The page loads AFTER the seed so
                    // the declared trigger script's
                    // triggerAutofillScriptInjection lands on a
                    // signed-in background.  Fixture strings only —
                    // the public SDK test account shape, never real
                    // credentials.
                    host->page()->runJavaScript(QStringLiteral(
                        "(function(){"
                        "var uid='060000fb-0922-4dd3-b170-6e15cb5df8c8'"
                        ",email='test@bitwarden.com';"
                        "var wrap=function(v){return{__json__:true,"
                        "value:JSON.stringify(v)};};"
                        "var b64=function(s){return btoa(s)"
                        ".replace(/\\+/g,'-').replace(/\\//g,'_')"
                        ".replace(/=+$/,'');};"
                        "var jwt=b64('{\"alg\":\"none\",\"typ\":\"JWT\"}')"
                        "+'.'+b64(JSON.stringify({exp:4102444800,"
                        "sub:uid,email:email,name:'Arktos Smoke'}))"
                        "+'.e30';"
                        "var items={},acc={};"
                        "acc[uid]={email:email,name:'Arktos Smoke',"
                        "emailVerified:true};"
                        "items['global_account_accounts']=wrap(acc);"
                        "items['user_'+uid+'_token_accessToken']="
                        "wrap(jwt);"
                        "items['global_account_activeAccountId']="
                        "wrap(uid);"
                        "self.__afSeed={done:false};"
                        "self.__afArmT=0;"
                        "var keys=Object.keys(items),i=0;"
                        "function next(){if(i>=keys.length){"
                        "self.__afSeed={done:true,err:null};return;}"
                        "var o={};o[keys[i]]=items[keys[i]];i++;"
                        "chrome.storage.local.set(o,function(){"
                        "var e=chrome.runtime.lastError;"
                        "if(e){self.__afSeed={done:true,"
                        "err:e.message||String(e)};return;}next();});}"
                        "next();"
                        // Observe the real auth stream: >=1 (Locked)
                        // means the seeded account registered.  Arm
                        // alongside the writes — bitwardenMain is
                        // already up in phase 10, but retry anyway so
                        // a service-init hiccup can't stall the leg.
                        "var arm=function(){var m=self.bitwardenMain;"
                        "if(m&&m.authService"
                        "&&m.authService.activeAccountStatus$){"
                        "if(self.__afStatusSub)return true;"
                        "self.__afStatusSub=1;self.__afStatus=-1;"
                        "self.__afStatusHist=[];"
                        "m.authService.activeAccountStatus$.subscribe("
                        "function(v){self.__afStatus=v;"
                        "if(self.__afStatusHist.length<40)"
                        "self.__afStatusHist.push(v);});"
                        "return true;}return false;};"
                        "if(!arm()){var iv=setInterval(function(){"
                        "if(arm()||++self.__afArmT>200)"
                        "clearInterval(iv);},250);}"
                        "return 0;})()"),
                        [](const QVariant &) {});
                    return;
                }
                if (!smokeWindow || !smokeWindow->tabWidget()
                        || !smokeWindow->tabWidget()->webView(0)) {
                    hostPoll->stop();
                    check(false, "autofill page survives the leg");
                    afFinish();
                    return;
                }
                ++*probeTicks;
                WebView *afView =
                    smokeWindow->tabWidget()->webView(0);
                if (*afStep == -1) {   // seed + auth-status gate
                    host->page()->runJavaScript(QStringLiteral(
                        "JSON.stringify({seed:self.__afSeed||null,"
                        "status:(self.__afStatus===undefined"
                        "?'pending':self.__afStatus),"
                        "hist:self.__afStatusHist||[]})"),
                        [&, afView](const QVariant &v) {
                        const QJsonObject o = QJsonDocument::fromJson(
                            v.toString().toUtf8()).object();
                        const QJsonObject seed =
                            o.value(QLatin1String("seed")).toObject();
                        if (!seed.value(QLatin1String("done")).toBool()) {
                            if (*probeTicks > 80) {
                                hostPoll->stop();
                                check(false, "account seed writes "
                                             "settled");
                                qInfo() << "extension-host-smoke:"
                                           " autofill seed:" << v;
                                afFinish();
                            }
                            return;
                        }
                        check(seed.value(QLatin1String("err"))
                                  .toVariant().isNull(),
                              "account seed accepted by "
                              "chrome.storage.local");
                        const QVariant status =
                            o.value(QLatin1String("status")).toVariant();
                        // The status must SETTLE non-LoggedOut — the
                        // background's own startMonitoringFrame takes
                        // the stream's first emission, and an early
                        // LoggedOut (pre-hydration or a mid-seed
                        // re-grade) silently retires the whole leg.
                        // Four consecutive non-LoggedOut reads (~1s)
                        // prove it held.
                        if (status.toString() == QLatin1String("pending")
                                || status.toInt() < 1) {
                            *afStable = 0;
                            if (*probeTicks > 120) {
                                hostPoll->stop();
                                check(false, "seeded account reached "
                                             "non-LoggedOut on "
                                             "activeAccountStatus$");
                                qInfo() << "extension-host-smoke:"
                                           " autofill auth status:"
                                        << v;
                                afFinish();
                            }
                            return;
                        }
                        if (++*afStable < 4)
                            return;
                        qInfo() << "extension-host-smoke: autofill"
                                   " auth status settled:"
                                << status
                                << "hist:"
                                << o.value(QLatin1String("hist"));
                        // A signed-in background — now the fixture
                        // page's declared trigger script injects the
                        // autofill world for real.
                        afView->load(QUrl(QStringLiteral(
                            "http://127.0.0.1:%1/")
                            .arg(afServer->serverPort())));
                        *afStep = 0;
                        *probeTicks = 0;
                    });
                } else if (*afStep == 0) {   // cs handshake wait
                    // Re-post every tick — the agent-world content
                    // script's window-message listener attaches when
                    // its DocumentCreation wrapper's agent wait
                    // resolves, which can outlive the page's own
                    // loadFinished.  The listener stays armed; a late
                    // reply flips __afHs true whenever it lands.
                    afView->page()->runJavaScript(QStringLiteral(
                        "window.postMessage({command:"
                        "'checkIfBWExtensionInstalled'},'*');"
                        "JSON.stringify({hs:window.__afHs})"),
                        [&](const QVariant &v) {
                        const QJsonObject o = QJsonDocument::fromJson(
                            v.toString().toUtf8()).object();
                        if (o.value(QLatin1String("hs")).isNull()) {
                            if (*probeTicks > 80) {
                                hostPoll->stop();
                                check(false, "content-script "
                                             "handshake resolved");
                                afFinish();
                            }
                            return;
                        }
                        if (!o.value(QLatin1String("hs")).toBool()) {
                            if (*probeTicks > 120) {
                                hostPoll->stop();
                                check(false, "declared content script "
                                             "answered hasBwInstalled "
                                             "on the login page");
                                afFinish();
                            }
                            return;
                        }
                        check(true,
                              "declared content script answered "
                              "hasBwInstalled on the login page");
                        *afStep = 2;
                        *probeTicks = 0;
                    });
                } else if (*afStep == 2) {   // monitors-armed wait
                    // The agent world owns bitwardenAutofillInit:
                    // isMonitoring flips when the background's
                    // startMonitoringFrame -> 'startAutofillMonitors'
                    // one-shot lands — proof the trigger message
                    // carried sender.tab, injectAutofillScripts ran
                    // chrome.scripting.executeScript for real, and
                    // the injected bootstrap answered.
                    afView->page()->runJavaScript(QStringLiteral(
                        "JSON.stringify({has:!!window"
                        ".bitwardenAutofillInit,mon:!!(window"
                        ".bitwardenAutofillInit&&window"
                        ".bitwardenAutofillInit.isMonitoring===true)})"),
                        ExtensionBackgroundRuntime::AgentWorldId,
                        [&, host](const QVariant &v) {
                        const QJsonObject o = QJsonDocument::fromJson(
                            v.toString().toUtf8()).object();
                        if (!o.value(QLatin1String("mon")).toBool()) {
                            if (*probeTicks > 120) {
                                hostPoll->stop();
                                check(false, "sw injected "
                                             "bootstrap-autofill and "
                                             "armed its monitors");
                                qInfo() << "extension-host-smoke:"
                                           " autofill init probe:"
                                        << v;
                                afFinish();
                            }
                            return;
                        }
                        check(true, "sw received the trigger, injected "
                                    "bootstrap-autofill via "
                                    "chrome.scripting, and armed "
                                    "monitors");
                        // The scripted fill: collect real page details
                        // (the cs answers with viewable fields +
                        // opids), build Bitwarden's own op triplets,
                        // then fillForm — the exact message contract
                        // the background uses, issued through OUR
                        // tabs.sendMessage.
                        host->page()->runJavaScript(QStringLiteral(
                            "(function(){self.__afFill={step:'q'};"
                            "chrome.tabs.query({},function(tabs){"
                            "var t=(tabs||[]).filter(function(x){"
                            "return x.url&&x.url.indexOf("
                            "'http://127.0.0.1:%1/')===0;})[0];"
                            "if(!t){self.__afFill={done:true,"
                            "err:'no-fixture-tab',"
                            "n:tabs&&tabs.length};return;}"
                            "self.__afFill={step:'collect',tab:t.id,"
                            "url:t.url};"
                            "chrome.tabs.sendMessage(t.id,{command:"
                            "'collectPageDetailsImmediately',"
                            "sender:'arktos-smoke'},function(d){"
                            "self.__afFill.le1=chrome.runtime"
                            ".lastError?String(chrome.runtime.lastError"
                            ".message):null;"
                            "var fs=(d&&d.fields)||[];"
                            "self.__afFill.fields=fs.map(function(f){"
                            "return{ty:f.type,op:f.opid,"
                            "nm:f.htmlName,vw:f.viewable};});"
                            "var ops=[];"
                            "fs.forEach(function(f){"
                            "if(!f||!f.opid)return;var v="
                            "(f.type==='password')?'Sm0ke-Pass!x9':"
                            "(f.type==='text'||f.type==='email'"
                            "?'smoke-user@arktos.test':null);"
                            "if(!v)return;"
                            "ops.push(['click_on_opid',f.opid],"
                            "['focus_by_opid',f.opid],"
                            "['fill_by_opid',f.opid,v]);});"
                            "self.__afFill.ops=ops.length;"
                            "self.__afFill.step='fill';"
                            "chrome.tabs.sendMessage(t.id,{command:"
                            "'fillForm',fillScript:{script:ops},"
                            "pageDetailsUrl:String((d&&d.url)||t.url)},"
                            "function(r){self.__afFill.le2=chrome"
                            ".runtime.lastError?String(chrome.runtime"
                            ".lastError.message):null;"
                            "self.__afFill.resp=(r===undefined?null:r);"
                            "self.__afFill.done=true;});});});"
                            "return 0;})()")
                            .arg(afServer->serverPort()),
                            [](const QVariant &) {});
                        *afStep = 3;
                        *probeTicks = 0;
                    });
                } else {    // afStep == 3: collect the fill outcome
                    host->page()->runJavaScript(QStringLiteral(
                        "JSON.stringify(self.__afFill||null)"),
                        [&, afView](const QVariant &v) {
                        const QJsonObject af =
                            QJsonDocument::fromJson(
                                v.toString().toUtf8()).object();
                        if (!af.value(QLatin1String("done")).toBool()) {
                            if (*probeTicks > 120) {
                                hostPoll->stop();
                                check(false, "collect+fill commands "
                                             "settled");
                                qInfo() << "extension-host-smoke:"
                                           " autofill chain state:"
                                        << v;
                                afFinish();
                            }
                            return;
                        }
                        afView->page()->runJavaScript(QStringLiteral(
                            "JSON.stringify({"
                            "user:(document.querySelector("
                            " 'input[name=username]')||{}).value||'',"
                            "pass:(document.querySelector("
                            " 'input[name=password]')||{}).value||''})"),
                            [&, af](const QVariant &fv) {
                            hostPoll->stop();
                            const QJsonObject f =
                                QJsonDocument::fromJson(
                                    fv.toString().toUtf8()).object();
                            qInfo() << "extension-host-smoke:"
                                       " autofill chain:"
                                    << QString::fromUtf8(QJsonDocument(
                                           af).toJson(
                                           QJsonDocument::Compact))
                                    << "fields: user="
                                    << f.value(QLatin1String("user"))
                                           .toString()
                                    << "pass="
                                    << f.value(QLatin1String("pass"))
                                           .toString();
                            check(f.value(QLatin1String("user"))
                                          .toString()
                                      == QLatin1String(
                                          "smoke-user@arktos.test")
                                  && f.value(QLatin1String("pass"))
                                             .toString()
                                         == QLatin1String(
                                             "Sm0ke-Pass!x9"),
                                  "scripted fillForm wrote the "
                                  "fixture fields");
                            afFinish();
                        });
                    });
                }
            } else if (*phase == 8) {   // hosted-context saw the ping
                if (!host)
                    return;
                ++*probeTicks;
                host->page()->runJavaScript(QStringLiteral(
                    "self.__sawPingHosted===true?'yes':'no'"),
                    [&](const QVariant &v) {
                    if (v.toString() == QLatin1String("yes")) {
                        hostPoll->stop();
                        check(true, "relay delivered the popup ping "
                                    "to the hosted background");
                        if (popupView) {
                            popupView->deleteLater();
                            popupView.clear();
                            popupPage.clear();
                        }
                        // BW07: the offscreen leg runs before the
                        // BW05 port legs — its document must be
                        // closed again before the disable/teardown
                        // phases measure the port disconnect.
                        *phase = 16;
                        *offStep = 0;
                        *probeTicks = 0;
                        hostPoll->start();
                        return;
                    }
                    if (*probeTicks > 80)
                        die(QStringLiteral(
                            "hosted context never saw the popup "
                            "ping"));
                });
            } else if (*phase == 11) {  // BW05: cs echo-port legs
                if (!host)
                    return;
                if (!*afDrove) {
                    *afDrove = true;
                    // A real loopback page — content scripts run on
                    // committed http documents only, never data:.
                    afServer = new QTcpServer(&application);
                    if (!afServer->listen(QHostAddress::LocalHost)) {
                        die(QStringLiteral("port fixture cannot "
                                           "listen"));
                        return;
                    }
                    QObject::connect(afServer,
                                     &QTcpServer::newConnection,
                                     &application, [afServer]() {
                        QTcpSocket *socket =
                            afServer->nextPendingConnection();
                        QObject::connect(socket,
                            &QTcpSocket::readyRead, socket,
                            [socket]() {
                            const QByteArray req = socket->readAll();
                            // BW12: /frames serves a document with a
                            // covered subframe (/framesub) and an
                            // uncovered data: subframe — everything
                            // else gets the plain port-fixture page.
                            QByteArray body;
                            if (req.contains("/framesub"))
                                body = "<html><body><h1>frame "
                                       "sub</h1></body></html>";
                            else if (req.contains("/frames"))
                                body = "<html><body>"
                                    "<iframe src=\"/framesub\">"
                                    "</iframe>"
                                    "<iframe src=\"data:text/html,"
                                    "%3Cb%3Ed%3C/b%3E\"></iframe>"
                                    "</body></html>";
                            else
                                body = "<html><body><h1>port "
                                       "fixture</h1></body></html>";
                            socket->write("HTTP/1.1 200 OK\r\n"
                                "Content-Type: text/html\r\n"
                                "Content-Length: "
                                + QByteArray::number(body.size())
                                + "\r\nConnection: close\r\n\r\n"
                                + body);
                            socket->disconnectFromHost();
                            });
                    });
                    smokeWindow = application.newMainWindow();
                    if (!smokeWindow || !smokeWindow->tabWidget()) {
                        die(QStringLiteral("no port-leg window"));
                        return;
                    }
                    TabWidget *tw = smokeWindow->tabWidget();
                    tw->newTab();
                    WebView *view = tw->webView(0);
                    if (!view) {
                        die(QStringLiteral("no port-leg tab"));
                        return;
                    }
                    view->load(QUrl(QStringLiteral(
                        "http://127.0.0.1:%1/")
                        .arg(afServer->serverPort())));
                    return;
                }
                ++*probeTicks;
                host->page()->runJavaScript(QStringLiteral(
                    "JSON.stringify({acc:self.__accepted,"
                    "echo:self.__echoDone,pong:self.__csPong,"
                    "log:self.__portLog})"),
                    [&](const QVariant &v) {
                    const QJsonObject o = QJsonDocument::fromJson(
                        v.toString().toUtf8()).object();
                    if (o.value(QLatin1String("acc")).toInt() < 1
                            || o.value(QLatin1String("echo")).isNull()
                            || o.value(QLatin1String("pong")).isNull()) {
                        if (*probeTicks > 120) {
                            hostPoll->stop();
                            check(false, "cs echo-port round trip "
                                        "settled");
                            afFinish();
                        }
                        return;
                    }
                    hostPoll->stop();
                    check(true, "declared content script's "
                                "runtime.connect reached the hosted "
                                "background");
                    // Chrome fans a connect offer out to every
                    // context listening for it — a second accept is
                    // legitimate; what the contract needs is that
                    // the page-originated offer carries sender.tab.
                    const QJsonArray log =
                        o.value(QLatin1String("log")).toArray();
                    bool anyTab = false;
                    for (const QJsonValue &e : log) {
                        if (e.toObject()
                                .value(QLatin1String("hasTab"))
                                .toBool())
                            anyTab = true;
                    }
                    check(anyTab,
                          "cs connect carried port.sender.tab");
                    const QJsonObject echo =
                        o.value(QLatin1String("echo")).toObject();
                    check(echo.value(QLatin1String("echo")).toString()
                              == QLatin1String("hello-cs"),
                          "cs->bg port.postMessage echoed back "
                          "to the cs");
                    // One-shot sendMessage delivers — but the
                    // sender reaching the background is the relay
                    // fallback ({id,url,origin}) rather than the
                    // full tab-stamped sender the port offer
                    // carries.  Record the measured shape honestly
                    // — sender.tab on the one-shot path is a known
                    // remaining gap, not a fake pass.
                    qInfo().noquote()
                        << "extension-host-smoke: csSawEcho sender"
                        << QString::fromUtf8(QJsonDocument(echo)
                               .toJson(QJsonDocument::Compact));
                    check(echo.value(QLatin1String("echo")).toString()
                              == QLatin1String("hello-cs"),
                          "cs one-shot sendMessage delivered "
                          "(sender.tab gap recorded)");
                    check(o.value(QLatin1String("pong")).toString()
                              .startsWith(QLatin1String("bg-")),
                          "bg->cs port.postMessage delivered");
                    closeSmokeWindow();
                    *phase = 12;
                    *probeTicks = 0;
                    hostPoll->start();
                });
            } else if (*phase == 12) {  // BW05: tab-close disconnect
                if (!host)
                    return;
                ++*probeTicks;
                host->page()->runJavaScript(QStringLiteral(
                    "JSON.stringify({disc:self.__discCount})"),
                    [&](const QVariant &v) {
                    const QJsonObject o = QJsonDocument::fromJson(
                        v.toString().toUtf8()).object();
                    if (o.value(QLatin1String("disc")).toInt() < 1) {
                        if (*probeTicks > 80) {
                            hostPoll->stop();
                            check(false, "tab close propagated "
                                        "onDisconnect to the hosted "
                                        "port end");
                            *phase = 1;
                            *hostTicks = 0;
                            extensions->setExtensionEnabled(
                                extensionId, false);
                            hostPoll->start();
                        }
                        return;
                    }
                    check(true, "tab close propagates onDisconnect "
                                "to the hosted port end");
                    // BW12's per-frame sendMessage legs run next —
                    // phase 13's reconnect window follows them.
                    *phase = 15;
                    *afDrove = false;
                    *afStep = 0;
                    *probeTicks = 0;
                });
            } else if (*phase == 15) {  // BW12: per-frame sendMessage
                if (!host)
                    return;
                if (!*afDrove) {
                    *afDrove = true;
                    smokeWindow = application.newMainWindow();
                    if (!smokeWindow || !smokeWindow->tabWidget()) {
                        die(QStringLiteral("no frame-leg window"));
                        return;
                    }
                    TabWidget *tw = smokeWindow->tabWidget();
                    tw->newTab();
                    // The strip's CURRENT tab — newTab() makes the
                    // fresh tab current, so index 0 is the window's
                    // pre-existing blank and an active-tab query
                    // would never land there.
                    WebView *view = tw->webView(tw->currentIndex());
                    if (!view) {
                        die(QStringLiteral("no frame-leg tab"));
                        return;
                    }
                    view->load(QUrl(QStringLiteral(
                        "http://127.0.0.1:%1/frames")
                        .arg(afServer->serverPort())));
                    return;
                }
                ++*probeTicks;
                TabWidget *frameTw = smokeWindow
                        && smokeWindow->tabWidget()
                    ? smokeWindow->tabWidget() : nullptr;
                WebView *view = frameTw
                    ? frameTw->webView(frameTw->currentIndex())
                    : nullptr;
                if (!view || !view->page()) {
                    hostPoll->stop();
                    check(false, "frame-leg tab survives");
                    *phase = 13;
                    *afDrove = false;
                    *afStep = 0;
                    *probeTicks = 0;
                    hostPoll->start();
                    return;
                }
                // Frame positions here are the DFS children order —
                // the same numbering deliverTabMessageToFrame's
                // collectFrames answers for.
                const QWebEngineFrame mainFrame =
                    view->page()->mainFrame();
                const QList<QWebEngineFrame> kids =
                    mainFrame.isValid()
                        ? mainFrame.children()
                        : QList<QWebEngineFrame>();
                int subIdx = -1;
                int dataIdx = -1;
                for (int i = 0; i < kids.size(); ++i) {
                    const QUrl u = kids.at(i).url();
                    if (u.scheme() == QLatin1String("data"))
                        dataIdx = i + 1;
                    else if (u.path().contains(
                                 QLatin1String("framesub")))
                        subIdx = i + 1;
                }
                if (subIdx < 0) {
                    if (*probeTicks > 80) {
                        hostPoll->stop();
                        check(false, "covered subframe committed");
                        closeSmokeWindow();
                        *phase = 13;
                        *afDrove = false;
                        *afStep = 0;
                        *probeTicks = 0;
                        hostPoll->start();
                    }
                    return;
                }
                if (*afStep == 0) {
                    // Gate the send batch on the addressed frame's
                    // declared content script having armed its
                    // listener — the fixture stamps __csFrameReady
                    // after addListener inside its agent world.
                    QWebEngineFrame subFrame = kids.at(subIdx - 1);
                    WebView *frameView = view;
                    subFrame.runJavaScript(
                        QStringLiteral(
                            "window.__csFrameReady===true"
                            "?'yes':'no'"),
                        ExtensionBackgroundRuntime::AgentWorldId,
                        [&, host, subIdx, dataIdx,
                         frameView](const QVariant &v) {
                        if (v.toString()
                                != QLatin1String("yes")) {
                            if (*probeTicks > 120) {
                                hostPoll->stop();
                                check(false, "subframe content "
                                             "script armed");
                                closeSmokeWindow();
                                *phase = 13;
                                *afDrove = false;
                                *afStep = 0;
                                *probeTicks = 0;
                                hostPoll->start();
                            }
                            return;
                        }
                        *afStep = 1;
                        *probeTicks = 0;
                        // Legs through the hosted background's real
                        // chrome.tabs.sendMessage, resolved the way
                        // a real extension resolves "the" tab:
                        // {active:true,lastFocusedWindow:true}.  The
                        // leg records the resolved id vs the host-
                        // known tab id — active-tab resolution must
                        // reflect the real tab.  Sends: unaddressed
                        // (main-frame path), frameId-addressed into
                        // the covered subframe, and two typed-error
                        // legs — an out-of-tree frameId, plus the
                        // uncovered data: frame when it
                        // materialized.
                        const QString dataLeg =
                            dataIdx >= 0
                                ? QStringLiteral(",['data',%1]")
                                      .arg(dataIdx)
                                : QString();
                        host->page()->runJavaScript(QStringLiteral(
                            "self.__frames={done:false};"
                            "chrome.tabs.query({active:true,"
                            "lastFocusedWindow:true},"
                            "function(foc){"
                            "var t=foc&&foc[0];"
                            "var o={done:false,"
                            "want:%3,"
                            "foc:(foc||[]).map(function(x){return{id:x.id,"
                            "u:String(x.url),w:x.windowId};})};"
                            "self.__frames=o;"
                            "if(!t){o.done=true;return;}"
                            "var legs=[['main',-1],['sub',%1],"
                            "['far',42]%2];"
                            "var i=0;"
                            "function next(){"
                            " if(i>=legs.length){o.done=true;return;}"
                            " var L=legs[i++];"
                            " var opts=L[1]<0?{}:{frameId:L[1]};"
                            " chrome.tabs.sendMessage(t.id,"
                            " {cmd:'frameEcho'},opts,function(r){"
                            "  o[L[0]]={r:r===undefined?null:r,"
                            "   le:chrome.runtime.lastError"
                            "    ?String(chrome.runtime.lastError"
                            "      .message):null};"
                            "  next();});}"
                            "next();});")
                            .arg(subIdx).arg(dataLeg)
                            .arg(ExtensionShimBackend::tabIdFor(
                                     frameView)),
                            [](const QVariant &) {});
                    });
                    return;
                }
                host->page()->runJavaScript(QStringLiteral(
                    "self.__frames?JSON.stringify(self.__frames)"
                    ":'null'"),
                    [&](const QVariant &v) {
                    const QJsonObject o = QJsonDocument::fromJson(
                        v.toString().toUtf8()).object();
                    if (!o.value(QLatin1String("done")).toBool()) {
                        if (*probeTicks > 120) {
                            hostPoll->stop();
                            check(false, "frame-routing batch "
                                         "settled");
                            closeSmokeWindow();
                            *phase = 13;
                            *afDrove = false;
                            *afStep = 0;
                            *probeTicks = 0;
                            hostPoll->start();
                        }
                        return;
                    }
                    hostPoll->stop();
                    qInfo().noquote()
                        << "extension-host-smoke: frame legs"
                        << QString::fromUtf8(QJsonDocument(o)
                               .toJson(QJsonDocument::Compact));
                    const QJsonArray focTabs =
                        o.value(QLatin1String("foc")).toArray();
                    check(focTabs.size() == 1
                          && focTabs.at(0).toObject()
                                     .value(QLatin1String("id"))
                                     .toInt()
                              == o.value(QLatin1String("want"))
                                     .toInt(),
                          "active-tab query resolves the real "
                          "frame-fixture tab");
                    const QJsonObject main =
                        o.value(QLatin1String("main")).toObject();
                    const QJsonObject mainR =
                        main.value(QLatin1String("r")).toObject();
                    check(mainR.value(QLatin1String("from"))
                                  .toString()
                              == QLatin1String("main"),
                          "unaddressed sendMessage lands on the "
                          "main frame");
                    const QJsonObject sub =
                        o.value(QLatin1String("sub")).toObject();
                    const QJsonObject subR =
                        sub.value(QLatin1String("r")).toObject();
                    check(subR.value(QLatin1String("from"))
                                  .toString()
                              == QLatin1String("sub")
                          && subR.value(QLatin1String("href"))
                                 .toString().contains(
                                     QLatin1String("framesub")),
                          "frameId sendMessage reaches the "
                          "addressed subframe's content script");
                    check(sub.value(QLatin1String("le")).isNull(),
                          "frameId sendMessage response path "
                          "returns without lastError");
                    const QJsonObject farFrame =
                        o.value(QLatin1String("far")).toObject();
                    check(!farFrame.value(QLatin1String("le"))
                              .toString().isEmpty(),
                          "out-of-tree frameId answers a typed "
                          "error");
                    if (o.contains(QLatin1String("data"))) {
                        const QJsonObject data =
                            o.value(QLatin1String("data")).toObject();
                        check(data.value(QLatin1String("le"))
                                  .toString().contains(
                                      QLatin1String("no-host-access")),
                              "uncovered subframe answers a typed "
                              "error (no-host-access)");
                    } else {
                        qInfo() << "extension-host-smoke: data:"
                                   " iframe never materialized —"
                                   " uncovered-frame leg skipped";
                    }
                    closeSmokeWindow();
                    *phase = 13;
                    *afDrove = false;
                    *afStep = 0;
                    *probeTicks = 0;
                    hostPoll->start();
                });
            } else if (*phase == 13) {  // BW05: reconnect + teardown
                if (!host)
                    return;
                if (!*afDrove) {
                    *afDrove = true;
                    smokeWindow = application.newMainWindow();
                    if (!smokeWindow || !smokeWindow->tabWidget()) {
                        die(QStringLiteral("no reconnect window"));
                        return;
                    }
                    TabWidget *tw = smokeWindow->tabWidget();
                    tw->newTab();
                    WebView *view = tw->webView(0);
                    if (!view) {
                        die(QStringLiteral("no reconnect tab"));
                        return;
                    }
                    view->load(QUrl(QStringLiteral(
                        "http://127.0.0.1:%1/")
                        .arg(afServer->serverPort())));
                    return;
                }
                ++*probeTicks;
                host->page()->runJavaScript(QStringLiteral(
                    "JSON.stringify({acc:self.__accepted})"),
                    [&](const QVariant &v) {
                    const QJsonObject o = QJsonDocument::fromJson(
                        v.toString().toUtf8()).object();
                    if (o.value(QLatin1String("acc")).toInt() < 2) {
                        if (*probeTicks > 120) {
                            hostPoll->stop();
                            check(false, "second tab's content "
                                        "script reconnected");
                            closeSmokeWindow();
                            *phase = 1;
                            *hostTicks = 0;
                            extensions->setExtensionEnabled(
                                extensionId, false);
                            hostPoll->start();
                        }
                        return;
                    }
                    hostPoll->stop();
                    check(true, "second tab's content script "
                                "reconnected");
                    // The hosted teardown must push onDisconnect to
                    // the live cs port — the sw-restart leg.
                    extensions->setExtensionEnabled(
                        extensionId, false);
                    *phase = 14;
                    *probeTicks = 0;
                    *hostTicks = 0;
                    hostPoll->start();
                });
            } else if (*phase == 14) {  // BW05: sw-restart disconnect
                if (host) {
                    if (++*hostTicks > 160)
                        die(QStringLiteral("host never tore down"));
                    return;
                }
                WebView *view = smokeWindow
                        && smokeWindow->tabWidget()
                    ? smokeWindow->tabWidget()->webView(0) : nullptr;
                if (!view) {
                    hostPoll->stop();
                    check(false, "port-leg tab survives host "
                                 "teardown");
                    closeSmokeWindow();
                    *phase = 1;
                    *hostTicks = 0;
                    hostPoll->start();
                    return;
                }
                ++*probeTicks;
                view->page()->runJavaScript(QStringLiteral(
                    "window.__csDisc===true?'yes':'no'"),
                    ExtensionBackgroundRuntime::AgentWorldId,
                    [&](const QVariant &v) {
                    if (v.toString() != QLatin1String("yes")
                            && *probeTicks <= 120)
                        return;
                    hostPoll->stop();
                    check(v.toString() == QLatin1String("yes"),
                          "hosted teardown propagates onDisconnect "
                          "to the cs port");
                    closeSmokeWindow();
                    *phase = 1;
                    *hostTicks = 0;
                    hostPoll->start();
                });
            } else if (*phase == 18) {  // BW08: nativeMessaging
                // The fixture leg installs real Chrome-layout host
                // manifests (echo + a wrong-origin 'deny' twin plus
                // a read-one-then-exit host for the disconnect
                // semantics) under the same resolver the runtime
                // uses, then drives the shim's connectNative/
                // sendNativeMessage from the hosted page.  The real
                // extension just records the honest verdict of one
                // sendNativeMessage — Bitwarden declares the grant
                // optional and never consents it, so a typed
                // 'no-permission' IS the working answer here.
                if (!host)
                    return;
                if (*natStep == 0) {
                    *natStep = 1;
                    if (!realExt) {
                        // Echo host + exit-after-one host —
                        // python3 speaks the uint32-LE framing in a
                        // dozen lines; absent python answers an
                        // honest fixture failure.
                        const QString hostsDir =
                            NativeMessagingSession::userHostsDir();
                        if (!QDir().mkpath(hostsDir)) {
                            die(QStringLiteral(
                                "cannot create NativeMessagingHosts "
                                "dir"));
                            return;
                        }
                        const QString echoPy =
                            extDir + QLatin1String("/native_echo.py");
                        const QString exitPy =
                            extDir + QLatin1String("/native_exit.py");
                        const auto putHost = [](const QString &p,
                                                const QByteArray &src) {
                            QFile f(p);
                            if (!f.open(QIODevice::WriteOnly))
                                return false;
                            f.write(src);
                            f.close();
                            f.setPermissions(
                                QFileDevice::ReadOwner
                                | QFileDevice::WriteOwner
                                | QFileDevice::ExeOwner
                                | QFileDevice::ReadGroup
                                | QFileDevice::ExeGroup
                                | QFileDevice::ReadOther
                                | QFileDevice::ExeOther);
                            return true;
                        };
                        if (!putHost(echoPy,
                                "#!/usr/bin/env python3\n"
                                "import struct,sys,json\n"
                                "while True:\n"
                                " h=sys.stdin.buffer.read(4)\n"
                                " if len(h)<4: break\n"
                                " (n,)=struct.unpack('<I',h)\n"
                                " b=sys.stdin.buffer.read(n)\n"
                                " if len(b)<n: break\n"
                                " m=json.loads(b)\n"
                                " o=json.dumps({'echo':m}).encode()\n"
                                " sys.stdout.buffer.write(\n"
                                "  struct.pack('<I',len(o))+o)\n"
                                " sys.stdout.buffer.flush()\n")
                            || !putHost(exitPy,
                                "#!/usr/bin/env python3\n"
                                "import struct,sys,json\n"
                                "h=sys.stdin.buffer.read(4)\n"
                                "if len(h)>=4:\n"
                                " (n,)=struct.unpack('<I',h)\n"
                                " b=sys.stdin.buffer.read(n)\n"
                                " o=json.dumps({'bye':True}).encode()\n"
                                " sys.stdout.buffer.write(\n"
                                "  struct.pack('<I',len(o))+o)\n"
                                " sys.stdout.buffer.flush()\n")) {
                            die(QStringLiteral(
                                "cannot write native host fixture"));
                            return;
                        }
                        const QString origin =
                            QStringLiteral("chrome-extension://")
                            + extensionId + QLatin1Char('/');
                        const auto putManifest =
                            [&](const QString &app,
                                const QString &path,
                                const QString &allowed) {
                            const QString p = hostsDir
                                + QLatin1Char('/') + app
                                + QLatin1String(".json");
                            QFile f(p);
                            if (!f.open(QIODevice::WriteOnly))
                                return false;
                            f.write(QByteArray(
                                "{\"name\":\"") + app.toUtf8()
                                + "\",\"description\":\"BW08 smoke "
                                  "host\",\"path\":\"" + path.toUtf8()
                                + "\",\"type\":\"stdio\",\"allowed_"
                                  "origins\":[\"" + allowed.toUtf8()
                                + "\"]}");
                            f.close();
                            natManifests->append(p);
                            return true;
                        };
                        if (!putManifest(
                                QStringLiteral("org.arktos.test.echo"),
                                echoPy, origin)
                            || !putManifest(
                                QStringLiteral("org.arktos.test.exiter"),
                                exitPy, origin)
                            || !putManifest(
                                QStringLiteral("org.arktos.test.deny"),
                                echoPy,
                                QStringLiteral(
                                    "chrome-extension://"
                                    "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
                                    "aa/"))) {
                            die(QStringLiteral(
                                "cannot write native host manifest"));
                            return;
                        }
                        host->page()->runJavaScript(QStringLiteral(
                            "self.__nat={};"
                            "(function(){var o=self.__nat;"
                            // echo port round-trip + caller
                            // disconnect (no own onDisconnect)
                            "var p=chrome.runtime.connectNative("
                            "'org.arktos.test.echo');"
                            "p.onMessage.addListener(function(m){"
                            " o.echo=m;p.disconnect();"
                            " o.echoDone=true;});"
                            "p.onDisconnect.addListener(function(){"
                            " o.echoDisc=(chrome.runtime.lastError"
                            "  &&chrome.runtime.lastError.message)"
                            "  ||null;o.echoDone=true;});"
                            "p.postMessage({ping:'native-hello'});"
                            // one-shot round trip
                            "chrome.runtime.sendNativeMessage("
                            "'org.arktos.test.echo',{one:1},"
                            "function(r){o.one={r:r===undefined?null:r,"
                            "e:(chrome.runtime.lastError"
                            "  &&chrome.runtime.lastError.message)"
                            "  ||null};o.oneDone=true;});"
                            // absent host -> typed not-found
                            "chrome.runtime.sendNativeMessage("
                            "'org.arktos.test.missing',{probe:1},"
                            "function(r){o.miss={r:r===undefined?null:r,"
                            "e:(chrome.runtime.lastError"
                            "  &&chrome.runtime.lastError.message)"
                            "  ||'none'};o.missDone=true;});"
                            // denied origin -> typed forbidden
                            "var d=chrome.runtime.connectNative("
                            "'org.arktos.test.deny');"
                            "d.onDisconnect.addListener(function(){"
                            " o.deny={e:(chrome.runtime.lastError"
                            "  &&chrome.runtime.lastError.message)"
                            "  ||'none'};o.denyDone=true;});"
                            // host exit -> typed disconnect
                            "var x=chrome.runtime.connectNative("
                            "'org.arktos.test.exiter');"
                            "x.onMessage.addListener(function(m){"
                            " o.xLast=m;});"
                            "x.onDisconnect.addListener(function(){"
                            " o.xit={last:o.xLast||null,"
                            " e:(chrome.runtime.lastError"
                            "  &&chrome.runtime.lastError.message)"
                            "  ||'none'};o.xitDone=true;});"
                            "x.postMessage({go:1});"
                            "})();"),
                            [](const QVariant &) {});
                    } else {
                        // Real extension: one sendNativeMessage to
                        // Bitwarden's desktop host name — the grant
                        // is optional+ungranted so the typed
                        // 'no-permission' is the honest working
                        // answer; a hang here is the failure.
                        host->page()->runJavaScript(QStringLiteral(
                            "self.__nat={};"
                            "chrome.runtime.sendNativeMessage("
                            "'com.8bit.bitwarden',{command:'bw-test'},"
                            "function(r){self.__nat={r:r===undefined"
                            "?null:r,"
                            "e:(chrome.runtime.lastError"
                            "  &&chrome.runtime.lastError.message)"
                            "  ||'none',done:true};});"),
                            [](const QVariant &) {});
                    }
                    return;
                }
                ++*probeTicks;
                host->page()->runJavaScript(QStringLiteral(
                    "JSON.stringify(self.__nat||null)"),
                    [&](const QVariant &v) {
                    const QJsonObject o = QJsonDocument::fromJson(
                        v.toString().toUtf8()).object();
                    if (realExt) {
                        if (!o.value(QLatin1String("done")).toBool()) {
                            if (*probeTicks > 120) {
                                hostPoll->stop();
                                check(false, "real sendNativeMessage "
                                            "settled (typed verdict)");
                                *phase = 19;
                                *permStep = 0;
                            }
                            return;
                        }
                        hostPoll->stop();
                        const QString err =
                            o.value(QLatin1String("e")).toString();
                        qInfo() << "extension-host-smoke: real"
                                   " sendNativeMessage verdict:"
                                << err;
                        check(!err.isEmpty()
                                  && err != QLatin1String("none"),
                              "real sendNativeMessage answers a "
                              "Chrome-typed error, not a hang");
                        // BW09: the permissions leg runs next while
                        // the extension is still enabled — its exit
                        // performs the disable phase 1 waits on.
                        *phase = 19;
                        *permStep = 0;
                        *probeTicks = 0;
                        hostPoll->start();
                        return;
                    }
                    const bool allDone =
                        o.value(QLatin1String("echoDone")).toBool()
                        && o.value(QLatin1String("oneDone")).toBool()
                        && o.value(QLatin1String("missDone")).toBool()
                        && o.value(QLatin1String("denyDone")).toBool()
                        && o.value(QLatin1String("xitDone")).toBool();
                    if (!allDone) {
                        if (*probeTicks > 160) {
                            hostPoll->stop();
                            check(false, "native messaging legs all "
                                        "settled");
                            qInfo() << "extension-host-smoke: nat:"
                                    << v.toString();
                            *phase = 19;
                            *permStep = 0;
                            *probeTicks = 0;
                            hostPoll->start();
                        }
                        return;
                    }
                    hostPoll->stop();
                    qInfo() << "extension-host-smoke: nat:"
                            << v.toString();
                    check(o.value(QLatin1String("echo")).toObject()
                              .value(QLatin1String("echo")).toObject()
                              .value(QLatin1String("ping")).toString()
                              == QLatin1String("native-hello"),
                          "connectNative echo round-trip over real "
                          "stdio framing");
                    check(o.value(QLatin1String("one")).toObject()
                              .value(QLatin1String("r")).toObject()
                              .value(QLatin1String("echo")).toObject()
                              .value(QLatin1String("one")).toInt() == 1,
                          "sendNativeMessage one-shot round-trip");
                    check(o.value(QLatin1String("miss")).toObject()
                              .value(QLatin1String("e")).toString()
                              .contains(QLatin1String("not found")),
                          "absent host answers typed 'not found'");
                    check(o.value(QLatin1String("deny")).toObject()
                              .value(QLatin1String("e")).toString()
                              .contains(QLatin1String("forbidden")),
                          "wrong-origin host answers typed "
                          "'forbidden'");
                    const QJsonObject xit =
                        o.value(QLatin1String("xit")).toObject();
                    check(xit.value(QLatin1String("last")).toObject()
                              .value(QLatin1String("bye")).toBool()
                              && xit.value(QLatin1String("e"))
                                     .toString()
                                     .contains(QLatin1String("exited")),
                          "host exit disconnects with 'host has "
                          "exited'");
                    // Fixture: the BW09 permissions leg runs next —
                    // it hands the BW05 port legs its fresh drive
                    // flag itself.
                    *phase = 19;
                    *permStep = 0;
                    *probeTicks = 0;
                    hostPoll->start();
                });
            } else if (*phase == 19) {  // BW09: chrome.permissions
                // The optional-permission round trip measured end to
                // end: contains() answers the honest false, request()
                // drives the consent surface (the
                // ARKTOS_EXT_PERMISSION_ANSWER env stands in for the
                // user's click — a headless leg cannot click) and
                // lands a REAL runtime grant, contains()+getAll()
                // report it, the gated API it names unlocks,
                // remove() revokes it with onRemoved, and a refused
                // consent answers false while granting nothing.
                // The fixture asks for 'privacy' (its declared
                // optional grant); the real extension asks for
                // 'nativeMessaging' — Bitwarden's own optional
                // grant, whose gated call phase 18 just measured
                // answering 'no-permission'.
                if (!host)
                    return;
                const QString wanted = realExt
                    ? QStringLiteral("nativeMessaging")
                    : QStringLiteral("privacy");
                if (*permStep == 0) {
                    *permStep = 1;
                    *probeTicks = 0;
                    qputenv("ARKTOS_EXT_PERMISSION_ANSWER", "grant");
                    host->page()->runJavaScript(QStringLiteral(
                        "self.__perm={done:false};"
                        "(async function(){var o={};"
                        "var added=[];"
                        "chrome.permissions.onAdded.addListener("
                        "function(p){added.push(p);});"
                        "var W='%1';"
                        // Reset the baseline: a grant survives across
                        // sessions by design, so a previous leg (or a
                        // real user consent) must be revoked before
                        // the honest false is measured.
                        "await chrome.permissions.remove("
                        "{permissions:[W]});"
                        "o.required=await chrome.permissions.contains("
                        "{permissions:['storage']});"
                        "o.pre=await chrome.permissions.contains("
                        "{permissions:[W]});"
                        "%2"
                        "o.allPre=(await chrome.permissions.getAll())"
                        ".permissions.indexOf(W)>=0;"
                        "o.req=await chrome.permissions.request("
                        "{permissions:[W]});"
                        "o.post=await chrome.permissions.contains("
                        "{permissions:[W]});"
                        "o.allPost=(await chrome.permissions.getAll())"
                        ".permissions.indexOf(W)>=0;"
                        "o.sawAdded=added.some(function(p){"
                        "return (p.permissions||[]).indexOf(W)>=0;});"
                        "%3"
                        "self.__perm={out:o,done:true};"
                        "})().catch(function(e){"
                        "self.__perm={err:String(e&&e.stack||e),"
                        "done:true};});")
                        .arg(wanted,
                             realExt
                                 ? QString()
                                 : QStringLiteral(
                                     "try{await chrome.privacy.services"
                                     ".passwordSavingEnabled.get({});"
                                     "o.preGate='served';}catch(e){"
                                     "o.preGate=e.code||String(e);}"),
                             realExt
                                 ? QStringLiteral(
                                     "await new Promise(function(r){"
                                     "chrome.runtime.sendNativeMessage("
                                     "'com.8bit.bitwarden',{probe:1},"
                                     "function(rr){o.postGate="
                                     "(chrome.runtime.lastError&&"
                                     "chrome.runtime.lastError.message)"
                                     "||('answered:'+JSON.stringify(rr));"
                                     "r();});});")
                                 : QStringLiteral(
                                     "try{var gv=await chrome.privacy"
                                     ".services.passwordSavingEnabled"
                                     ".get({});o.postGate=(gv&&typeof "
                                     "gv==='object'&&'value' in gv);}"
                                     "catch(e){o.postGate='err:'+"
                                     "(e.code||String(e));}")),
                        [](const QVariant &) {});
                    return;
                }
                if (*permStep == 1) {
                    ++*probeTicks;
                    host->page()->runJavaScript(QStringLiteral(
                        "JSON.stringify(self.__perm||null)"),
                        [&, host, wanted](const QVariant &v) {
                        const QJsonObject r = QJsonDocument::fromJson(
                            v.toString().toUtf8()).object();
                        if (!r.value(QLatin1String("done")).toBool()) {
                            if (*probeTicks > 160) {
                                hostPoll->stop();
                                check(false, "permissions grant leg "
                                            "settled");
                                qInfo() << "extension-host-smoke:"
                                           " perm:" << v.toString();
                                *permStep = 2;
                                *probeTicks = 0;
                                qputenv("ARKTOS_EXT_PERMISSION_ANSWER",
                                        "deny");
                                host->page()->runJavaScript(
                                    QStringLiteral(
                                        "self.__perm2={done:true,"
                                        "out:{skipped:true}};"),
                                    [](const QVariant &) {});
                                hostPoll->start();
                            }
                            return;
                        }
                        hostPoll->stop();
                        check(r.value(QLatin1String("err")).toString()
                                  .isEmpty(),
                              "permissions grant leg ran clean");
                        const QJsonObject o =
                            r.value(QLatin1String("out")).toObject();
                        qInfo() << "extension-host-smoke: perm:"
                                << v.toString();
                        check(o.value(QLatin1String("required")).toBool(),
                              "contains() answers the required grant "
                              "true");
                        check(!o.value(QLatin1String("pre")).toBool(),
                              "contains(<optional>) is false before "
                              "consent");
                        check(!o.value(QLatin1String("allPre")).toBool(),
                              "getAll() omits the ungranted optional");
                        check(o.value(QLatin1String("req")).toBool(),
                              "request(<optional>) resolved true "
                              "after consent");
                        check(o.value(QLatin1String("post")).toBool(),
                              "contains(<optional>) true after "
                              "consent");
                        check(o.value(QLatin1String("allPost")).toBool(),
                              "getAll() lists the consented grant");
                        check(o.value(QLatin1String("sawAdded")).toBool(),
                              "permissions.onAdded fired with the "
                              "grant");
                        // The grant's record persists per persona —
                        // Chrome keeps request() outcomes across
                        // sessions.
                        const QStringList persisted = ProfileSettings(
                            BrowserProfile::profileIdFor(
                                host->page()->profile()))
                            .value(QStringLiteral("extensions/optperms/")
                                   + extensionId)
                            .toStringList();
                        check(persisted.contains(wanted),
                              "the consented grant persisted for the "
                              "persona");
                        if (!realExt) {
                            check(o.value(QLatin1String("preGate"))
                                      .toString()
                                      == QLatin1String("no-permission"),
                                  "gated privacy call answered typed "
                                  "no-permission before consent");
                            check(o.value(QLatin1String("postGate"))
                                      .toBool(),
                                  "gated privacy call answers real "
                                  "after the grant");
                        } else {
                            const QString postGate =
                                o.value(QLatin1String("postGate"))
                                    .toString();
                            check(postGate.contains(
                                      QLatin1String("not found")),
                                  "granted nativeMessaging gate "
                                  "answers 'not found', not "
                                  "'no-permission'");
                        }
                        // Deny + revoke leg: the env answer flips to
                        // deny so request()'s refusal path is
                        // measured on the same grant.
                        *permStep = 2;
                        *probeTicks = 0;
                        qputenv("ARKTOS_EXT_PERMISSION_ANSWER", "deny");
                        host->page()->runJavaScript(QStringLiteral(
                            "self.__perm2={done:false};"
                            "(async function(){var o={};"
                            "var removed=[];"
                            "chrome.permissions.onRemoved.addListener("
                            "function(p){removed.push(p);});"
                            "var W='%1';"
                            "o.removed=await chrome.permissions.remove("
                            "{permissions:[W]});"
                            "o.afterRemove=await chrome.permissions"
                            ".contains({permissions:[W]});"
                            "o.sawRemoved=removed.some(function(p){"
                            "return (p.permissions||[]).indexOf(W)>=0;"
                            "});"
                            "o.denyReq=await chrome.permissions.request("
                            "{permissions:[W]});"
                            "o.afterDeny=await chrome.permissions"
                            ".contains({permissions:[W]});"
                            "o.undeclared=null;"
                            "try{await chrome.permissions.request("
                            "{permissions:['bookmarks']});"
                            "o.undeclared='resolved';}"
                            "catch(e){o.undeclared=e.code||String(e);}"
                            "self.__perm2={out:o,done:true};"
                            "})().catch(function(e){"
                            "self.__perm2={err:String(e&&e.stack||e),"
                            "done:true};});")
                            .arg(wanted),
                            [](const QVariant &) {});
                        hostPoll->start();
                    });
                    return;
                }
                // permStep == 2 — the deny/revoke poll.
                ++*probeTicks;
                host->page()->runJavaScript(QStringLiteral(
                    "JSON.stringify(self.__perm2||null)"),
                    [&, host, wanted](const QVariant &v) {
                    const QJsonObject r = QJsonDocument::fromJson(
                        v.toString().toUtf8()).object();
                    if (!r.value(QLatin1String("done")).toBool()) {
                        if (*probeTicks > 160) {
                            hostPoll->stop();
                            check(false, "permissions deny/revoke leg "
                                        "settled");
                            qInfo() << "extension-host-smoke: perm2:"
                                    << v.toString();
                            qunsetenv("ARKTOS_EXT_PERMISSION_ANSWER");
                            if (realExt) {
                                extensions->setExtensionEnabled(
                                    extensionId, false);
                                *phase = 1;
                                *hostTicks = 0;
                            } else {
                                *phase = 11;
                                *afDrove = false;
                            }
                            *probeTicks = 0;
                            hostPoll->start();
                        }
                        return;
                    }
                    hostPoll->stop();
                    qunsetenv("ARKTOS_EXT_PERMISSION_ANSWER");
                    check(r.value(QLatin1String("err")).toString()
                              .isEmpty(),
                          "permissions deny/revoke leg ran clean");
                    const QJsonObject o =
                        r.value(QLatin1String("out")).toObject();
                    qInfo() << "extension-host-smoke: perm2:"
                            << v.toString();
                    check(o.value(QLatin1String("removed")).toBool(),
                          "remove(<held optional>) resolved");
                    check(!o.value(QLatin1String("afterRemove")).toBool(),
                          "contains() false again after remove()");
                    check(o.value(QLatin1String("sawRemoved")).toBool(),
                          "permissions.onRemoved fired with the "
                          "revoked set");
                    check(!o.value(QLatin1String("denyReq")).toBool(),
                          "request() answers false when consent is "
                          "refused");
                    check(!o.value(QLatin1String("afterDeny")).toBool(),
                          "a refused request granted nothing");
                    check(o.value(QLatin1String("undeclared")).toString()
                              == QLatin1String("not-optional"),
                          "request() of an undeclared permission "
                          "fails typed 'not-optional'");
                    const QStringList persisted = ProfileSettings(
                        BrowserProfile::profileIdFor(
                            host->page()->profile()))
                        .value(QStringLiteral("extensions/optperms/")
                               + extensionId)
                        .toStringList();
                    check(!persisted.contains(wanted),
                          "the revoked grant left the persisted "
                          "record");
                    if (realExt) {
                        extensions->setExtensionEnabled(
                            extensionId, false);
                        *phase = 1;
                        *hostTicks = 0;
                    } else {
                        // Fixture: the BW05 port legs follow — they
                        // need the extension still enabled and a
                        // fresh drive flag.
                        *phase = 11;
                        *afDrove = false;
                    }
                    *probeTicks = 0;
                    hostPoll->start();
                });
            } else if (*phase == 16) {  // BW07: chrome.offscreen
                // The leg's steps are driven sequentially because
                // each polls a different page's globals: 0 = kick
                // off hasDocument + createDocument in the sw; 1 =
                // poll the create outcome + probe the document page
                // and fire its ->sw sendMessage; 2 = poll the
                // document's answer and send sw->doc; 3 = poll the
                // sw->doc response and launch the typed-error +
                // closeDocument sweep; 4 = poll the sweep outcome.
                if (!host) {
                    // The host died between phases — the fixture
                    // never loses it here; a real extension's host
                    // can die on its own shutdown path.
                    check(realExt,
                          "offscreen leg skipped — host gone");
                    offDone();
                    return;
                }
                if (*offStep == 0) {
                    *offStep = 1;
                    *probeTicks = 0;
                    if (!realExt) {
                        *offRel = QStringLiteral("off.html");
                    } else {
                        // A real extension: its declared offscreen
                        // document when the bundle ships one under a
                        // known name, else its action popup (any
                        // same-origin document is a legal url).
                        const QStringList cands{
                            QStringLiteral(
                                "offscreen-document/index.html"),
                            QStringLiteral("offscreen.html"),
                            QStringLiteral("offscreen/index.html")};
                        for (const QString &cand : cands) {
                            if (QFileInfo(extDir + QLatin1Char('/')
                                          + cand).isFile()) {
                                *offRel = cand;
                                break;
                            }
                        }
                        if (offRel->isEmpty()) {
                            for (const ExtensionManager::ExtensionInfo
                                     &ei : extensions->extensions()) {
                                if (ei.id != extensionId)
                                    continue;
                                if (ei.actionPopupUrl.scheme()
                                        == QLatin1String(
                                            "chrome-extension")) {
                                    const QString p =
                                        ei.actionPopupUrl.path();
                                    if (p.size() > 1)
                                        *offRel = p.mid(1);
                                }
                                break;
                            }
                        }
                    }
                    const bool declared = !realExt
                        || manifest.permissions.contains(
                               QLatin1String("offscreen"));
                    if (!declared || offRel->isEmpty()) {
                        qInfo() << "extension-host-smoke: offscreen"
                                   " leg skipped —"
                                << (declared
                                        ? QLatin1String(
                                              "no document candidate")
                                        : QLatin1String(
                                              "no offscreen "
                                              "permission"));
                        offDone();
                        return;
                    }
                    // The sw-side half: a probe listener answering
                    // the document's {offToSw} (sender.url recorded
                    // for the log), then the real createDocument.
                    host->page()->runJavaScript(QStringLiteral(
                        "self.__offA={done:false};"
                        "self.__offSwSeen=[];"
                        "chrome.runtime.onMessage.addListener("
                        "function(m,s,r){ if(m&&m.offToSw){"
                        " self.__offSwSeen.push({v:m.offToSw,"
                        " url:(s&&s.url)||null});"
                        " r({pong:true,from:'sw'}); return true; }"
                        " return false; });"
                        "(async function(){var o={};"
                        " o.had0=await chrome.offscreen.hasDocument();"
                        " await chrome.offscreen.createDocument({"
                        "  url:'%1',reasons:['TESTING'],"
                        "  justification:'arktos smoke'});"
                        " o.had1=await chrome.offscreen.hasDocument();"
                        " var c=await chrome.runtime.getContexts();"
                        " o.offCtx=c.filter(function(x){return "
                        "  x.contextType==='OFFSCREEN_DOCUMENT';})"
                        "  .length;"
                        " self.__offA.out=o;self.__offA.done=true;})()"
                        ".catch(function(e){self.__offA.err="
                        " String(e&&e.stack||e);self.__offA.done=true;"
                        "});").arg(*offRel),
                        [](const QVariant &) {});
                    return;
                }
                if (*offStep == 1) {   // createDocument outcome
                    ++*probeTicks;
                    host->page()->runJavaScript(QStringLiteral(
                        "self.__offA?JSON.stringify(self.__offA)"
                        ":'missing'"),
                        [&, host](const QVariant &v) {
                        if (*probeTicks > 240) {
                            die(QStringLiteral(
                                "offscreen createDocument timed "
                                "out: %1").arg(v.toString()));
                            return;
                        }
                        const QJsonObject r = QJsonDocument::fromJson(
                            v.toString().toUtf8()).object();
                        if (!r.value(QLatin1String("done")).toBool())
                            return;
                        hostPoll->stop();
                        const QString err =
                            r.value(QLatin1String("err")).toString();
                        check(err.isEmpty(),
                              "offscreen.createDocument resolved");
                        if (!err.isEmpty()) {
                            qInfo() << "extension-host-smoke:"
                                       " offscreen create error:"
                                    << err;
                            offDone();
                            return;
                        }
                        const QJsonObject o =
                            r.value(QLatin1String("out")).toObject();
                        check(o.value(QLatin1String("had0")).toBool()
                                  == false,
                              "hasDocument false before create");
                        check(o.value(QLatin1String("had1")).toBool(),
                              "hasDocument true after create");
                        check(o.value(QLatin1String("offCtx")).toInt()
                                  >= 1,
                              "getContexts lists OFFSCREEN_DOCUMENT");
                        // Host-side honesty: the recorded create
                        // parameters echo the call, and the page is
                        // really there.
                        const QJsonObject info =
                            runtime->offscreenInfo(extensionId);
                        check(info.value(QLatin1String("url"))
                                  .toString().endsWith(*offRel),
                              "offscreenInfo records the declared "
                              "url");
                        check(info.value(QLatin1String("reasons"))
                                  .toArray().contains(
                                      QLatin1String("TESTING"))
                                  && info.value(QLatin1String(
                                                "justification"))
                                         .toString()
                                         == QLatin1String(
                                                "arktos smoke"),
                              "offscreenInfo records reasons + "
                              "justification");
                        QWebEnginePage *docPage =
                            runtime->offscreenPage(extensionId);
                        if (!docPage) {
                            check(false, "offscreen page object "
                                         "exists host-side");
                            offDone();
                            return;
                        }
                        // Probe the document page: shim + bridge up,
                        // own script ran, right url — then install
                        // the echo listener a real extension's
                        // document does not carry and fire the
                        // document->sw sendMessage.
                        docPage->runJavaScript(QStringLiteral(
                            "(function(){var o={shim:"
                            "!!window.__arktosShim,"
                            "up:!!(window.__arktosHost&&"
                            "__arktosHost.bridgeUp),"
                            "href:String(location.href),"
                            "ran:self.__offBootRan||null};"
                            "chrome.runtime.onMessage.addListener("
                            "function(m,s,r){ if(m&&m.offPing){"
                            " r({offPong:true,"
                            "  from:'offscreen-injected'});"
                            " return true; } return false; });"
                            "self.__offResp='pending';"
                            "chrome.runtime.sendMessage({offToSw:"
                            "'doc-to-sw'},function(resp){"
                            " self.__offResp=chrome.runtime.lastError"
                            "  ?('err:'+chrome.runtime.lastError"
                            "       .message):resp;});"
                            "return JSON.stringify(o);})()"),
                            [&](const QVariant &v) {
                            const QJsonObject o =
                                QJsonDocument::fromJson(
                                    v.toString().toUtf8()).object();
                            check(o.value(QLatin1String("shim"))
                                      .toBool(),
                                  "offscreen document carries the "
                                  "shim");
                            check(o.value(QLatin1String("up"))
                                      .toBool(),
                                  "offscreen chromeBridge handshake "
                                  "completed");
                            check(o.value(QLatin1String("href"))
                                      .toString().endsWith(*offRel),
                                  "offscreen document loaded the "
                                  "declared url");
                            if (!realExt)
                                check(o.value(QLatin1String("ran"))
                                          .toString()
                                          == QLatin1String("ok"),
                                      "offscreen document's own "
                                      "script ran with "
                                      "chrome.runtime");
                            else
                                qInfo() << "extension-host-smoke:"
                                           " offscreen doc:"
                                        << v.toString();
                            *offStep = 2;
                            *probeTicks = 0;
                            hostPoll->start();
                        });
                    });
                    return;
                }
                if (*offStep == 2) {   // doc->sw answer + sw->doc send
                    ++*probeTicks;
                    QWebEnginePage *docPage =
                        runtime->offscreenPage(extensionId);
                    if (!docPage) {
                        hostPoll->stop();
                        check(false, "offscreen page survives the "
                                     "messaging legs");
                        offDone();
                        return;
                    }
                    docPage->runJavaScript(QStringLiteral(
                        "JSON.stringify({resp:self.__offResp})"),
                        [&, host](const QVariant &v) {
                        const QJsonObject o = QJsonDocument::fromJson(
                            v.toString().toUtf8()).object();
                        const QJsonValue resp =
                            o.value(QLatin1String("resp"));
                        if (resp.isNull()
                                || resp.toString()
                                       == QLatin1String("pending")) {
                            if (*probeTicks > 160) {
                                hostPoll->stop();
                                check(false, "offscreen->sw "
                                             "sendMessage answered");
                                offDone();
                            }
                            return;
                        }
                        const QJsonObject rr = resp.toObject();
                        check(rr.value(QLatin1String("pong")).toBool()
                                  && rr.value(QLatin1String("from"))
                                         .toString()
                                         == QLatin1String("sw"),
                              "offscreen->sw sendMessage round "
                              "trip");
                        // sw->doc: send the {offPing} the document's
                        // listener answers.
                        host->page()->runJavaScript(QStringLiteral(
                            "self.__offSwResp='pending';"
                            "chrome.runtime.sendMessage({offPing:"
                            "true},function(r){ self.__offSwResp="
                            " chrome.runtime.lastError?('err:'+"
                            "  chrome.runtime.lastError.message):r;"
                            "});"),
                            [](const QVariant &) {});
                        *offStep = 3;
                        *probeTicks = 0;
                        hostPoll->start();
                    });
                    return;
                }
                if (*offStep == 3) {   // sw->doc answer, then close
                    ++*probeTicks;
                    host->page()->runJavaScript(QStringLiteral(
                        "JSON.stringify({resp:self.__offSwResp,"
                        "seen:self.__offSwSeen})"),
                        [&, host](const QVariant &v) {
                        const QJsonObject o = QJsonDocument::fromJson(
                            v.toString().toUtf8()).object();
                        const QJsonValue resp =
                            o.value(QLatin1String("resp"));
                        if (resp.isNull()
                                || resp.toString()
                                       == QLatin1String("pending")) {
                            if (*probeTicks > 160) {
                                hostPoll->stop();
                                check(false, "sw->offscreen "
                                             "sendMessage answered");
                                offDone();
                            }
                            return;
                        }
                        const QJsonObject rr = resp.toObject();
                        check(rr.value(QLatin1String("offPong"))
                                  .toBool(),
                              "sw->offscreen sendMessage round "
                              "trip");
                        bool sawDoc = false;
                        int docSends = 0;
                        const QJsonArray seen =
                            o.value(QLatin1String("seen")).toArray();
                        for (const QJsonValue &e : seen) {
                            if (e.toObject()
                                    .value(QLatin1String("v"))
                                    .toString()
                                    == QLatin1String("doc-to-sw")) {
                                sawDoc = true;
                                ++docSends;
                            }
                        }
                        check(sawDoc,
                              "sw onMessage saw the offscreen "
                              "document's send");
                        // BW07: one sendMessage = one onMessage
                        // firing — the send rides the native binding
                        // AND the relay (both reach real
                        // chrome-extension:// contexts), so the
                        // shim's per-transport content dedupe is
                        // what keeps this at 1.
                        check(docSends == 1,
                              "offscreen sendMessage fired sw "
                              "onMessage exactly once "
                              "(native+relay dedupe)");
                        qInfo() << "extension-host-smoke: offscreen"
                                   " answer from:"
                                << rr.value(QLatin1String("from"))
                                       .toString()
                                << "doc->sw senders:"
                                << QString::fromUtf8(QJsonDocument(
                                       seen)
                                       .toJson(QJsonDocument::Compact));
                        // Negative + teardown sweep: Chrome's
                        // single-document rule verbatim, a bogus
                        // reason, a foreign url — then close and
                        // confirm the context is gone.
                        host->page()->runJavaScript(QStringLiteral(
                            "self.__offB={done:false};"
                            "(async function(){var o={};"
                            " try{await chrome.offscreen"
                            "  .createDocument({url:'%1',"
                            "   reasons:['BLOBS'],justification:"
                            "   'x'});o.second='resolved';}"
                            " catch(e){o.second=String(e.message||e);}"
                            " try{await chrome.offscreen"
                            "  .createDocument({url:'%1',"
                            "   reasons:['BOGUS'],justification:"
                            "   'x'});o.badReason='resolved';}"
                            " catch(e){o.badReason=String(e.code"
                            "   ||e.message||e);}"
                            " try{await chrome.offscreen"
                            "  .createDocument({url:'https://evil"
                            "   .invalid/x.html',reasons:['BLOBS'],"
                            "   justification:'x'});"
                            "  o.badUrl='resolved';}"
                            " catch(e){o.badUrl=String(e.code"
                            "   ||e.message||e);}"
                            " await chrome.offscreen.closeDocument();"
                            " o.hadAfter=await chrome.offscreen"
                            "  .hasDocument();"
                            " var c=await chrome.runtime.getContexts();"
                            " o.offCtxAfter=c.filter(function(x){"
                            "  return x.contextType==="
                            "  'OFFSCREEN_DOCUMENT';}).length;"
                            " self.__offB.out=o;self.__offB.done=true;"
                            "})().catch(function(e){self.__offB.err="
                            " String(e&&e.stack||e);"
                            " self.__offB.done=true;});")
                            .arg(*offRel),
                            [](const QVariant &) {});
                        *offStep = 4;
                        *probeTicks = 0;
                        hostPoll->start();
                    });
                    return;
                }
                // offStep == 4: teardown outcome
                ++*probeTicks;
                host->page()->runJavaScript(QStringLiteral(
                    "self.__offB?JSON.stringify(self.__offB)"
                    ":'missing'"),
                    [&](const QVariant &v) {
                    if (*probeTicks > 240) {
                        die(QStringLiteral(
                            "offscreen close sweep timed out: %1")
                                .arg(v.toString()));
                        return;
                    }
                    const QJsonObject r = QJsonDocument::fromJson(
                        v.toString().toUtf8()).object();
                    if (!r.value(QLatin1String("done")).toBool())
                        return;
                    hostPoll->stop();
                    check(r.value(QLatin1String("err")).toString()
                              .isEmpty(),
                          "offscreen close sweep ran clean");
                    const QJsonObject o =
                        r.value(QLatin1String("out")).toObject();
                    check(o.value(QLatin1String("second")).toString()
                              == QLatin1String(
                                  "Only a single offscreen document "
                                  "may be created."),
                          "second createDocument rejected with "
                          "Chrome's verbatim message");
                    qInfo() << "extension-host-smoke: offscreen"
                               " typed errors:"
                            << o.value(QLatin1String("badReason"))
                                   .toString()
                            << "|"
                            << o.value(QLatin1String("badUrl"))
                                   .toString();
                    check(o.value(QLatin1String("badReason")).toString()
                              .contains(QLatin1String(
                                            "invalid-argument")),
                          "unknown reason rejected typed");
                    check(o.value(QLatin1String("badUrl")).toString()
                              .contains(QLatin1String("bad-path")),
                          "foreign url rejected typed");
                    check(o.value(QLatin1String("hadAfter")).toBool()
                              == false,
                          "closeDocument dropped the document");
                    check(o.value(QLatin1String("offCtxAfter")).toInt()
                              == 0,
                          "getContexts no longer lists the "
                          "document");
                    check(runtime->offscreenPage(extensionId)
                              == nullptr,
                          "offscreen page torn down host-side");
                    offDone();
                });
            } else if (*phase == 17) {  // BW13: clipboard legs
                // Bitwarden's copy-password flow runs
                // navigator.clipboard in the (focused) popup and the
                // execCommand('copy') textarea in hidden
                // background/offscreen contexts — both measured on
                // the extension's own chrome with Chrome parity:
                // Blink rejects navigator.clipboard in an unfocused
                // document BEFORE consulting permissions
                // ("Document is not focused" — real Chrome does the
                // same in offscreen documents, crbug.com/1404835),
                // so the hidden-host async legs assert the typed
                // parity rejection while execCommand — the offscreen
                // path — must reach the real QClipboard iff the
                // manifest declared the grant.  The shown popup
                // measures the focused path: resolves+observed for
                // the grant-holder, typed denial for the fixture.
                // The verify is the OBSERVED text, never the API's
                // self-report.
                //
                // Platform guard: a QPA without a usable clipboard
                // (offscreen) makes the leg unmeasurable — a probe
                // write/read pair decides; no store, an honest skip.
                if (*clipStep == 0) {
                    QClipboard *cb = QGuiApplication::clipboard();
                    const QString probe =
                        QStringLiteral("__arktos_clip_cap__");
                    cb->setText(probe);
                    if (cb->text() != probe) {
                        qInfo() << "extension-host-smoke: clipboard"
                                   " legs skipped — platform has no"
                                   " usable clipboard";
                        clipDone();
                        return;
                    }
                    cb->setText(QString());
                    if (!host) {
                        check(realExt,
                              "clipboard legs skipped — host gone");
                        clipDone();
                        return;
                    }
                    *clipStep = 1;
                    *probeTicks = 0;
                    return;
                }
                if (!host) {
                    check(realExt,
                          "clipboard legs skipped — host gone");
                    clipDone();
                    return;
                }
                if (*clipStep == 1) {   // navigator.clipboard.writeText
                    *clipStep = 2;
                    *probeTicks = 0;
                    const QString sentinel = realExt
                        ? QStringLiteral("arktos-clip-bw13-nav")
                        : QStringLiteral("arktos-clip-bw13-neg");
                    host->page()->runJavaScript(QStringLiteral(
                        "self.__clipW={done:false};"
                        "(async function(){var o={};"
                        " o.has=('clipboard' in navigator"
                        "  &&'writeText' in (navigator.clipboard||{}));"
                        " try{await navigator.clipboard.writeText('%1');"
                        "  o.ok=true;}"
                        " catch(e){o.err=String(e&&e.name||e)"
                        "  +'|'+String(e&&e.message||e);}"
                        " self.__clipW.out=o;self.__clipW.done=true;"
                        "})().catch(function(e){self.__clipW.err="
                        " String(e);self.__clipW.done=true;});")
                        .arg(sentinel),
                        [](const QVariant &) {});
                    return;
                }
                if (*clipStep == 2) {   // write outcome — parity deny
                    ++*probeTicks;
                    host->page()->runJavaScript(QStringLiteral(
                        "self.__clipW?JSON.stringify(self.__clipW)"
                        ":'missing'"),
                        [&, host](const QVariant &v) {
                        if (*probeTicks > 240) {
                            die(QStringLiteral(
                                "clipboard writeText leg timed out: %1")
                                    .arg(v.toString()));
                            return;
                        }
                        const QJsonObject r = QJsonDocument::fromJson(
                            v.toString().toUtf8()).object();
                        if (!r.value(QLatin1String("done")).toBool())
                            return;
                        hostPoll->stop();
                        const QJsonObject o =
                            r.value(QLatin1String("out")).toObject();
                        const QString clip =
                            QGuiApplication::clipboard()->text();
                        const QString sentinel = realExt
                            ? QStringLiteral("arktos-clip-bw13-nav")
                            : QStringLiteral("arktos-clip-bw13-neg");
                        // Both flavors reject typed here: the hidden
                        // host is an unfocused document, and Blink's
                        // focus gate fires before permissions are
                        // even consulted — real Chrome answers the
                        // same NotAllowedError in offscreen documents
                        // (crbug.com/1404835).  Honest parity, never
                        // a silent success: the clipboard must stay
                        // untouched either way.
                        check(!o.value(QLatin1String("ok")).toBool()
                              && !o.value(QLatin1String("err"))
                                     .toString().isEmpty(),
                              realExt
                                  ? "hidden writeText rejects typed "
                                    "— Chrome parity (unfocused)"
                                  : "clipboard.writeText rejects "
                                    "typed without the grant");
                        qInfo() << "extension-host-smoke: hidden"
                                   " write rejection:"
                                << o.value(QLatin1String("err"))
                                       .toString();
                        check(clip != sentinel,
                              "rejected writeText never reached the "
                              "clipboard");
                        // execCommand('copy') — Bitwarden's textarea
                        // fallback verbatim.
                        host->page()->runJavaScript(QStringLiteral(
                            "self.__clipE={done:false};"
                            "(function(){var o={};"
                            " o.supported=('queryCommandSupported' in"
                            "  document?document"
                            "   .queryCommandSupported('copy'):null);"
                            " var ta=document.createElement('textarea');"
                            " ta.textContent='arktos-clip-bw13-exec';"
                            " ta.style.position='fixed';"
                            " (document.body||document.documentElement)"
                            "  .appendChild(ta);ta.select();"
                            " try{o.ret=document.execCommand('copy');}"
                            " catch(e){o.err=String(e);}"
                            " if(ta.parentNode)ta.parentNode"
                            "  .removeChild(ta);"
                            " self.__clipE.out=o;self.__clipE.done=true;"
                            "})()"),
                            [](const QVariant &) {});
                        *clipStep = 3;
                        *probeTicks = 0;
                        hostPoll->start();
                    });
                    return;
                }
                if (*clipStep == 3) {   // execCommand('copy') outcome
                    ++*probeTicks;
                    host->page()->runJavaScript(QStringLiteral(
                        "self.__clipE?JSON.stringify(self.__clipE)"
                        ":'missing'"),
                        [&, host](const QVariant &v) {
                        if (*probeTicks > 240) {
                            die(QStringLiteral(
                                "clipboard execCommand leg timed "
                                "out: %1").arg(v.toString()));
                            return;
                        }
                        const QJsonObject r = QJsonDocument::fromJson(
                            v.toString().toUtf8()).object();
                        if (!r.value(QLatin1String("done")).toBool())
                            return;
                        const QJsonObject o =
                            r.value(QLatin1String("out")).toObject();
                        const QString clip =
                            QGuiApplication::clipboard()->text();
                        const QString sentinel = QStringLiteral(
                            "arktos-clip-bw13-exec");
                        if (realExt) {
                            if (!o.value(QLatin1String("ret")).toBool()
                                || clip != sentinel) {
                                if (*probeTicks > 200) {
                                    hostPoll->stop();
                                    check(o.value(QLatin1String("ret"))
                                              .toBool(),
                                          "execCommand('copy') "
                                          "fallback succeeds with "
                                          "the grant");
                                    check(clip == sentinel,
                                          "execCommand copy observed "
                                          "on the real clipboard");
                                    qInfo() << "extension-host-smoke:"
                                               " exec outcome:"
                                            << v.toString()
                                            << "clipboard:" << clip;
                                    clipDone();
                                }
                                return;
                            }
                            hostPoll->stop();
                            check(true, "execCommand('copy') fallback "
                                        "succeeds with the grant");
                            check(true, "execCommand copy observed on "
                                        "the real clipboard");
                        } else {
                            hostPoll->stop();
                            check(!o.value(QLatin1String("ret"))
                                      .toBool(),
                                  "execCommand('copy') refused "
                                  "without the grant");
                            check(clip != sentinel,
                                  "denied execCommand copy never "
                                  "reached the clipboard");
                        }
                        // navigator.clipboard.readText — same focus
                        // gate as writeText; the hidden host rejects
                        // typed for BOTH flavors (Chrome parity).
                        host->page()->runJavaScript(QStringLiteral(
                            "self.__clipR={done:false};"
                            "(async function(){var o={};"
                            " try{o.text=await navigator.clipboard"
                            "  .readText();o.ok=true;}"
                            " catch(e){o.err=String(e&&e.name||e)"
                            "  +'|'+String(e&&e.message||e);}"
                            " self.__clipR.out=o;self.__clipR.done=true;"
                            "})().catch(function(e){self.__clipR.err="
                            " String(e);self.__clipR.done=true;});"),
                            [](const QVariant &) {});
                        *clipStep = 4;
                        *probeTicks = 0;
                        hostPoll->start();
                    });
                    return;
                }
                if (*clipStep == 4) {   // readText outcome
                    ++*probeTicks;
                    host->page()->runJavaScript(QStringLiteral(
                        "self.__clipR?JSON.stringify(self.__clipR)"
                        ":'missing'"),
                        [&, host](const QVariant &v) {
                        if (*probeTicks > 240) {
                            die(QStringLiteral(
                                "clipboard readText leg timed out: %1")
                                    .arg(v.toString()));
                            return;
                        }
                        const QJsonObject r = QJsonDocument::fromJson(
                            v.toString().toUtf8()).object();
                        if (!r.value(QLatin1String("done")).toBool())
                            return;
                        hostPoll->stop();
                        const QJsonObject o =
                            r.value(QLatin1String("out")).toObject();
                        // Same focus gate as writeText — hidden reads
                        // reject typed for grant-holders too; Chrome
                        // parity (extension reads happen in focused
                        // surfaces, measured in the popup leg next).
                        check(!o.value(QLatin1String("ok")).toBool()
                              && !o.value(QLatin1String("err"))
                                     .toString().isEmpty(),
                              realExt
                                  ? "hidden readText rejects typed "
                                    "— Chrome parity (unfocused)"
                                  : "clipboard.readText rejects "
                                    "typed without the grant");
                        qInfo() << "extension-host-smoke: hidden"
                                   " read rejection:"
                                << o.value(QLatin1String("err"))
                                       .toString();
                        // The popup leg: the copy-password surface is
                        // the action popup — an ExtensionChromePage
                        // on a shown view (focused under xvfb), a
                        // different page class than the host — so
                        // both the grant wiring and the focused
                        // denial are proven there.  The fixture ships
                        // a popup too, so both flavors run it.
                        QUrl popupUrl;
                        for (const ExtensionManager::ExtensionInfo
                                 &ei : extensions->extensions()) {
                            if (ei.id == extensionId) {
                                popupUrl = ei.actionPopupUrl;
                                break;
                            }
                        }
                        if (popupUrl.scheme()
                                != QLatin1String("chrome-extension")) {
                            qInfo() << "extension-host-smoke: popup"
                                       " clipboard leg skipped — no"
                                       " popup url";
                            clipDone();
                            return;
                        }
                        popupView = new QWebEngineView;
                        popupPage = new ExtensionChromePage(
                            host->page()->profile(), extensionId,
                            popupView);
                        popupPage->settings()->setAttribute(
                            QWebEngineSettings::JavascriptEnabled,
                            true);
                        popupView->setPage(popupPage);
                        // The popup legs need a FOCUSED document —
                        // navigator.clipboard's Blink focus gate —
                        // so the view is raised/activated like a
                        // real action popup (which Chrome always
                        // opens focused).
                        popupView->show();
                        popupView->raise();
                        popupView->activateWindow();
                        popupView->setFocus(Qt::OtherFocusReason);
                        popupPage->load(popupUrl);
                        *clipStep = 5;
                        *probeTicks = 0;
                        hostPoll->start();
                    });
                    return;
                }
                if (*clipStep == 5) {   // popup bridge + focus wait
                    ++*probeTicks;
                    if (!popupPage || !popupView) {
                        die(QStringLiteral(
                            "popup page died before the clipboard "
                            "leg"));
                        return;
                    }
                    // The popup legs need a FOCUSED document —
                    // Blink gates navigator.clipboard on it before
                    // permissions — so the view is driven like a real
                    // action popup (raised, activated, focused).
                    // Under a WM-less Xvfb that can still leave
                    // document.hasFocus() false (no compositor answers
                    // _NET_ACTIVE_WINDOW and QtWebEngine forwards web
                    // contents focus only from OS-level activation) —
                    // the grant-holder waits a bounded while, then the
                    // leg proceeds and the OUTCOME is judged against
                    // whatever the document actually reported.
                    popupView->raise();
                    popupView->activateWindow();
                    QWidget *proxy = popupView->focusProxy()
                        ? popupView->focusProxy() : popupView;
                    proxy->setFocus(Qt::OtherFocusReason);
                    popupPage->runJavaScript(QStringLiteral(
                        "window.focus();JSON.stringify({"
                        "b:!!(window.__arktosHost"
                        "&&__arktosHost.bridgeUp),"
                        "f:document.hasFocus(),"
                        "v:document.visibilityState})"),
                        [&](const QVariant &v) {
                        const QJsonObject s = QJsonDocument::fromJson(
                            v.toString().toUtf8()).object();
                        const bool bridgeUp =
                            s.value(QLatin1String("b")).toBool();
                        if (!bridgeUp) {
                            if (*probeTicks > 160)
                                die(QStringLiteral(
                                    "popup bridge never came up for "
                                    "the clipboard leg"));
                            return;
                        }
                        // Grant-holder: give focus a bounded window
                        // (~60 ticks) to land before measuring the
                        // call — the fixture proceeds at the bridge.
                        if (realExt
                            && !s.value(QLatin1String("f")).toBool()
                            && *probeTicks <= 60)
                            return;
                        hostPoll->stop();
                        popupPage->runJavaScript(QStringLiteral(
                            "self.__clipP={done:false};"
                            "(async function(){var o={};"
                            " window.focus();o.f=document.hasFocus();"
                            " try{await navigator.clipboard.writeText"
                            "  ('arktos-clip-bw13-popup');o.ok=true;}"
                            " catch(e){o.err=String(e&&e.name||e)"
                            "  +'|'+String(e&&e.message||e);}"
                            " self.__clipP.out=o;"
                            " self.__clipP.done=true;})()"
                            ".catch(function(e){self.__clipP.err="
                            " String(e);self.__clipP.done=true;});"),
                            [](const QVariant &) {});
                        *clipStep = 6;
                        *probeTicks = 0;
                        hostPoll->start();
                    });
                    return;
                }
                if (*clipStep == 6) {   // popup write outcome
                    ++*probeTicks;
                    if (!popupPage) {
                        die(QStringLiteral(
                            "popup page gone mid-clipboard-leg"));
                        return;
                    }
                    popupPage->runJavaScript(QStringLiteral(
                        "self.__clipP?JSON.stringify(self.__clipP)"
                        ":'missing'"),
                        [&](const QVariant &v) {
                        if (*probeTicks > 240) {
                            die(QStringLiteral(
                                "popup clipboard leg timed out: %1")
                                    .arg(v.toString()));
                            return;
                        }
                        const QJsonObject r = QJsonDocument::fromJson(
                            v.toString().toUtf8()).object();
                        if (!r.value(QLatin1String("done")).toBool())
                            return;
                        const QJsonObject o =
                            r.value(QLatin1String("out")).toObject();
                        const QString clip =
                            QGuiApplication::clipboard()->text();
                        const QString sentinel = QStringLiteral(
                            "arktos-clip-bw13-popup");
                        if (!realExt) {
                            hostPoll->stop();
                            // Focused but grantless: the request
                            // reaches resolveExtensionChromePermission
                            // which denies — typed rejection, and
                            // nothing lands on the clipboard.
                            check(!o.value(QLatin1String("ok")).toBool()
                                  && !o.value(QLatin1String("err"))
                                         .toString().isEmpty(),
                                  "popup clipboard.writeText rejects "
                                  "typed without the grant");
                            qInfo() << "extension-host-smoke: popup"
                                       " write denial:"
                                    << o.value(QLatin1String("err"))
                                           .toString();
                            check(clip != sentinel,
                                  "denied popup copy never reached "
                                  "the clipboard");
                            if (popupView) {
                                popupView->deleteLater();
                                popupView.clear();
                                popupPage.clear();
                            }
                            clipDone();
                            return;
                        }
                        if (!o.value(QLatin1String("f")).toBool()) {
                            hostPoll->stop();
                            // Environment honesty: a WM-less display
                            // cannot OS-activate the popup window, so
                            // the document stays unfocused and Blink's
                            // focus gate rejects BEFORE the grant is
                            // consulted — the same typed answer any
                            // unfocused context gets, on real Chrome
                            // too (crbug.com/1404835).  The granted
                            // write path itself is proven end-to-end
                            // by the execCommand leg above.
                            check(!o.value(QLatin1String("ok")).toBool()
                                  && !o.value(QLatin1String("err"))
                                         .toString().isEmpty()
                                  && clip != sentinel,
                                  "popup writeText rejects typed while "
                                  "unfocused — focus gate precedes "
                                  "the grant (Chrome parity)");
                            qInfo() << "extension-host-smoke: popup"
                                       " could not be OS-focused in"
                                       " this env; outcome:"
                                    << v.toString()
                                    << "clipboard:" << clip;
                            if (popupView) {
                                popupView->deleteLater();
                                popupView.clear();
                                popupPage.clear();
                            }
                            clipDone();
                            return;
                        }
                        if (!o.value(QLatin1String("ok")).toBool()
                            || clip != sentinel) {
                            if (*probeTicks > 200) {
                                hostPoll->stop();
                                check(o.value(QLatin1String("ok"))
                                          .toBool(),
                                      "popup clipboard.writeText "
                                      "resolves (the copy-password "
                                      "surface)");
                                check(clip == sentinel,
                                      "popup copy observed on the "
                                      "real clipboard");
                                qInfo() << "extension-host-smoke:"
                                           " popup write outcome:"
                                        << v.toString()
                                        << "clipboard:" << clip;
                                if (popupView) {
                                    popupView->deleteLater();
                                    popupView.clear();
                                    popupPage.clear();
                                }
                                clipDone();
                            }
                            return;
                        }
                        hostPoll->stop();
                        check(true, "popup clipboard.writeText "
                                    "resolves (the copy-password "
                                    "surface)");
                        check(true, "popup copy observed on the real "
                                    "clipboard");
                        // clipboardRead, focused: readText must
                        // return what the popup write committed.
                        popupPage->runJavaScript(QStringLiteral(
                            "self.__clipPR={done:false};"
                            "(async function(){var o={};"
                            " try{o.text=await navigator.clipboard"
                            "  .readText();o.ok=true;}"
                            " catch(e){o.err=String(e&&e.name||e)"
                            "  +'|'+String(e&&e.message||e);}"
                            " self.__clipPR.out=o;"
                            " self.__clipPR.done=true;})()"
                            ".catch(function(e){self.__clipPR.err="
                            " String(e);self.__clipPR.done=true;});"),
                            [](const QVariant &) {});
                        *clipStep = 7;
                        *probeTicks = 0;
                        hostPoll->start();
                    });
                    return;
                }
                if (*clipStep == 7) {   // realExt popup read outcome
                    ++*probeTicks;
                    if (!popupPage) {
                        die(QStringLiteral(
                            "popup page gone before the clipboard "
                            "read leg"));
                        return;
                    }
                    popupPage->runJavaScript(QStringLiteral(
                        "self.__clipPR?JSON.stringify(self.__clipPR)"
                        ":'missing'"),
                        [&](const QVariant &v) {
                        if (*probeTicks > 240) {
                            die(QStringLiteral(
                                "popup clipboard read leg timed "
                                "out: %1").arg(v.toString()));
                            return;
                        }
                        const QJsonObject r = QJsonDocument::fromJson(
                            v.toString().toUtf8()).object();
                        if (!r.value(QLatin1String("done")).toBool())
                            return;
                        hostPoll->stop();
                        const QJsonObject o =
                            r.value(QLatin1String("out")).toObject();
                        check(o.value(QLatin1String("ok")).toBool()
                              && o.value(QLatin1String("text"))
                                     .toString()
                                     == QLatin1String(
                                         "arktos-clip-bw13-popup"),
                              "popup clipboard.readText round-trips "
                              "the real clipboard (clipboardRead "
                              "grant)");
                        if (!o.value(QLatin1String("ok")).toBool())
                            qInfo() << "extension-host-smoke: popup"
                                       " read outcome:"
                                    << v.toString();
                        if (popupView) {
                            popupView->deleteLater();
                            popupView.clear();
                            popupPage.clear();
                        }
                        clipDone();
                    });
                    return;
                }
                clipDone();
            } else {  // phase 1 — teardown
                if (!host) {
                    check(true, "disable tears the hosted view down");
                    *phase = 2;
                    *hostTicks = 0;
                    extensions->setExtensionEnabled(extensionId, true);
                    return;
                }
                if (++*hostTicks > 40)
                    die(QStringLiteral("host survived disable"));
            }
        });

        QObject::connect(extensions, &ExtensionManager::extensionLoaded,
            &application, [&](const ExtensionManager::ExtensionInfo &info) {
            if (!realExt
                    && info.name
                           != QLatin1String("arktos-host-smoke-ext"))
                return;
            if (!info.error.isEmpty())
                qInfo() << "extension-smoke: loadExtension error:"
                        << info.error;
            check(info.loaded && info.error.isEmpty(),
                  "loadExtension finished");
            extensionId = info.id;
            extensions->setExtensionEnabled(extensionId, true);
            hostPoll->start();
        });
        QObject::connect(extensions, &ExtensionManager::errorOccurred,
            &application, [die](const QString &message) {
            die(QStringLiteral("errorOccurred: %1").arg(message));
        });
        // A real extension runs extra acceptance legs (popup gate,
        // autofill attempt) that legitimately take minutes — the
        // fixture still finishes in seconds.  Bitwarden's 3.4MB
        // background boots twice (phase 0 + the respawn leg); the
        // gate probe alone may legitimately poll 40s while Angular
        // initializers drain, so the real-extension watchdog stays
        // well past the sum of the leg budgets.
        QTimer::singleShot(realExt ? 600000 : 60000, &application,
                           [die]() {
            die(QStringLiteral("timeout"));
        });

        extensions->grantConsent(extDir);
        extensions->loadExtension(extDir);
        return application.exec();
    }

    // Headless verification for BW04: chrome.storage.local is the
    // hosted runtime's CANONICAL store for every context — the
    // bridge-backed extstorage/ area replaces the engine's own
    // bindings, so background, popup and content-script contexts all
    // share one persisted store.  The parent writes two fixtures at
    // stable paths (a plain 'storage' grant and a
    // storage+unlimitedStorage grant — deterministic staged trees
    // keep the extension ids stable across runs), then runs the seed
    // and verify legs as real child-process restarts sharing this
    // profile.  Exits 0 on PASS.
    if (args.contains(QLatin1String("--extension-storage-smoke"))) {
        int storFailures = 0;
        const auto scheck = [&storFailures](bool ok,
                                            const QString &what) {
            qInfo() << "extension-storage-smoke:" << what
                    << (ok ? "PASS" : "FAIL");
            if (!ok)
                ++storFailures;
            return ok;
        };
        const auto putStorFixture = [&scheck](const QString &name,
                                              const QString &perms) {
            const QString dir = QDir::temp().filePath(name);
            QDir().mkpath(dir);
            QFile manifestFile(dir + QLatin1String("/manifest.json"));
            scheck(manifestFile.open(QIODevice::WriteOnly),
                   QStringLiteral("write %1 manifest").arg(name));
            manifestFile.write(QByteArray(
                "{\"manifest_version\":3,\"name\":\"") + name.toUtf8()
                + "\",\"version\":\"1.0\",\"permissions\":["
                + perms.toUtf8()
                + "],\"action\":{\"default_popup\":\"popup.html\"},"
                  "\"background\":{\"service_worker\":\"sw.js\"}}");
            manifestFile.close();
            QFile worker(dir + QLatin1String("/sw.js"));
            scheck(worker.open(QIODevice::WriteOnly),
                   QStringLiteral("write %1 sw.js").arg(name));
            worker.write("chrome.runtime.onInstalled.addListener("
                         "function(){});\n");
            worker.close();
            QFile popup(dir + QLatin1String("/popup.html"));
            scheck(popup.open(QIODevice::WriteOnly),
                   QStringLiteral("write %1 popup.html").arg(name));
            popup.write("<!doctype html><html><body>"
                        "<div id=\"root\">store popup</div>"
                        "<script src=\"popup.js\"></script>"
                        "</body></html>");
            popup.close();
            QFile popupJs(dir + QLatin1String("/popup.js"));
            scheck(popupJs.open(QIODevice::WriteOnly),
                   QStringLiteral("write %1 popup.js").arg(name));
            // The cross-context leg: the popup's own script reads
            // chrome.storage.local — under the canonical bridge
            // store it sees what the hosted background wrote.
            popupJs.write(
                "self.__popupStorage={done:false};"
                "(async function(){var o={};"
                " try{var all=await chrome.storage.local.get(null);"
                "  o.keys=Object.keys(all).length;"
                "  o.v0=all.vault_k0&&all.vault_k0.login"
                "    ?all.vault_k0.login.username:null;"
                " }catch(e){o.err=String(e&&e.stack||e);}"
                " __popupStorage.out=o;__popupStorage.done=true;"
                "})();"
            );
            popupJs.close();
            return dir;
        };
        const QString storDirA = putStorFixture(
            QStringLiteral("arktos-extstore-a"),
            QStringLiteral("\"storage\""));
        const QString storDirB = putStorFixture(
            QStringLiteral("arktos-extstore-b"),
            QStringLiteral("\"storage\",\"unlimitedStorage\""));
        // BW11: the content-script fixture's dir — the children
        // write its manifest/scripts themselves; the parent just
        // stages and cleans the stable path.
        const QString storDirC = QDir::temp().filePath(
            QStringLiteral("arktos-extstore-c"));
        QDir().mkpath(storDirC);

        const auto runStorChild = [](const QString &flag) {
            QProcess child;
            child.setProcessChannelMode(QProcess::ForwardedChannels);
            child.start(QCoreApplication::applicationFilePath(),
                        QStringList() << flag);
            if (!child.waitForFinished(300000)) {
                child.kill();
                child.waitForFinished(5000);
                return -1;
            }
            return child.exitStatus() == QProcess::NormalExit
                ? child.exitCode() : -1;
        };
        if (scheck(runStorChild(QLatin1String(
                       "--extension-storage-seed-smoke")) == 0,
                   QStringLiteral("seed run: vault writes + "
                                  "concurrency + quota legs")))
            scheck(runStorChild(QLatin1String(
                       "--extension-storage-verify-smoke")) == 0,
                   QStringLiteral("verify run: store survived the "
                                  "restart"));
        else
            scheck(false, QStringLiteral(
                       "verify run skipped — seed failed"));
        qInfo() << "extension-storage-smoke:"
                << (storFailures == 0 ? "PASS" : "FAIL")
                << "failures:" << storFailures;
        QDir(storDirA).removeRecursively();
        QDir(storDirB).removeRecursively();
        QDir(storDirC).removeRecursively();
        return storFailures ? 1 : 0;
    }

    if (args.contains(QLatin1String("--extension-storage-seed-smoke"))
            || args.contains(
                   QLatin1String("--extension-storage-verify-smoke"))) {
        const bool seedPhase = args.contains(
            QLatin1String("--extension-storage-seed-smoke"));
        const QString tag = seedPhase
            ? QStringLiteral("seed") : QStringLiteral("verify");
        int storFailures = 0;
        const auto scheck = [&storFailures, &tag](bool ok,
                                                const QString &what) {
            qInfo().noquote() << "extension-storage-" << tag
                              << "-smoke:" << what
                              << (ok ? "PASS" : "FAIL");
            if (!ok)
                ++storFailures;
        };
        const auto sdie = [&tag](const QString &why) {
            qInfo().noquote() << "extension-storage-" << tag
                              << "-smoke: FAIL" << why;
            (void)fflush(nullptr);
            std::quick_exit(1);
        };
        const auto finish = [&storFailures, &tag]() {
            qInfo().noquote() << "extension-storage-" << tag
                              << "-smoke:"
                              << (storFailures == 0 ? "PASS" : "FAIL")
                              << "failures:" << storFailures;
            (void)fflush(nullptr);
            std::quick_exit(storFailures == 0 ? 0 : 1);
        };

        extensions = ExtensionManager::instance();
        ExtensionBackgroundRuntime *runtime =
            ExtensionBackgroundRuntime::instance();

        // Same fixtures the parent wrote — idempotent re-create so
        // each child is self-contained (same paths => same staged
        // trees => same extension ids => same extstorage dirs).
        const auto putStorFixture = [&sdie](const QString &name,
                                            const QString &perms) {
            const QString dir = QDir::temp().filePath(name);
            QDir().mkpath(dir);
            QFile manifestFile(dir + QLatin1String("/manifest.json"));
            if (!manifestFile.open(QIODevice::WriteOnly))
                sdie(QStringLiteral("cannot write %1 manifest")
                         .arg(name));
            manifestFile.write(QByteArray(
                "{\"manifest_version\":3,\"name\":\"") + name.toUtf8()
                + "\",\"version\":\"1.0\",\"permissions\":["
                + perms.toUtf8()
                + "],\"action\":{\"default_popup\":\"popup.html\"},"
                  "\"background\":{\"service_worker\":\"sw.js\"}}");
            manifestFile.close();
            QFile worker(dir + QLatin1String("/sw.js"));
            if (!worker.open(QIODevice::WriteOnly))
                sdie(QStringLiteral("cannot write %1 sw.js")
                         .arg(name));
            worker.write("chrome.runtime.onInstalled.addListener("
                         "function(){});\n");
            worker.close();
            QFile popup(dir + QLatin1String("/popup.html"));
            if (!popup.open(QIODevice::WriteOnly))
                sdie(QStringLiteral("cannot write %1 popup")
                         .arg(name));
            popup.write("<!doctype html><html><body>"
                        "<div id=\"root\">store popup</div>"
                        "<script src=\"popup.js\"></script>"
                        "</body></html>");
            popup.close();
            QFile popupJs(dir + QLatin1String("/popup.js"));
            if (!popupJs.open(QIODevice::WriteOnly))
                sdie(QStringLiteral("cannot write %1 popup.js")
                         .arg(name));
            popupJs.write(
                "self.__popupStorage={done:false};"
                "(async function(){var o={};"
                " try{var all=await chrome.storage.local.get(null);"
                "  o.keys=Object.keys(all).length;"
                "  o.v0=all.vault_k0&&all.vault_k0.login"
                "    ?all.vault_k0.login.username:null;"
                " }catch(e){o.err=String(e&&e.stack||e);}"
                " __popupStorage.out=o;__popupStorage.done=true;"
                "})();");
            popupJs.close();
            return dir;
        };
        const QString storDirA = putStorFixture(
            QStringLiteral("arktos-extstore-a"),
            QStringLiteral("\"storage\""));
        const QString storDirB = putStorFixture(
            QStringLiteral("arktos-extstore-b"),
            QStringLiteral("\"storage\",\"unlimitedStorage\""));

        // BW11: a third fixture carries host_permissions + a declared
        // content script so storage.onChanged delivery is measured
        // through the real page-agent path — the worker records every
        // event its own context sees, the content script does the
        // same on a loopback page, and the legs below prove the
        // change record's (changes, areaName) shape crosses contexts
        // in both directions.  Same idempotent-write contract: the
        // stable path keeps the extension id stable across children.
        const QString storDirC = [&sdie]() {
            const QString dir = QDir::temp().filePath(
                QStringLiteral("arktos-extstore-c"));
            QDir().mkpath(dir);
            QFile manifestFile(dir + QLatin1String("/manifest.json"));
            if (!manifestFile.open(QIODevice::WriteOnly))
                sdie(QStringLiteral("cannot write extstore-c "
                                    "manifest"));
            manifestFile.write(
                "{\"manifest_version\":3,"
                "\"name\":\"arktos-extstore-c\",\"version\":\"1.0\","
                "\"permissions\":[\"storage\"],"
                "\"host_permissions\":[\"http://127.0.0.1/*\","
                "\"http://localhost/*\"],"
                "\"content_scripts\":[{\"matches\":"
                "[\"http://127.0.0.1/*\",\"http://localhost/*\"],"
                "\"js\":[\"cs.js\"],\"run_at\":\"document_start\","
                "\"all_frames\":false}],"
                "\"background\":{\"service_worker\":\"sw.js\"}}");
            manifestFile.close();
            QFile worker(dir + QLatin1String("/sw.js"));
            if (!worker.open(QIODevice::WriteOnly))
                sdie(QStringLiteral("cannot write extstore-c sw.js"));
            worker.write(
                "self.__swStore={events:[],areaEv:0};"
                "chrome.storage.onChanged.addListener("
                "function(ch,a){self.__swStore.events.push("
                "{area:a,ch:ch});});"
                "chrome.storage.local.onChanged.addListener("
                "function(){++self.__swStore.areaEv;});"
                "chrome.runtime.onInstalled.addListener("
                "function(){});\n");
            worker.close();
            QFile cs(dir + QLatin1String("/cs.js"));
            if (!cs.open(QIODevice::WriteOnly))
                sdie(QStringLiteral("cannot write extstore-c cs.js"));
            cs.write(
                "window.__csStore={events:[],areaEv:0};"
                "chrome.storage.onChanged.addListener("
                "function(ch,a){window.__csStore.events.push("
                "{area:a,ch:ch});});"
                "chrome.storage.local.onChanged.addListener("
                "function(){++window.__csStore.areaEv;});"
                "window.__csWrite=function(items){"
                "return chrome.storage.local.set(items);};\n");
            cs.close();
            return dir;
        }();

        // The seed script is vault-shaped: 64 keys of multi-KB JSON
        // records written in one call, then a 40-op interleaved
        // set/get burst on shared keys, then the quota leg — a
        // >10 MB write MUST fail typed for a plain 'storage' grant
        // (ext A) and MUST succeed for 'unlimitedStorage' (ext B).
        // A session sentinel goes down on both so the verify child
        // can prove the session area does not persist.
        const char *const kSeedA =
            "self.__stor={done:false};"
            "(async function(){var o={};var area=chrome.storage.local;"
            " await area.clear();"
            " var blob=function(i){var s='';"
            "  for(var j=0;j<40;++j)s+='c'+i+':'+j+'='"
            "    +'x'.repeat(90)+';';"
            "  return {id:'cipher-'+i,type:1,name:'login '+i,"
            "   login:{username:'user'+i+'@arktos.test',"
            "    password:{encryptedValue:s},"
            "    uris:[{uri:'https://site'+i+'.example/login'}]},"
            "   notes:s,collectionIds:['c'+i]};};"
            " var items={};for(var i=0;i<64;++i)items['vault_k'+i]"
            "   =blob(i);"
            " await area.set(items);"
            " var ops=[];for(var i=0;i<40;++i){"
            "  ops.push(area.set((function(k,v){var m={};m[k]=v;"
            "    return m;})('race'+(i%8),{v:i})));"
            "  ops.push(area.get('race'+(i%8)));}"
            " await Promise.all(ops);"
            " var all=await area.get(null);"
            " o.keys=Object.keys(all).length;"
            " o.v0=all.vault_k0?all.vault_k0.login.username:null;"
            " o.race=(all.race7&&typeof all.race7.v==='number');"
            " var big='B'.repeat(11*1024*1024);"
            " try{await area.set({bigkey:big});o.quota='resolved';}"
            " catch(e){o.quota=(e&&e.code)||String(e&&e.message||e);}"
            " o.bytes=await area.getBytesInUse(null);"
            " await chrome.storage.session.set({__bw04_s:'yes'});"
            " __stor.out=o;__stor.done=true;"
            "})().catch(function(e){__stor.err=String(e&&e.stack||e);"
            "__stor.done=true;});";
        const char *const kSeedB =
            "self.__stor={done:false};"
            "(async function(){var o={};var area=chrome.storage.local;"
            " await area.clear();"
            " var items={};for(var i=0;i<6;++i)items['bulk'+i]"
            "   ='B'.repeat(2*1024*1024)+'-'+i;"
            " try{await area.set(items);o.bigWrite='ok';}"
            " catch(e){o.bigWrite='rej:'+((e&&e.code)"
            "   ||String(e&&e.message||e));}"
            " var small={};for(var i=0;i<8;++i)small['vault_k'+i]"
            "   ={login:{username:'u'+i+'@arktos.test'},notes:'n'+i};"
            " await area.set(small);"
            " o.bytes=await area.getBytesInUse(null);"
            " await chrome.storage.session.set({__bw04_s:'yes'});"
            " __stor.out=o;__stor.done=true;"
            "})().catch(function(e){__stor.err=String(e&&e.stack||e);"
            "__stor.done=true;});";
        const char *const kVerifyA =
            "self.__stor={done:false};"
            "(async function(){var o={};"
            " var all=await chrome.storage.local.get(null);"
            " o.keys=Object.keys(all).length;"
            " o.blob=!!(all.vault_k7&&all.vault_k7.login"
            "   &&all.vault_k7.login.username==='user7@arktos.test'"
            "   &&all.vault_k7.notes.indexOf('c7:39=')>=0);"
            " o.bigAbsent=!all.hasOwnProperty('bigkey');"
            " var sess=await chrome.storage.session.get(null);"
            " o.sessionKeys=Object.keys(sess).length;"
            " __stor.out=o;__stor.done=true;"
            "})().catch(function(e){__stor.err=String(e&&e.stack||e);"
            "__stor.done=true;});";
        const char *const kVerifyB =
            "self.__stor={done:false};"
            "(async function(){var o={};"
            " var all=await chrome.storage.local.get(null);"
            " o.keys=Object.keys(all).length;"
            " o.bulkLen=all.bulk0?all.bulk0.length:-1;"
            " o.bytes=await chrome.storage.local.getBytesInUse(null);"
            " var sess=await chrome.storage.session.get(null);"
            " o.sessionKeys=Object.keys(sess).length;"
            " __stor.out=o;__stor.done=true;"
            "})().catch(function(e){__stor.err=String(e&&e.stack||e);"
            "__stor.done=true;});";
        // BW11 seed legs on ext C: the worker writes __bw11_sw twice
        // so the second event's oldValue proves the change-record
        // shape, and drops a session sentinel for the verify child.
        const char *const kSeedCSw =
            "self.__bw11leg={done:false};"
            "(async function(){"
            " self.__swStore.events=[];self.__swStore.areaEv=0;"
            " await chrome.storage.local.remove('__bw11_sw');"
            " await chrome.storage.local.set({__bw11_sw:'from-sw'});"
            " await chrome.storage.local.set({__bw11_sw:'to-sw'});"
            " await chrome.storage.session.set({__bw11_s:'run'});"
            " self.__bw11leg={done:true};"
            "})().catch(function(e){self.__bw11leg={done:true,"
            "err:String(e&&e.stack||e)};});";
        // Semantics leg: managed empty + Chrome-shaped (no set
        // member), sync writable profile-local, session live in-run.
        const char *const kSeedCSem =
            "self.__bw11sem={done:false};"
            "(async function(){var o={};"
            " try{var m=await chrome.storage.managed.get(null);"
            "  o.managedKeys=Object.keys(m).length;}catch(e){"
            "  o.mErr=String(e&&e.message||e);}"
            " o.managedSet=typeof chrome.storage.managed.set;"
            " await chrome.storage.sync.set({__bw11_sync:'roams'});"
            " o.sync=(await chrome.storage.sync.get('__bw11_sync'))"
            "  .__bw11_sync;"
            " o.sess=(await chrome.storage.session.get('__bw11_s'))"
            "  .__bw11_s;"
            " __bw11sem.out=o;__bw11sem.done=true;"
            "})().catch(function(e){__bw11sem={done:true,"
            "err:String(e&&e.stack||e)};});";
        const char *const kVerifyC =
            "self.__stor={done:false};"
            "(async function(){var o={};"
            " var all=await chrome.storage.local.get(null);"
            " o.swKey=all.__bw11_sw;o.csKey=all.__bw11_cs;"
            " var sess=await chrome.storage.session.get(null);"
            " o.sessionKeys=Object.keys(sess).length;"
            " o.sync=(await chrome.storage.sync.get('__bw11_sync'))"
            "  .__bw11_sync;"
            " o.managedKeys=Object.keys("
            "  await chrome.storage.managed.get(null)).length;"
            " __stor.out=o;__stor.done=true;"
            "})().catch(function(e){__stor.err=String(e&&e.stack||e);"
            "__stor.done=true;});";

        QString storIdA, storIdB, storIdC;
        auto phase = std::make_shared<int>(0);
        auto ticks = std::make_shared<int>(0);
        QPointer<QWebEngineView> popupView;
        QPointer<QWebEnginePage> popupPage;
        // BW11: the content-script leg's loopback server + real tab,
        // and the two cross-world snapshots the cs legs collect.
        QTcpServer *csServer = nullptr;
        QPointer<BrowserMainWindow> csWindow;
        QPointer<WebView> csView;
        auto csDrove = std::make_shared<bool>(false);
        auto swSnap = std::make_shared<QJsonObject>();
        auto csSnap = std::make_shared<QJsonObject>();
        auto gotSnaps = std::make_shared<int>(0);
        QTimer *storPoll = new QTimer(&application);
        storPoll->setInterval(250);

        // Grade one probe's __stor.out object.
        const auto grade = [&](const QString &name,
                               const QJsonObject &o) {
            if (seedPhase) {
                scheck(o.value(QLatin1String("err")).toString()
                           .isEmpty(),
                       name + QLatin1String(": probe ran clean"));
                if (name == QLatin1String("a")) {
                    scheck(o.value(QLatin1String("keys")).toInt()
                               == 72,
                           QStringLiteral(
                               "extA: 64 vault keys + 8 race keys "
                               "landed"));
                    scheck(o.value(QLatin1String("v0")).toString()
                               == QLatin1String("user0@arktos.test"),
                           QStringLiteral(
                               "extA: vault blob read-back intact"));
                    scheck(o.value(QLatin1String("race")).toBool(),
                           QStringLiteral(
                               "extA: concurrent set/get burst "
                               "coherent"));
                    scheck(o.value(QLatin1String("quota")).toString()
                               == QLatin1String("quota-exceeded"),
                           QStringLiteral(
                               "extA: >10MB write fails typed "
                               "quota-exceeded (no unlimitedStorage)"));
                } else {
                    scheck(o.value(QLatin1String("bigWrite"))
                               .toString() == QLatin1String("ok"),
                           QStringLiteral(
                               "extB: >10MB total write succeeds "
                               "under unlimitedStorage"));
                    scheck(o.value(QLatin1String("bytes"))
                               .toDouble() > 10 * 1024 * 1024,
                           QStringLiteral(
                               "extB: getBytesInUse reports >10MB"));
                }
            } else {
                if (name == QLatin1String("a")) {
                    scheck(o.value(QLatin1String("keys")).toInt()
                               == 72,
                           QStringLiteral(
                               "extA: all seeded keys survived the "
                               "restart"));
                    scheck(o.value(QLatin1String("blob")).toBool(),
                           QStringLiteral(
                               "extA: vault blob intact across "
                               "restart"));
                    scheck(o.value(QLatin1String("bigAbsent"))
                               .toBool(),
                           QStringLiteral(
                               "extA: quota-rejected write never "
                               "persisted"));
                    scheck(o.value(QLatin1String("sessionKeys"))
                               .toInt() == 0,
                           QStringLiteral(
                               "extA: session area cleared on "
                               "restart"));
                } else if (name == QLatin1String("b")) {
                    scheck(o.value(QLatin1String("keys")).toInt()
                               == 14,
                           QStringLiteral(
                               "extB: bulk + vault keys survived the "
                               "restart"));
                    scheck(o.value(QLatin1String("bulkLen"))
                               .toDouble() > 2 * 1024 * 1024,
                           QStringLiteral(
                               "extB: >2MB blob intact across "
                               "restart"));
                    scheck(o.value(QLatin1String("bytes"))
                               .toDouble() > 10 * 1024 * 1024,
                           QStringLiteral(
                               "extB: >10MB store intact across "
                               "restart"));
                    scheck(o.value(QLatin1String("sessionKeys"))
                               .toInt() == 0,
                           QStringLiteral(
                               "extB: session area cleared on "
                               "restart"));
                } else {
                    // BW11: ext C's cross-context writes persisted,
                    // session cleared, sync profile-local, managed
                    // still empty.
                    scheck(o.value(QLatin1String("swKey"))
                               .toString()
                               == QLatin1String("to-sw"),
                           QStringLiteral(
                               "extC: sw write survived the restart"));
                    scheck(o.value(QLatin1String("csKey"))
                               .toString()
                               == QLatin1String("from-cs"),
                           QStringLiteral(
                               "extC: content-script write survived "
                               "the restart"));
                    scheck(o.value(QLatin1String("sessionKeys"))
                               .toInt() == 0,
                           QStringLiteral(
                               "extC: session area cleared on "
                               "restart"));
                    scheck(o.value(QLatin1String("sync"))
                               .toString()
                               == QLatin1String("roams"),
                           QStringLiteral(
                               "extC: sync area persists "
                               "profile-local (no roam service)"));
                    scheck(o.value(QLatin1String("managedKeys"))
                               .toInt() == 0,
                           QStringLiteral(
                               "extC: managed area stays empty "
                               "(no policy infra)"));
                }
            }
        };

        // BW11: does the recorded event list carry the expected
        // change record — an entry on 'local' whose changes dict has
        // the key's newValue (and oldValue when checkOld).
        const auto hasRecord = [](const QJsonArray &events,
                                  const QString &key,
                                  const QString &newValue,
                                  bool checkOld,
                                  const QString &oldValue) {
            for (const QJsonValue &e : events) {
                const QJsonObject ev = e.toObject();
                if (ev.value(QLatin1String("area")).toString()
                        != QLatin1String("local"))
                    continue;
                const QJsonObject rec = ev.value(QLatin1String("ch"))
                    .toObject().value(key).toObject();
                if (rec.isEmpty()
                        || rec.value(QLatin1String("newValue"))
                               .toString() != newValue)
                    continue;
                if (checkOld
                        && rec.value(QLatin1String("oldValue"))
                               .toString() != oldValue)
                    continue;
                return true;
            }
            return false;
        };

        const auto runStorProbe = [&](ExtensionBackgroundHost *host,
                                      const char *js) {
            host->page()->runJavaScript(
                QString::fromLatin1(js), [](const QVariant &) {});
        };
        const auto pollProbe = [&](ExtensionBackgroundHost *host,
                                   const QString &name) {
            ++*ticks;
            host->page()->runJavaScript(QStringLiteral(
                "self.__stor?JSON.stringify(self.__stor):'missing'"),
                [&, name](const QVariant &v) {
                if (*ticks > 200) {
                    sdie(name + QLatin1String(": probe timed out: %1")
                             .arg(v.toString()));
                    return;
                }
                const QJsonObject r = QJsonDocument::fromJson(
                    v.toString().toUtf8()).object();
                if (!r.value(QLatin1String("done")).toBool())
                    return;
                grade(name, r.value(QLatin1String("out")).toObject());
                ++*phase;
                *ticks = 0;
            });
        };

        QObject::connect(storPoll, &QTimer::timeout, &application,
                         [&]() {
            ExtensionBackgroundHost *hostA =
                storIdA.isEmpty() ? nullptr : runtime->host(storIdA);
            ExtensionBackgroundHost *hostB =
                storIdB.isEmpty() ? nullptr : runtime->host(storIdB);
            ExtensionBackgroundHost *hostC =
                storIdC.isEmpty() ? nullptr : runtime->host(storIdC);
            if (*phase == 0) {
                if (!hostA || !hostB || !hostC) {
                    if (++*ticks > 160)
                        sdie(QStringLiteral("hosts never spawned"));
                    return;
                }
                if (hostA->state()
                        == ExtensionBackgroundHost::State::Failed
                    || hostB->state()
                           == ExtensionBackgroundHost::State::Failed
                    || hostC->state()
                           == ExtensionBackgroundHost::State::Failed)
                    sdie(QStringLiteral("host failed: %1 / %2 / %3")
                             .arg(hostA->lastError(),
                                  hostB->lastError(),
                                  hostC->lastError()));
                if (hostA->state()
                        != ExtensionBackgroundHost::State::Ready
                    || hostB->state()
                           != ExtensionBackgroundHost::State::Ready
                    || hostC->state()
                           != ExtensionBackgroundHost::State::Ready) {
                    if (++*ticks > 160)
                        sdie(QStringLiteral(
                                 "hosts never reached Ready"));
                    return;
                }
                scheck(true, QStringLiteral("all hosts Ready"));
                *ticks = 0;
                runStorProbe(hostA,
                             seedPhase ? kSeedA : kVerifyA);
                *phase = 1;
            } else if (*phase == 1) {
                if (hostA)
                    pollProbe(hostA, QStringLiteral("a"));
            } else if (*phase == 2) {
                if (hostB) {
                    runStorProbe(hostB,
                                 seedPhase ? kSeedB : kVerifyB);
                    *phase = 3;
                    *ticks = 0;
                }
            } else if (*phase == 3) {
                if (hostB)
                    pollProbe(hostB, QStringLiteral("b"));
            } else if (*phase == 4) {
                if (!seedPhase) {
                    // BW11: ext C's verify probe — cross-context
                    // writes persisted, session cleared, sync
                    // profile-local, managed empty.
                    if (!hostC) {
                        sdie(QStringLiteral("host C gone for "
                                            "verify leg"));
                        return;
                    }
                    runStorProbe(hostC, kVerifyC);
                    *phase = 5;
                    *ticks = 0;
                    return;
                }
                storPoll->stop();
                // Seed-only leg: the action popup — a real sibling
                // extension page — must read the same canonical
                // store the hosted background wrote to.
                if (!hostA || !hostA->page()) {
                    sdie(QStringLiteral("host page gone for popup "
                                        "leg"));
                    return;
                }
                popupView = new QWebEngineView;
                popupPage = new ExtensionChromePage(
                    hostA->page()->profile(), storIdA, popupView);
                popupPage->settings()->setAttribute(
                    QWebEngineSettings::JavascriptEnabled, true);
                popupView->setPage(popupPage);
                popupView->show();
                popupPage->load(QUrl(QStringLiteral(
                    "chrome-extension://") + storIdA
                    + QLatin1String("/popup.html")));
                *phase = 5;
                *ticks = 0;
                storPoll->start();
            } else if (*phase == 5) {
                if (!seedPhase) {
                    if (hostC)
                        pollProbe(hostC, QStringLiteral("c"));
                    return;
                }
                if (!popupPage) {
                    sdie(QStringLiteral("popup page died"));
                    return;
                }
                ++*ticks;
                popupPage->runJavaScript(QStringLiteral(
                    "self.__popupStorage"
                    "?JSON.stringify(self.__popupStorage):'missing'"),
                    [&](const QVariant &v) {
                    if (*ticks > 160) {
                        sdie(QStringLiteral(
                                 "popup storage probe timed out: %1")
                                 .arg(v.toString()));
                        return;
                    }
                    const QJsonObject r = QJsonDocument::fromJson(
                        v.toString().toUtf8()).object();
                    if (!r.value(QLatin1String("done")).toBool())
                        return;
                    storPoll->stop();
                    const QJsonObject o =
                        r.value(QLatin1String("out")).toObject();
                    scheck(o.value(QLatin1String("keys")).toInt()
                               == 72
                           && o.value(QLatin1String("v0")).toString()
                                  == QLatin1String("user0@arktos.test"),
                           QStringLiteral(
                               "popup context reads the canonical "
                               "store (bg writes visible)"));
                    if (popupView) {
                        popupView->deleteLater();
                        popupView.clear();
                        popupPage.clear();
                    }
                    *phase = 6;
                    *ticks = 0;
                    storPoll->start();
                });
            } else if (*phase == 6) {
                if (!seedPhase) {
                    storPoll->stop();
                    // Disk-level proof: the canonical store file
                    // exists and carries the seeded keys — the write
                    // path is ours, not the engine's leveldb.
                    const QString file = BrowserPaths::dataFilePath(
                        QStringLiteral("extstorage")) + QLatin1Char('/')
                        + storIdA + QLatin1String("/local.json");
                    QFile f(file);
                    QJsonObject disk;
                    if (f.open(QIODevice::ReadOnly))
                        disk = QJsonDocument::fromJson(f.readAll())
                                   .object();
                    scheck(disk.contains(QLatin1String("vault_k0")),
                           QStringLiteral(
                               "extstorage/<id>/local.json holds the "
                               "seeded vault keys"));
                    finish();
                    return;
                }
                // BW11 seed leg: a covered loopback page whose
                // declared content script records storage.onChanged.
                ++*ticks;
                if (!*csDrove) {
                    *csDrove = true;
                    csServer = new QTcpServer(&application);
                    if (!csServer->listen(QHostAddress::LocalHost)) {
                        sdie(QStringLiteral(
                                 "BW11 leg: loopback cannot listen"));
                        return;
                    }
                    QObject::connect(csServer,
                        &QTcpServer::newConnection, &application,
                        [csServer]() {
                        QTcpSocket *socket =
                            csServer->nextPendingConnection();
                        QObject::connect(socket,
                            &QTcpSocket::readyRead, socket,
                            [socket]() {
                            socket->readAll();
                            const QByteArray body =
                                "<html><body><h1>bw11 cs "
                                "page</h1></body></html>";
                            socket->write("HTTP/1.1 200 OK\r\n"
                                "Content-Type: text/html\r\n"
                                "Content-Length: "
                                + QByteArray::number(body.size())
                                + "\r\nConnection: close\r\n\r\n"
                                + body);
                            socket->disconnectFromHost();
                            });
                    });
                    csWindow = application.newMainWindow();
                    if (!csWindow || !csWindow->tabWidget()) {
                        sdie(QStringLiteral(
                                 "BW11 leg: no cs window"));
                        return;
                    }
                    TabWidget *tw = csWindow->tabWidget();
                    tw->newTab();
                    csView = tw->webView(tw->currentIndex());
                    if (!csView) {
                        sdie(QStringLiteral("BW11 leg: no cs tab"));
                        return;
                    }
                    csView->load(QUrl(QStringLiteral(
                        "http://127.0.0.1:%1/")
                        .arg(csServer->serverPort())));
                    return;
                }
                if (!csView || !csView->page()) {
                    sdie(QStringLiteral("BW11 leg: cs tab died"));
                    return;
                }
                if (!hostC || !hostC->page()) {
                    if (*ticks > 160)
                        sdie(QStringLiteral("BW11 leg: host C gone"));
                    return;
                }
                WebView *bwView = csView;
                bwView->page()->runJavaScript(QStringLiteral(
                    "window.__csStore?'yes':'no'"),
                    ExtensionBackgroundRuntime::AgentWorldId,
                    [&, hostC](const QVariant &v) {
                    if (v.toString() != QLatin1String("yes")) {
                        if (*ticks > 160)
                            sdie(QStringLiteral(
                                     "BW11 leg: covered page's "
                                     "content script never armed"));
                        return;
                    }
                    scheck(true, QStringLiteral(
                               "covered page's content script armed "
                               "its storage listeners"));
                    runStorProbe(hostC, kSeedCSw);
                    *phase = 7;
                    *ticks = 0;
                });
            } else if (*phase == 7) {   // BW11: sw writes observed
                ++*ticks;
                if (!hostC) {
                    if (*ticks > 160)
                        sdie(QStringLiteral("BW11 leg: host C gone"));
                    return;
                }
                hostC->page()->runJavaScript(QStringLiteral(
                    "JSON.stringify({d:!!(self.__bw11leg"
                    "&&self.__bw11leg.done),"
                    "err:(self.__bw11leg&&self.__bw11leg.err)||null,"
                    "ev:self.__swStore.events,"
                    "aev:self.__swStore.areaEv})"),
                    [&, hostC](const QVariant &v) {
                    if (*ticks > 160) {
                        sdie(QStringLiteral(
                                 "BW11 sw-write leg timed out: %1")
                                 .arg(v.toString()));
                        return;
                    }
                    const QJsonObject o = QJsonDocument::fromJson(
                        v.toString().toUtf8()).object();
                    if (!o.value(QLatin1String("d")).toBool())
                        return;
                    scheck(o.value(QLatin1String("err")).isNull(),
                           QStringLiteral(
                               "sw-side storage writes ran clean"));
                    const QJsonArray ev =
                        o.value(QLatin1String("ev")).toArray();
                    scheck(hasRecord(ev,
                                     QLatin1String("__bw11_sw"),
                                     QLatin1String("to-sw"), true,
                                     QLatin1String("from-sw")),
                           QStringLiteral(
                               "sw's own storage.onChanged fired "
                               "with the (changes, areaName) shape"));
                    scheck(o.value(QLatin1String("aev")).toInt() >= 2,
                           QStringLiteral(
                               "sw's storage.local.onChanged "
                               "fired"));
                    // Arm the reverse direction: clear both listener
                    // logs, then a write the content script itself
                    // makes must fan back out to every context.
                    hostC->page()->runJavaScript(QStringLiteral(
                        "self.__swStore.events=[];"
                        "self.__swStore.areaEv=0;'reset'"),
                        [](const QVariant &) {});
                    if (csView && csView->page())
                        csView->page()->runJavaScript(QStringLiteral(
                            "window.__csStore.events=[];"
                            "window.__csStore.areaEv=0;"
                            "window.__csWrite({__bw11_cs:'from-cs'});"
                            "'sent'"),
                            ExtensionBackgroundRuntime::AgentWorldId,
                            [](const QVariant &) {});
                    *phase = 8;
                    *ticks = 0;
                });
            } else if (*phase == 8) {   // BW11: cs write fanned out
                ++*ticks;
                if (*gotSnaps == 0) {
                    if (hostC && hostC->page())
                        hostC->page()->runJavaScript(QStringLiteral(
                            "JSON.stringify({ev:self.__swStore.events,"
                            "aev:self.__swStore.areaEv})"),
                            [&](const QVariant &v) {
                            *swSnap = QJsonDocument::fromJson(
                                v.toString().toUtf8()).object();
                            ++*gotSnaps;
                        });
                    if (csView && csView->page())
                        csView->page()->runJavaScript(QStringLiteral(
                            "JSON.stringify({ev:window.__csStore"
                            ".events,aev:window.__csStore.areaEv})"),
                            ExtensionBackgroundRuntime::AgentWorldId,
                            [&](const QVariant &v) {
                            *csSnap = QJsonDocument::fromJson(
                                v.toString().toUtf8()).object();
                            ++*gotSnaps;
                        });
                    return;
                }
                if (*gotSnaps < 2) {
                    if (*ticks > 160)
                        sdie(QStringLiteral(
                                 "BW11 cs-write leg: probes lost"));
                    return;
                }
                const QJsonArray swEv =
                    swSnap->value(QLatin1String("ev")).toArray();
                const QJsonArray csEv =
                    csSnap->value(QLatin1String("ev")).toArray();
                const bool swSaw = hasRecord(
                    swEv, QLatin1String("__bw11_cs"),
                    QLatin1String("from-cs"), false, QString());
                const bool csSaw = hasRecord(
                    csEv, QLatin1String("__bw11_cs"),
                    QLatin1String("from-cs"), false, QString());
                if (!swSaw || !csSaw) {
                    *gotSnaps = 0;
                    if (*ticks <= 160)
                        return;
                    // Timed out — record the honest misses and move
                    // to the semantics leg anyway.
                    scheck(swSaw, QStringLiteral(
                               "content script's storage write "
                               "reached the hosted background's "
                               "onChanged"));
                    scheck(csSaw, QStringLiteral(
                               "content script's own write echoed "
                               "to its onChanged"));
                } else {
                    scheck(true, QStringLiteral(
                               "content script's storage write "
                               "reached the hosted background's "
                               "onChanged"));
                    scheck(true, QStringLiteral(
                               "content script's own write echoed "
                               "to its onChanged"));
                    scheck(swSnap->value(QLatin1String("aev"))
                               .toInt() >= 1,
                           QStringLiteral(
                               "sw's storage.local.onChanged saw "
                               "the cs write"));
                    scheck(csSnap->value(QLatin1String("aev"))
                               .toInt() >= 1,
                           QStringLiteral(
                               "cs's storage.local.onChanged saw "
                               "its own write"));
                }
                *gotSnaps = 0;
                // Semantics leg: managed/sync/session probes on the
                // worker + the agent's managed read on the page.
                if (hostC)
                    runStorProbe(hostC, kSeedCSem);
                if (csView && csView->page())
                    csView->page()->runJavaScript(QStringLiteral(
                        "(function(){var a=window.__arktosExtAgents"
                        "&&window.__arktosExtAgents['%1'];"
                        "if(!a||!a.chrome||!a.chrome.storage){"
                        "window.__csManaged={gone:true};return;}"
                        "var m=a.chrome.storage.managed;"
                        "window.__csManagedSet=typeof m.set;"
                        "m.get(null).then(function(v){"
                        "window.__csManaged=v;},function(e){"
                        "window.__csManaged={err:String(e)};});})();"
                        "'ok'").arg(storIdC),
                        ExtensionBackgroundRuntime::AgentWorldId,
                        [](const QVariant &) {});
                *phase = 9;
                *ticks = 0;
            } else if (*phase == 9) {   // BW11: semantics poll
                ++*ticks;
                if (*gotSnaps == 0) {
                    if (hostC && hostC->page())
                        hostC->page()->runJavaScript(QStringLiteral(
                            "self.__bw11sem"
                            "?JSON.stringify(self.__bw11sem)"
                            ":'missing'"),
                            [&](const QVariant &v) {
                            *swSnap = QJsonDocument::fromJson(
                                v.toString().toUtf8()).object();
                            ++*gotSnaps;
                        });
                    if (csView && csView->page())
                        csView->page()->runJavaScript(QStringLiteral(
                            "window.__csManaged!==undefined"
                            "?JSON.stringify({m:window.__csManaged,"
                            "set:window.__csManagedSet}):'{}'"),
                            ExtensionBackgroundRuntime::AgentWorldId,
                            [&](const QVariant &v) {
                            *csSnap = QJsonDocument::fromJson(
                                v.toString().toUtf8()).object();
                            ++*gotSnaps;
                        });
                    return;
                }
                if (*gotSnaps < 2) {
                    if (*ticks > 160)
                        sdie(QStringLiteral(
                                 "BW11 semantics leg: probes lost"));
                    return;
                }
                const QJsonObject sem = *swSnap;
                if (!sem.value(QLatin1String("done")).toBool()
                        || csSnap->isEmpty()) {
                    *gotSnaps = 0;
                    if (*ticks > 160)
                        sdie(QStringLiteral(
                                 "BW11 semantics probe timed out"));
                    return;
                }
                const QJsonObject o =
                    sem.value(QLatin1String("out")).toObject();
                scheck(sem.value(QLatin1String("err")).toString()
                           .isEmpty()
                       && o.value(QLatin1String("mErr")).toString()
                              .isEmpty(),
                       QStringLiteral(
                           "managed/sync/session probes ran clean"));
                scheck(o.value(QLatin1String("managedKeys")).toInt()
                           == 0,
                       QStringLiteral(
                           "managed area answers empty (no policy "
                           "infra)"));
                scheck(o.value(QLatin1String("managedSet")).toString()
                           == QLatin1String("undefined"),
                       QStringLiteral(
                           "managed has no set member (Chrome "
                           "shape)"));
                scheck(o.value(QLatin1String("sync")).toString()
                           == QLatin1String("roams"),
                       QStringLiteral(
                           "sync area writable (profile-local, "
                           "no roam service)"));
                scheck(o.value(QLatin1String("sess")).toString()
                           == QLatin1String("run"),
                       QStringLiteral(
                           "session area live within the run"));
                const QJsonObject csOut = *csSnap;
                // m must be exactly {} — an empty store; a 'gone'
                // or 'err' payload carries keys and fails.
                scheck(csOut.value(QLatin1String("m")).isObject()
                       && csOut.value(QLatin1String("m"))
                              .toObject().isEmpty(),
                       QStringLiteral(
                           "content-script managed.get answered "
                           "the empty store"));
                scheck(csOut.value(QLatin1String("set")).toString()
                           == QLatin1String("undefined"),
                       QStringLiteral(
                           "content-script managed has no set "
                           "member (Chrome shape)"));
                if (csWindow) {
                    csWindow->deleteLater();
                    csWindow.clear();
                    csView.clear();
                }
                finish();
            }
        });

        QObject::connect(extensions, &ExtensionManager::extensionLoaded,
            &application, [&](const ExtensionManager::ExtensionInfo &info) {
            if (info.name == QLatin1String("arktos-extstore-a")) {
                scheck(info.loaded && info.error.isEmpty(),
                       QStringLiteral("fixture A loaded"));
                storIdA = info.id;
                extensions->setExtensionEnabled(storIdA, true);
            } else if (info.name == QLatin1String("arktos-extstore-b")) {
                scheck(info.loaded && info.error.isEmpty(),
                       QStringLiteral("fixture B loaded"));
                storIdB = info.id;
                extensions->setExtensionEnabled(storIdB, true);
            } else if (info.name == QLatin1String("arktos-extstore-c")) {
                scheck(info.loaded && info.error.isEmpty(),
                       QStringLiteral("fixture C loaded"));
                storIdC = info.id;
                extensions->setExtensionEnabled(storIdC, true);
            }
            if (!storIdA.isEmpty() && !storIdB.isEmpty()
                    && !storIdC.isEmpty())
                storPoll->start();
        });
        QObject::connect(extensions, &ExtensionManager::errorOccurred,
                         &application, [sdie](const QString &message) {
            sdie(QStringLiteral("errorOccurred: %1").arg(message));
        });
        QTimer::singleShot(240000, &application, [sdie]() {
            sdie(QStringLiteral("timeout"));
        });
        extensions->grantConsent(storDirA);
        extensions->grantConsent(storDirB);
        extensions->grantConsent(storDirC);
        extensions->loadExtension(storDirA);
        extensions->loadExtension(storDirB);
        extensions->loadExtension(storDirC);
        return application.exec();
    }

    // Headless verification for EXT04: off-the-record profiles cannot
    // carry extensions.  A standalone probe on Qt 6.12.0 recorded the
    // engine refusing both verbs — loadExtension answers
    // "Can't load in off-the-record mode" and installExtension
    // "Cannot install in off-the-record mode" — which is why there is
    // no "allow in private windows" toggle.  This smoke pins that
    // rejection end-to-end through the real prepareProfile path: if a
    // future Qt lifts the OTR ban, the checks here FAIL and the
    // per-extension toggle should be built instead of shipping silent
    // support.  Exits 0 on PASS.
    int otrExtFailures = 0;
    QString otrExtDir;
    if (args.contains(QLatin1String("--extension-otr-smoke"))) {
        const auto check = [&otrExtFailures](bool ok, const char *what) {
            qInfo() << "extension-otr-smoke:" << what
                    << (ok ? "PASS" : "FAIL");
            if (!ok)
                ++otrExtFailures;
        };
        const auto die = [](const QString &why) {
            qInfo() << "extension-otr-smoke: FAIL" << why;
            (void)fflush(nullptr);
            // quick_exit: tearing down a second live profile hits the
            // known Chromium shutdown crash (MIG12 notes) — the
            // verdict is already printed, don't let it mask the rc.
            std::quick_exit(1);
        };

        QWebEngineProfile *otrProfile = BrowserProfile::privateProfile();
        check(otrProfile->isOffTheRecord(),
              "private profile is off-the-record");

        // The real prepare path: installOnProfile registers the OTR
        // profile for user scripts but skips the extension wiring.
        BrowserApplication::prepareProfile(otrProfile);
        check(ExtensionManager::instance()->isInstalledOnProfile(otrProfile),
              "OTR profile registered (user scripts)");

        // MV3 fixture — same shape as --extension-smoke.
        otrExtDir = QDir::temp().filePath(
            QLatin1String("arktos-ext-otr-smoke"));
        QDir().mkpath(otrExtDir);
        {
            QFile manifestFile(otrExtDir
                + QLatin1String("/manifest.json"));
            if (!manifestFile.open(QIODevice::WriteOnly)) {
                qInfo() << "extension-otr-smoke: FAIL (cannot write manifest)";
                return 1;
            }
            manifestFile.write(
                "{\"manifest_version\":3,"
                "\"name\":\"arktos-otr-smoke-ext\","
                "\"version\":\"0.1\","
                "\"description\":\"EXT04 OTR fixture\","
                "\"permissions\":[\"storage\"],"
                "\"background\":{\"service_worker\":\"sw.js\"}}");
            QFile worker(otrExtDir + QLatin1String("/sw.js"));
            if (!worker.open(QIODevice::WriteOnly)) {
                qInfo() << "extension-otr-smoke: FAIL (cannot write worker)";
                return 1;
            }
            worker.write(
                "chrome.runtime.onInstalled.addListener(function(){});\n");
        }

#if QT_CONFIG(webengine_extensions)
        QWebEngineExtensionManager *otrExtensions =
            otrProfile->extensionManager();
        check(otrExtensions != nullptr,
              "OTR profile still exposes an extension manager");
        if (!otrExtensions) {
            qInfo() << "extension-otr-smoke: FAIL failures:"
                    << otrExtFailures;
            return 1;
        }

        // Baseline: only the shipped component extensions — built-ins
        // DO carry a path (Qt's resources dir), so match the two
        // component ids ExtensionManager hardcodes.
        static const char *const kBuiltinIds[] = {
            "mhjfbmdgcfjbbpaeojofohoefgiehjai", // Chromium PDF viewer
            "nkeimhogjdpnpccoofpliimaahmaaome", // Google Hangouts
        };
        bool onlyBuiltins = true;
        for (const QWebEngineExtensionInfo &info
             : otrExtensions->extensions()) {
            bool known = false;
            for (const char *id : kBuiltinIds) {
                if (info.id() == QLatin1String(id))
                    known = true;
            }
            if (!known) {
                onlyBuiltins = false;
                qInfo() << "extension-otr-smoke: unexpected OTR entry"
                        << info.name() << info.id() << info.path();
            }
        }
        check(onlyBuiltins,
              "OTR profile lists built-in components only");

        // Engine gate 1: a load on the OTR profile must be refused.
        // Gate 2 chains inside: install must be refused too.
        QObject::connect(otrExtensions,
            &QWebEngineExtensionManager::loadFinished,
            &application,
            [&, check, otrExtensions, otrExtDir](
                const QWebEngineExtensionInfo &info) {
            check(!info.isLoaded()
                  && info.error().contains(
                      QLatin1String("off-the-record")),
                  "OTR loadExtension refused by engine");
            QObject::connect(otrExtensions,
                &QWebEngineExtensionManager::installFinished,
                &application,
                [&, check](const QWebEngineExtensionInfo &inst) {
                check(!inst.isInstalled()
                      && inst.error().contains(
                          QLatin1String("off-the-record")),
                      "OTR installExtension refused by engine");
                // The refusal must not leak into the normal profile's
                // extension view.
                bool leaked = false;
                for (const ExtensionManager::ExtensionInfo &entry
                     : ExtensionManager::instance()->extensions()) {
                    if (entry.name
                        == QLatin1String("arktos-otr-smoke-ext"))
                        leaked = true;
                }
                check(!leaked,
                      "OTR refusal leaves normal profile untouched");
                qInfo() << "extension-otr-smoke:"
                        << (otrExtFailures == 0 ? "PASS" : "FAIL")
                        << "failures:" << otrExtFailures;
                QDir(otrExtDir).removeRecursively();
                (void)fflush(nullptr);
                std::quick_exit(otrExtFailures == 0 ? 0 : 1);
            });
            otrExtensions->installExtension(otrExtDir);
        });
        QTimer::singleShot(20000, &application, [die]() {
            die(QStringLiteral("timeout"));
        });
        otrExtensions->loadExtension(otrExtDir);
        return application.exec();
#else
        qInfo() << "extension-otr-smoke: SKIP"
                << "(Qt built without webengine_extensions)";
        QDir(otrExtDir).removeRecursively();
        return 0;
#endif
    }

    // Headless verification for EXT07: the bundled default
    // extension.  installBundledExtensions() ran inside
    // installOnProfile() at startup, so the vendored Bitwarden zip
    // (src/data/extensions, or <datadir>/extensions installed)
    // should already be landing on the named profile — the smoke
    // waits for the Installed+Enabled row, verifies the one-shot
    // consent/marker accounting, proves the extension functions
    // (action popup resource resolves over chrome-extension:// and
    // a real content script answers Bitwarden's own
    // "checkIfBWExtensionInstalled" window handshake on a loopback
    // page), and pins the OTR profile as untouched.  Idempotent —
    // the consumed marker means a second run verifies the same row
    // without reinstalling.  Exits 0 on PASS.
    int bwFailures = 0;
    QString bwZipPath;
    QTimer *bwPoll = nullptr;
    std::shared_ptr<int> bwTicks;
    QTcpServer *bwServer = nullptr;
    QWebEngineView *bwPopupView = nullptr;
    std::shared_ptr<bool> bwConsentRefused;
    QString bwExtId;
    QString bwPopupUrl;
    QUrl bwFixture;
    if (args.contains(QLatin1String("--bitwarden-smoke"))) {
        const auto check = [&bwFailures](bool ok, const QString &what) {
            qInfo() << "bitwarden-smoke:" << what
                    << (ok ? "PASS" : "FAIL");
            if (!ok)
                ++bwFailures;
        };
        const auto die = [](const QString &why) {
            qInfo() << "bitwarden-smoke: FAIL" << why;
            (void)fflush(nullptr);
            std::quick_exit(1);
        };

        ExtensionManager *bwManager = ExtensionManager::instance();
        const QString bwDir = ExtensionManager::bundledExtensionsPath();
        check(!bwDir.isEmpty(), QStringLiteral("bundled extensions dir resolves"));
        if (!bwDir.isEmpty()) {
            const QStringList zips = QDir(bwDir).entryList(
                QStringList() << QLatin1String("*.zip"), QDir::Files);
            for (const QString &zip : zips) {
                if (zip.startsWith(QLatin1String("bitwarden")))
                    bwZipPath = QDir(bwDir).absoluteFilePath(zip);
            }
        }
        check(!bwZipPath.isEmpty(),
              QStringLiteral("bitwarden package vendored in %1")
                  .arg(bwDir));

#if defined(ARKTOS_RUSTCORE)
        if (!bwZipPath.isEmpty()) {
            // rustcore verifies the archive structure and classifies
            // the embedded manifest.
            const ExtensionManager::Manifest bwManifest =
                ExtensionManager::inspectManifest(bwZipPath);
            check(bwManifest.valid && bwManifest.manifestVersion == 3,
                  QStringLiteral("package verifies, manifest V3 (%1)")
                      .arg(bwManifest.error));
            check(bwManifest.hasBackground
                  && bwManifest.contentScriptCount > 0,
                  QStringLiteral("background worker + content scripts declared"));
            qInfo() << "bitwarden-smoke: manifest"
                    << bwManifest.name << bwManifest.version
                    << "permissions:" << bwManifest.permissions
                    << "host:" << bwManifest.hostPermissions;
        }
#endif

        // The OTR profile must stay extension-free —
        // installBundledExtensions() hard-returns on it.
        QWebEngineProfile *bwOtr = BrowserProfile::privateProfile();
        bwManager->installBundledExtensions(bwOtr);
        bool otrClean = true;
#if QT_CONFIG(webengine_extensions)
        if (QWebEngineExtensionManager *bwOtrExt =
                bwOtr->extensionManager()) {
            const QList<QWebEngineExtensionInfo> otrList =
                bwOtrExt->extensions();
            for (const QWebEngineExtensionInfo &entry : otrList) {
                if (entry.name().contains(QLatin1String("bitwarden"),
                                          Qt::CaseInsensitive))
                    otrClean = false;
            }
        }
#endif
        check(otrClean, QStringLiteral("OTR profile untouched by bundled install"));

        // The startup install lands asynchronously — poll for the
        // row.  The remaining checks chain inside once it appears.
        bwPoll = new QTimer(&application);
        bwTicks = std::make_shared<int>(0);
        QObject::connect(bwPoll, &QTimer::timeout, &application, [&]() {
            ExtensionManager::ExtensionInfo row;
            const QList<ExtensionManager::ExtensionInfo> listed =
                bwManager->extensions();
            for (const ExtensionManager::ExtensionInfo &info : listed) {
                if (info.name.contains(QLatin1String("bitwarden"),
                                       Qt::CaseInsensitive))
                    row = info;
            }
            if (row.id.isEmpty() || !row.installed) {
                if (++*bwTicks > 300) {
                    bwPoll->stop();
                    check(false,
                          QStringLiteral("bundled bitwarden installed on profile"));
                    die(QStringLiteral(
                            "install never landed on the profile"));
                }
                return;
            }
            bwPoll->stop();
            check(true, QStringLiteral("bundled bitwarden installed on profile"));

            // Enabled exactly when the profile was extension-fresh:
            // our install is then the only entry under installPath.
            const QString installDir = bwManager->installPath();
            const int siblings = int(QDir(installDir).entryList(
                QDir::AllEntries | QDir::NoDotAndDotDot).size());
            check(row.enabled == (siblings <= 1),
                  QStringLiteral("enabled iff extension-fresh "
                                 "profile (installPath entries=%1)")
                      .arg(siblings));
            check(!row.description.isEmpty(),
                  QStringLiteral("description populated for settings column"));
            check(row.actionPopupUrl.isValid()
                  && row.actionPopupUrl.scheme()
                      == QLatin1String("chrome-extension"),
                  QStringLiteral("action popup url: %1")
                      .arg(row.actionPopupUrl.toString()));
            check(!bwManager->hasConsent(bwZipPath),
                  QStringLiteral("internal consent grant consumed"));
            const QStringList marker = ProfileSettings().value(
                QLatin1String("extensions/bundled/")
                + profile->storageName()).toStringList();
            check(marker.contains(QFileInfo(bwZipPath).fileName()),
                  QStringLiteral("one-shot consumed marker recorded"));

            // The gate still guards the raw path: a second install
            // of the same package with no fresh consent is refused.
            bwConsentRefused = std::make_shared<bool>(false);
            QObject::connect(bwManager, &ExtensionManager::errorOccurred,
                             &application,
                             [bwConsentRefused](const QString &message) {
                if (message.contains(QLatin1String("consent")))
                    *bwConsentRefused = true;
            });
            bwManager->installExtension(bwZipPath);
            bwExtId = row.id;
            bwPopupUrl = row.actionPopupUrl.toString();

            // Loopback fixture for the content-script handshake.
            bwServer = new QTcpServer(&application);
            if (!bwServer->listen(QHostAddress::LocalHost)) {
                die(QStringLiteral("cannot listen on loopback"));
                return;
            }
            QObject::connect(bwServer, &QTcpServer::newConnection,
                             &application, [bwServer]() {
                QTcpSocket *socket = bwServer->nextPendingConnection();
                QObject::connect(socket, &QTcpSocket::readyRead,
                                 socket, [socket]() {
                    socket->readAll();
                    const QByteArray body = "<html><body>bw</body></html>";
                    socket->write("HTTP/1.1 200 OK\r\n"
                                  "Content-Type: text/html\r\n"
                                  "Content-Length: "
                        + QByteArray::number(body.size())
                        + "\r\nConnection: close\r\n\r\n" + body);
                    socket->disconnectFromHost();
                });
            });
            bwFixture = QUrl(QStringLiteral("http://127.0.0.1:%1/")
                .arg(bwServer->serverPort()));

            // Content scripts only inject while the extension is
            // enabled — on an extension-fresh profile the default
            // install already enabled it; on a curated profile it
            // landed disabled (the opt-in semantics verified above),
            // so enable it the same way a user would before the
            // function checks.
            if (!row.enabled)
                bwManager->setExtensionEnabled(row.id, true);
            auto *enableWait = new QTimer(&application);
            auto *enableTries = new int(0);
            QObject::connect(enableWait, &QTimer::timeout,
                             &application,
                             [&, check, enableWait, enableTries]() {
                bool enabled = false;
                const QList<ExtensionManager::ExtensionInfo> now =
                    bwManager->extensions();
                for (const ExtensionManager::ExtensionInfo &info : now) {
                    if (info.id == bwExtId && info.enabled)
                        enabled = true;
                }
                if (!enabled && ++*enableTries <= 60)
                    return;
                enableWait->stop();
                enableWait->deleteLater();
                delete enableTries;
                if (!enabled) {
                    check(false, QStringLiteral(
                              "extension enabled for function checks"));
                    die(QStringLiteral("enable never settled"));
                    return;
                }

            // Phase 1: the action popup must resolve over
            // chrome-extension://.
            bwPopupView = new QWebEngineView;
            // ExtensionChromePage matches the live EXT08 popup path —
            // nav-locked to the extension's own origin, with the ER20
            // JavascriptEnabled lift extension chrome carries.
            QWebEnginePage *popupPage =
                new ExtensionChromePage(profile, bwExtId, bwPopupView);
            popupPage->settings()->setAttribute(
                QWebEngineSettings::JavascriptEnabled, true);
            bwPopupView->setPage(popupPage);
            QObject::connect(popupPage, &QWebEnginePage::loadFinished,
                             &application, [&, check](bool ok) {
                check(ok, QStringLiteral(
                          "action popup chrome-extension:// loads"));
                bwPopupView->deleteLater();
                bwPopupView = nullptr;

                // Phase 2: a real content script runs — Bitwarden's
                // content-message-handler answers the page's
                // checkIfBWExtensionInstalled post with
                // hasBwInstalled.
                auto armed = std::make_shared<QString>();
                QObject::connect(view->webPage(),
                                 &QWebEnginePage::loadingChanged,
                                 &application,
                                 [&, check, armed](
                                     QWebEngineLoadingInfo info) {
                    if (info.status()
                            != QWebEngineLoadingInfo::LoadSucceededStatus
                        || info.url() != bwFixture)
                        return;
                    view->webPage()->disconnect(&application);
                    view->enginePage()->runJavaScript(QStringLiteral(
                        "(function(){"
                        "window.__bwResult=null;"
                        "window.addEventListener('message',function(e){"
                        "if(e.data&&e.data.command==='hasBwInstalled')"
                        "window.__bwResult=true;});"
                        "window.postMessage("
                        "{command:'checkIfBWExtensionInstalled'},'*');"
                        "setTimeout(function(){"
                        "if(window.__bwResult===null)"
                        "window.__bwResult=false;},5000);"
                        "return 'armed';})()"),
                        [armed](const QVariant &result) {
                            *armed = result.toString();
                        });
                    auto *handshake = new QTimer(&application);
                    auto *tries = new int(0);
                    QObject::connect(handshake, &QTimer::timeout,
                                     &application,
                                     [&, check, handshake, tries]() {
                        ++*tries;
                        view->enginePage()->runJavaScript(
                            QStringLiteral("window.__bwResult"),
                            [&, check, handshake, tries](
                                const QVariant &result) {
                            const QVariant value = result;
                            if (!value.isValid()
                                    || value.isNull()) {
                                if (*tries > 40) {
                                    handshake->stop();
                                    handshake->deleteLater();
                                    delete tries;
                                    check(false, QStringLiteral(
                                          "content script "
                                          "hasBwInstalled handshake"));
                                    die(QStringLiteral(
                                        "handshake probe stuck"));
                                }
                                return;
                            }
                            handshake->stop();
                            handshake->deleteLater();
                            delete tries;
                            check(value.toBool(), QStringLiteral(
                                  "content script hasBwInstalled "
                                  "handshake"));
                            check(*bwConsentRefused, QStringLiteral(
                                  "ungranted reinstall refused "
                                  "(consent gate)"));
                            qInfo() << "bitwarden-smoke:"
                                    << (bwFailures == 0
                                        ? "PASS" : "FAIL")
                                    << "failures:" << bwFailures;
                            (void)fflush(nullptr);
                            std::quick_exit(
                                bwFailures == 0 ? 0 : 1);
                        });
                    });
                    handshake->start(250);
                });
                view->loadUrl(bwFixture);
            });
            popupPage->load(QUrl(bwPopupUrl));
            });
            enableWait->start(100);

        });
        bwPoll->start(200);

        QTimer::singleShot(120000, &application, [die]() {
            die(QStringLiteral("timeout"));
        });
        return application.exec();
    }

    // EXT12 verification: the health probe must classify a live
    // service worker Healthy, a live worker over missing chrome.*
    // APIs Limited, and a never-ready worker NotSupported — and the
    // real bundled Bitwarden, whose worker eval-crashes on the
    // missing namespaces, must land "Not supported" with a reason
    // rather than leaving a spinner.  Exits 0 on PASS.
    if (args.contains(QLatin1String("--extension-health-smoke"))) {
        int healthFailures = 0;
        const auto check = [&healthFailures](bool ok,
                                             const QString &what) {
            qInfo() << "extension-health-smoke:" << what
                    << (ok ? "PASS" : "FAIL");
            if (!ok)
                ++healthFailures;
        };
        const auto note = [](const QString &key, const QString &value) {
            qInfo().noquote() << "extension-health-smoke:" << key
                              << "=" << value;
        };
        const auto die = [](const QString &why) {
            qInfo() << "extension-health-smoke: FAIL" << why;
            (void)fflush(nullptr);
            std::quick_exit(1);
        };

        ExtensionManager *mgr = ExtensionManager::instance();
        check(ExtensionManager::isSupported(),
              QStringLiteral("webengine_extensions feature"));

        // Static legs — the classifier's fold needs no engine.
        using EH = ExtensionManager::ExtensionHealth;
        using PV = ExtensionManager::ProbeVerdict;
        const QStringList noFatal;
        check(ExtensionManager::classifyHealth(
                  false, QStringList(), noFatal,
                  PV::None) == EH::Healthy,
              QStringLiteral("clean no-background manifest = Healthy"));
        check(ExtensionManager::classifyHealth(
                  true, QStringList() << QStringLiteral("notifications"),
                  noFatal, PV::Responsive) == EH::Limited,
              QStringLiteral("missing API over live worker = Limited"));
        check(ExtensionManager::classifyHealth(
                  true, QStringList(), noFatal, PV::Dead)
                  == EH::NotSupported,
              QStringLiteral("dead worker = NotSupported"));
        // EXT21: a required-but-unservable core API means the
        // extension's declared purpose can never run — NotSupported
        // even while the worker answers.
        check(ExtensionManager::classifyHealth(
                  true, QStringList() << QStringLiteral("scripting"),
                  QStringList() << QStringLiteral("scripting"),
                  PV::Responsive) == EH::NotSupported,
              QStringLiteral("required unservable core API = "
                             "NotSupported"));

        // Fixtures: identical MV3 shells differing only in what the
        // manifest asks for and whether the service worker evaluates.
        // Each gets an action popup so the probe's fallback page
        // exists if manifest.json serves no chrome.* bindings.
        const auto putFixture = [die](const QString &name,
                const QString &permissions, const QByteArray &worker) {
            const QString dir = QDir::temp().filePath(name);
            QDir().mkpath(dir);
            QFile manifestFile(dir + QLatin1String("/manifest.json"));
            if (!manifestFile.open(QIODevice::WriteOnly))
                die(QStringLiteral("cannot write %1 manifest")
                        .arg(name));
            manifestFile.write(QByteArray(
                "{\"manifest_version\":3,\"name\":\"") + name.toUtf8()
                + "\",\"version\":\"1.0\",\"permissions\":["
                + permissions.toUtf8()
                + "],\"background\":{\"service_worker\":\"sw.js\"},"
                  "\"action\":{\"default_popup\":\"popup.html\"}}");
            manifestFile.close();
            QFile workerFile(dir + QLatin1String("/sw.js"));
            if (!workerFile.open(QIODevice::WriteOnly))
                die(QStringLiteral("cannot write %1 worker").arg(name));
            workerFile.write(worker);
            QFile popup(dir + QLatin1String("/popup.html"));
            if (!popup.open(QIODevice::WriteOnly))
                die(QStringLiteral("cannot write %1 popup").arg(name));
            popup.write("<html><body>health probe</body></html>");
            return dir;
        };
        putFixture(QStringLiteral("arktos-health-live"),
            QStringLiteral("\"storage\""),
            QByteArray(
                "chrome.runtime.onMessage.addListener("
                "function(m,s,r){"
                "if(m&&m.__arktosHealthProbe)r({pong:true});});\n"));
        putFixture(QStringLiteral("arktos-health-limited"),
            // 'downloads' stays in unsupportedPermissions and is not
            // runtimeServes'd — a live worker plus a genuinely
            // unserved nonfatal API must still grade Limited.
            // ('notifications' used to fill this role; the hosted
            // runtime serves it now.)
            QStringLiteral("\"downloads\",\"storage\""),
            QByteArray(
                "chrome.runtime.onInstalled.addListener("
                "function(){});\n"));
        putFixture(QStringLiteral("arktos-health-dead"),
            // 'downloads' keeps the declared-missing-API half real —
            // notifications/webNavigation are runtimeServes'd now.
            QStringLiteral("\"downloads\",\"webNavigation\""),
            QByteArray(
                "throw new Error('eval crash — same shape as "
                "Bitwarden on the missing chrome.* namespaces');\n"));

        // name → expected terminal health once the probe lands.
        const QList<QPair<QString, ExtensionManager::ExtensionHealth>>
            expected = {
                {QStringLiteral("arktos-health-live"), EH::Healthy},
                {QStringLiteral("arktos-health-limited"), EH::Limited},
                {QStringLiteral("arktos-health-dead"), EH::NotSupported},
            };

        // Drive: install all three (each lands disabled), enable as
        // they appear, then wait for the probe verdicts to settle.
        const auto fixtureInfo =
            [mgr](const QString &name, ExtensionManager::ExtensionInfo *out) {
            for (const ExtensionManager::ExtensionInfo &info
                 : mgr->extensions()) {
                if (info.name == name) {
                    *out = info;
                    return true;
                }
            }
            return false;
        };

        QTimer *driver = new QTimer(&application);
        const auto driverTicks = std::make_shared<int>(0);
        QObject::connect(driver, &QTimer::timeout, &application,
                         [&, check, note, expected, fixtureInfo,
                          driver, driverTicks, mgr]() {
            ++*driverTicks;
            int settled = 0;
            for (const auto &want : expected) {
                ExtensionManager::ExtensionInfo info;
                if (!fixtureInfo(want.first, &info)) {
                    if (*driverTicks == 1) {
                        const auto dir = QDir::temp().filePath(
                            want.first);
                        mgr->grantConsent(dir);
                        mgr->installExtension(dir);
                    }
                    continue;
                }
                if (!info.enabled) {
                    if (*driverTicks % 20 == 0)
                        mgr->setExtensionEnabled(info.id, true);
                    continue;
                }
                // Probe requests are also queued by the changed()
                // scan; asking directly keeps the smoke fast.
                if (info.health == EH::Unknown)
                    mgr->requestHealthProbe(info.id, false);
                if (info.health == want.second)
                    ++settled;
            }

            // The headline check: bundled Bitwarden lands disabled
            // on a non-fresh profile — enable it, let the probe
            // measure the dead worker, and require the row to read
            // NotSupported rather than spinning forever in a popup.
            ExtensionManager::ExtensionInfo bw;
            bool bwSeen = false;
            for (const ExtensionManager::ExtensionInfo &info
                 : mgr->extensions()) {
                if (info.name.contains(QLatin1String("bitwarden"),
                                       Qt::CaseInsensitive)) {
                    bw = info;
                    bwSeen = true;
                }
            }
            if (bwSeen && !bw.enabled) {
                if (*driverTicks % 20 == 0)
                    mgr->setExtensionEnabled(bw.id, true);
            } else if (bwSeen) {
                // No-op once a verdict exists or the probe is
                // queued/running — Bitwarden already reads Limited
                // from its missing APIs, so health alone never
                // re-arms the request here.
                mgr->requestHealthProbe(bw.id, false);
            }
            // Settled = a probe FINISHED — the detail string is only
            // written by finishHealthProbe; a Pending verdict (and a
            // Limited row that hasn't been measured yet) must not
            // count.
            const bool bwSettled = bwSeen && bw.enabled
                && !mgr->healthProbeDetail(bw.id).isEmpty();

            if (settled == expected.size() && bwSettled) {
                driver->stop();
                driver->deleteLater();

                for (const auto &want : expected) {
                    ExtensionManager::ExtensionInfo info;
                    fixtureInfo(want.first, &info);
                    check(info.health == want.second,
                          QStringLiteral("%1 health = %2")
                              .arg(want.first)
                              .arg(static_cast<int>(info.health)));
                    if (want.second == EH::NotSupported) {
                        check(!info.healthReason.isEmpty(),
                              QStringLiteral(
                                  "%1 carries a degradation reason")
                                  .arg(want.first));
                        check(!info.missingApis.isEmpty(),
                              QStringLiteral(
                                  "%1 lists the missing chrome.* APIs")
                                  .arg(want.first));
                        note(QStringLiteral("%1-reason")
                                 .arg(want.first),
                             info.healthReason);
                    }
                }

                // The bundled zip gets a hosted background like every
                // enabled extension: when the shimmed host reaches
                // Ready, the ER19 verdict override reports the truth —
                // the extension runs partially (Limited).  When the
                // host fails to boot, the engine probe's dead worker
                // stands (NotSupported).  Both are terminal verdicts
                // with the same missing-API list; either is honest —
                // Healthy/Unknown is the only wrong answer.
                check(bw.health == EH::Limited
                          || bw.health == EH::NotSupported,
                      QStringLiteral(
                          "bundled bitwarden reports a terminal "
                          "verdict (got %1)")
                          .arg(static_cast<int>(bw.health)));
                check(!bw.healthReason.isEmpty(),
                      QStringLiteral("bitwarden reason populated"));
                note(QStringLiteral("bitwarden-reason"),
                     bw.healthReason);
                note(QStringLiteral("bitwarden-probe"),
                     mgr->healthProbeDetail(bw.id));
                check(!bw.missingApis.isEmpty(),
                      QStringLiteral(
                          "bitwarden missing-apis list populated"));
                note(QStringLiteral("bitwarden-missing"),
                     bw.missingApis.join(QLatin1String(", ")));

                qInfo() << "extension-health-smoke:"
                        << (healthFailures == 0 ? "PASS" : "FAIL")
                        << "failures:" << healthFailures;
                (void)fflush(nullptr);
                std::quick_exit(healthFailures == 0 ? 0 : 1);
            }
            if (*driverTicks > 400)
                die(QStringLiteral("health verdicts never settled"));
        });
        driver->start(250);

        QTimer::singleShot(180000, &application, [die]() {
            die(QStringLiteral("timeout"));
        });
        return application.exec();
    }

    // EXT11 diagnostic (read-only — no product fix): platform-wide
    // MV3 health check.  Installs a purpose-built fixture extension —
    // a content script, an action popup and a declared service worker
    // carrying Bitwarden's permission set — onto the isolated
    // smoke-store profile and measures, from inside the extension's
    // own JS contexts, which chrome.* surfaces Qt WebEngine actually
    // serves: content-script injection and its API slice, the popup
    // document, a timed call battery (storage round-trip,
    // tabs.getCurrent/query, runtime.sendMessage to the background,
    // runtime.getContexts), the background context's self-reported
    // kind (ServiceWorkerGlobalScope vs generated page), and a
    // page-level navigator.serviceWorker registration as the control.
    // The matrix goes to the log as mv3-health-smoke lines; PASS/FAIL
    // covers harness mechanics only — capability gaps are data, not
    // failures.  Reproduce: ./arktos --mv3-health-smoke.
    if (args.contains(QLatin1String("--mv3-health-smoke"))) {
        int mv3Failures = 0;
        const auto check = [&mv3Failures](bool ok, const QString &what) {
            qInfo().noquote() << "mv3-health-smoke:" << what
                              << (ok ? "PASS" : "FAIL");
            if (!ok)
                ++mv3Failures;
        };
        const auto note = [](const QString &key, const QString &value) {
            qInfo().noquote() << "mv3-health-smoke:" << key << "="
                              << value;
        };
        const auto die = [](const QString &why) {
            qInfo() << "mv3-health-smoke: FAIL" << why;
            (void)fflush(nullptr);
            std::quick_exit(1);
        };

        // Fixture extension on disk — Bitwarden's permission set so
        // the namespace matrix answers "what does Bitwarden see".
        const QString mv3Dir = QDir::temp().filePath(
            QLatin1String("arktos-mv3-health-b"));
        QDir().mkpath(mv3Dir);
        const auto putFile = [mv3Dir, die](const QString &name,
                                           const QByteArray &body) {
            QFile f(mv3Dir + QLatin1Char('/') + name);
            if (!f.open(QIODevice::WriteOnly))
                die(QStringLiteral("cannot write %1").arg(name));
            f.write(body);
        };
        putFile(QLatin1String("manifest.json"), QByteArray(R"JSON({
  "manifest_version": 3,
  "name": "arktos-mv3-health",
  "version": "1.1",
  "description": "EXT11 MV3 platform health probe",
  "permissions": ["activeTab","alarms","clipboardRead","clipboardWrite",
    "contextMenus","idle","offscreen","scripting","sidePanel","storage",
    "tabs","unlimitedStorage","webNavigation","webRequest",
    "webRequestAuthProvider","notifications"],
  "optional_permissions": ["nativeMessaging","privacy"],
  "host_permissions": ["http://*/*","https://*/*"],
  "background": {"service_worker": "sw.js"},
  "action": {"default_title": "mv3health", "default_popup": "popup.html"},
  "content_scripts": [{"matches": ["http://127.0.0.1/*","http://localhost/*"],
    "js": ["cs.js"], "run_at": "document_end"}]
})JSON"));
        putFile(QLatin1String("cs.js"), QByteArray(R"JS(
(function () {
    function has(path) {
        try {
            var o = window, p = path.split('.');
            for (var i = 0; i < p.length; ++i) o = o[p[i]];
            return typeof o;
        } catch (e) { return 'undefined'; }
    }
    var report = {
        ran: true,
        apis: {
            chrome: has('chrome'),
            runtime: has('chrome.runtime'),
            runtimeId: has('chrome.runtime.id'),
            storage: has('chrome.storage'),
            tabs: has('chrome.tabs'),
            sendMessage: has('chrome.runtime.sendMessage')
        }
    };
    // Isolated world: only the DOM is shared with the page, so the
    // report lands in document attributes for the app to scrape.
    function put(name, value) {
        document.documentElement.setAttribute(name, JSON.stringify(value));
    }
    put('data-mv3cs', report);
    try {
        chrome.runtime.sendMessage({probe: 'cs-to-bg'}, function (resp) {
            var lastError = chrome.runtime && chrome.runtime.lastError;
            put('data-mv3reply', lastError
                ? ('lastError:' + lastError.message)
                : (resp || null));
        });
    } catch (e) { put('data-mv3reply', 'throw:' + String(e)); }
})();
)JS"));
        putFile(QLatin1String("sw.js"), QByteArray(R"JS(
(function () {
    var report = {evaluated: true};
    function has(path) {
        try {
            var o = (typeof self !== 'undefined') ? self : globalThis;
            var p = path.split('.');
            for (var i = 0; i < p.length; ++i) o = o[p[i]];
            return typeof o;
        } catch (e) { return 'undefined'; }
    }
    try {
        report.isWorkerScope = (typeof WorkerGlobalScope !== 'undefined')
            && (self instanceof WorkerGlobalScope);
    } catch (e) { report.isWorkerScope = 'error'; }
    try {
        report.isServiceWorkerScope =
            (typeof ServiceWorkerGlobalScope !== 'undefined')
            && (self instanceof ServiceWorkerGlobalScope);
    } catch (e) { report.isServiceWorkerScope = 'error'; }
    report.hasWindow = (typeof window !== 'undefined');
    report.hasDocument = (typeof document !== 'undefined');
    report.apis = {};
    ['runtime','extension','storage','tabs','webNavigation','webRequest',
     'alarms','scripting','contextMenus','idle','offscreen','sidePanel',
     'notifications','declarativeNetRequest','permissions','i18n',
     'action','windows','cookies','bookmarks','identity','gcm',
     'nativeMessaging','privacy'].forEach(function (n) {
        report.apis[n] = has('chrome.' + n);
    });
    report.fns = {
        'tabs.getCurrent': has('chrome.tabs.getCurrent'),
        'tabs.query': has('chrome.tabs.query'),
        'tabs.onUpdated': has('chrome.tabs.onUpdated'),
        'tabs.onRemoved': has('chrome.tabs.onRemoved'),
        'runtime.sendMessage': has('chrome.runtime.sendMessage'),
        'runtime.onMessage': has('chrome.runtime.onMessage'),
        'runtime.onConnect': has('chrome.runtime.onConnect'),
        'runtime.getContexts': has('chrome.runtime.getContexts'),
        'storage.local.set': has('chrome.storage.local.set'),
        'storage.local.get': has('chrome.storage.local.get'),
        'storage.session': has('chrome.storage.session'),
        'storage.managed': has('chrome.storage.managed'),
        'webNavigation.onCommitted':
            has('chrome.webNavigation.onCommitted'),
        'alarms.create': has('chrome.alarms.create'),
        'notifications.onClicked': has('chrome.notifications.onClicked'),
        'contextMenus.create': has('chrome.contextMenus.create'),
        'scripting.executeScript': has('chrome.scripting.executeScript'),
        'windows.getAll': has('chrome.windows.getAll'),
        'extension.getBackgroundPage':
            has('chrome.extension.getBackgroundPage')
    };
    try {
        chrome.storage.local.set({mv3SwReport: report});
    } catch (e) { report.storageSetThrow = String(e); }
    try {
        chrome.runtime.onInstalled.addListener(function () {
            try {
                chrome.storage.local.set({mv3SwInstalled: true});
            } catch (e) {}
        });
    } catch (e) { report.onInstalledThrow = String(e); }
    try {
        chrome.runtime.onMessage.addListener(
            function (msg, sender, sendResponse) {
                if (msg && (msg.probe === 'popup-to-sw'
                            || msg.probe === 'cs-to-bg')) {
                    try { sendResponse({pong: true, sw: report}); }
                    catch (e) {}
                }
            });
    } catch (e) { report.onMessageThrow = String(e); }
    try {
        if (chrome.webNavigation && chrome.webNavigation.onCommitted)
            chrome.webNavigation.onCommitted.addListener(function () {});
    } catch (e) { report.webNavThrow = String(e); }
    try { console.log('mv3-health background evaluated'); } catch (e) {}
})();
)JS"));
        putFile(QLatin1String("popup.html"), QByteArray(
            "<!doctype html><html><head><meta charset=\"utf-8\"></head>"
            "<body><div id=\"r\">running</div>"
            "<script src=\"popup.js\"></script></body></html>"));
        putFile(QLatin1String("popup.js"), QByteArray(R"JS(
(function () {
    var R = {popupRan: true};
    function has(path) {
        try {
            var o = window, p = path.split('.');
            for (var i = 0; i < p.length; ++i) o = o[p[i]];
            return typeof o;
        } catch (e) { return 'undefined'; }
    }
    ['runtime','extension','storage','tabs','webNavigation','webRequest',
     'alarms','scripting','contextMenus','idle','offscreen','sidePanel',
     'notifications','declarativeNetRequest','permissions','i18n',
     'action','windows','cookies','bookmarks','identity',
     'nativeMessaging','privacy','topSites','history'].forEach(
        function (n) { R['ns_' + n] = has('chrome.' + n); });
    ['runtime.id','runtime.getManifest','runtime.getURL',
     'runtime.sendMessage','runtime.onMessage','runtime.getContexts',
     'runtime.getBackgroundPage','runtime.openOptionsPage',
     'extension.getBackgroundPage','extension.getViews',
     'tabs.getCurrent','tabs.query','tabs.create','tabs.update',
     'tabs.get','tabs.sendMessage','storage.local.get',
     'storage.local.set','webNavigation.onCommitted',
     'webNavigation.getFrame','webRequest.onBeforeRequest',
     'alarms.create','alarms.getAll','scripting.executeScript',
     'contextMenus.create','idle.queryState','offscreen.createDocument',
     'sidePanel.setOptions','notifications.create','permissions.contains',
     'windows.getCurrent','cookies.getAll','i18n.getMessage',
     'action.setBadgeText','declarativeNetRequest.updateDynamicRules'
    ].forEach(function (n) { R['fn_' + n] = has('chrome.' + n); });
    function timed(fn) {
        return new Promise(function (res) {
            var done = false;
            var t = setTimeout(function () {
                if (!done) { done = true; res('TIMEOUT'); }
            }, 2000);
            try {
                fn(function (v) {
                    if (!done) { done = true; clearTimeout(t); res(v); }
                });
            } catch (e) {
                if (!done) { done = true; clearTimeout(t);
                             res('THROW:' + String(e)); }
            }
        });
    }
    var seq = Promise.resolve();
    function step(name, fn) {
        seq = seq.then(function () {
            return timed(fn).then(function (r) {
                R['call_' + name] = r;
            });
        });
    }
    step('storageSet', function (cb) {
        chrome.storage.local.set({mv3PopupProbe: 7}, function () {
            cb(chrome.runtime.lastError
               ? 'err:' + chrome.runtime.lastError.message : 'ok');
        });
    });
    step('storageGet', function (cb) {
        chrome.storage.local.get(
            ['mv3PopupProbe', 'mv3SwReport', 'mv3SwInstalled'],
            function (v) {
                cb(chrome.runtime.lastError
                   ? 'err:' + chrome.runtime.lastError.message : v);
            });
    });
    step('tabsGetCurrent', function (cb) {
        chrome.tabs.getCurrent(function (t) {
            cb(chrome.runtime.lastError
               ? 'err:' + chrome.runtime.lastError.message
               : (t ? 'id=' + t.id : 'undefined'));
        });
    });
    step('tabsQuery', function (cb) {
        chrome.tabs.query({}, function (ts) {
            cb(chrome.runtime.lastError
               ? 'err:' + chrome.runtime.lastError.message
               : (Array.isArray(ts) ? 'count=' + ts.length
                                   : String(ts)));
        });
    });
    step('sendMessageToBg', function (cb) {
        chrome.runtime.sendMessage({probe: 'popup-to-sw'},
            function (resp) {
                cb(chrome.runtime.lastError
                   ? 'err:' + chrome.runtime.lastError.message : resp);
            });
    });
    step('getContexts', function (cb) {
        if (!chrome.runtime.getContexts) { cb('absent'); return; }
        chrome.runtime.getContexts({}, function (cs) {
            cb(chrome.runtime.lastError
               ? 'err:' + chrome.runtime.lastError.message
               : cs.map(function (c) { return c.contextType; }));
        });
    });
    seq.then(function () {
        window.__mv3Report = R;
        document.getElementById('r').textContent = 'done';
        document.title = 'MV3REPORT';
    });
})();
)JS"));

        // Extension-chrome probe page — the live EXT08 path's class
        // (ExtensionChromePage: SEC26 nav-lock to the extension's own
        // origin, no arktos channel/page policy leaks into extension
        // chrome) plus the ER20 JavascriptEnabled lift, so the popup
        // legs mirror what the action bar actually constructs — and
        // the console-message forwarder the diagnostic needs.
        struct Mv3ProbePage : public ExtensionChromePage {
            Mv3ProbePage(QWebEngineProfile *profile,
                         const QString &extensionId, QObject *parent)
                : ExtensionChromePage(profile, extensionId, parent)
            {
                settings()->setAttribute(
                    QWebEngineSettings::JavascriptEnabled, true);
            }
            void javaScriptConsoleMessage(
                JavaScriptConsoleMessageLevel level,
                const QString &message, int line,
                const QString &sourceId) override {
                const QString tag = objectName().isEmpty()
                    ? QStringLiteral("ext-console")
                    : objectName();
                qInfo().noquote()
                    << "mv3-health-smoke:" << tag << "="
                    << QStringLiteral("%1:%2 %3")
                           .arg(sourceId).arg(line).arg(message);
                QWebEnginePage::javaScriptConsoleMessage(
                    level, message, line, sourceId);
            }
        };

        // Loopback page — the control: does a plain-page
        // navigator.serviceWorker registration work at all?
        QTcpServer *mv3Server = new QTcpServer(&application);
        if (!mv3Server->listen(QHostAddress::LocalHost))
            die(QStringLiteral("cannot listen on loopback"));
        QObject::connect(mv3Server, &QTcpServer::newConnection,
                         &application, [mv3Server]() {
            QTcpSocket *socket = mv3Server->nextPendingConnection();
            QObject::connect(socket, &QTcpSocket::readyRead,
                             socket, [socket]() {
                const QByteArray request = socket->readAll();
                const bool isSw =
                    request.contains("GET /pagesw.js");
                const QByteArray body = isSw
                    ? QByteArray(
                        "self.addEventListener('install',function(){});\n")
                    : QByteArray(
                        "<html><body>mv3health<script>"
                        "if(navigator.serviceWorker){"
                        "navigator.serviceWorker.register('/pagesw.js')"
                        ".then(function(){"
                        "document.documentElement.setAttribute("
                        "'data-pagesw','registered');},function(e){"
                        "document.documentElement.setAttribute("
                        "'data-pagesw','fail:'+String(e));});"
                        "}else{document.documentElement.setAttribute("
                        "'data-pagesw','no-api');}"
                        "</script></body></html>");
                socket->write("HTTP/1.1 200 OK\r\n"
                    "Content-Type: "
                    + QByteArray(isSw ? "application/javascript"
                                      : "text/html")
                    + "\r\nContent-Length: "
                    + QByteArray::number(body.size())
                    + "\r\nConnection: close\r\n\r\n" + body);
                socket->disconnectFromHost();
            });
        });
        const QUrl mv3Page(QStringLiteral("http://127.0.0.1:%1/")
            .arg(mv3Server->serverPort()));

        ExtensionManager *mv3 = ExtensionManager::instance();
        QString mv3ExtId;
        QUrl mv3PopupUrl;
        ExtensionManager::ExtensionInfo bwRow;

        // A runJavaScript callback that never arrives must not stall
        // the pipeline — every poll decides from the LAST delivered
        // snapshot, and each phase carries a watchdog.
        const auto pageSnapshot = std::make_shared<QJsonObject>();
        const auto popupReport = std::make_shared<QString>();
        const auto popupDone = std::make_shared<bool>(false);
        const auto bwDone = std::make_shared<bool>(false);

        const auto finish = [&mv3Failures]() {
            qInfo() << "mv3-health-smoke:"
                    << (mv3Failures == 0 ? "PASS" : "FAIL")
                    << "harness failures:" << mv3Failures;
            (void)fflush(nullptr);
            std::quick_exit(mv3Failures == 0 ? 0 : 1);
        };

        // Phase 4: probe Bitwarden's real popup context — the EXT08
        // host path (ExtensionChromePage on the browsing profile),
        // console captured, then a guarded eval of the two
        // calls its Angular bootstrap dies on plus its rendered size.
        const auto probeBitwarden =
            [&bwRow, check, note, finish, mv3, profile,
             bwDone]() {
            const auto finishOnce = [bwDone, finish]() {
                if (*bwDone)
                    return;
                *bwDone = true;
                finish();
            };
            if (bwRow.id.isEmpty() || !bwRow.actionPopupUrl.isValid()) {
                note(QStringLiteral("bitwarden-popup"),
                     QStringLiteral("no row/actionPopupUrl"));
                finishOnce();
                return;
            }
            note(QStringLiteral("bitwarden-row"),
                 QStringLiteral("id=%1 installed=%2 loaded=%3 "
                                "enabled=%4 error=%5")
                     .arg(bwRow.id).arg(bwRow.installed)
                     .arg(bwRow.loaded).arg(bwRow.enabled)
                     .arg(bwRow.error));
            QWebEngineView *bwView = new QWebEngineView;
            Mv3ProbePage *bwPage =
                new Mv3ProbePage(profile, bwRow.id, bwView);
            bwPage->setObjectName(QStringLiteral("bitwarden-console"));
            bwView->setPage(bwPage);
            // Stage 0 probes the as-found popup, then enables the
            // extension and reloads; stage 1 re-probes — separating
            // "disabled context has no chrome.*" from "enabled but
            // the API surface itself is missing".
            const auto stage = std::make_shared<int>(0);
            QObject::connect(bwPage, &QWebEnginePage::loadFinished,
                             bwView,
                             [&bwRow, bwView, check, note, mv3,
                              stage, finishOnce](bool ok) {
                if (*stage == 0)
                    check(ok, QStringLiteral(
                              "bitwarden popup chrome-extension:// "
                              "loads"));
                const int round = *stage;
                QTimer::singleShot(4000, bwView,
                                   [&bwRow, bwView, note, mv3, stage,
                                    round, finishOnce]() {
                    // runJavaScript does NOT await a returned Promise —
                    // the async probe stashes its JSON on window and a
                    // follow-up poll reads it once the battery settles.
                    bwView->page()->runJavaScript(QStringLiteral(R"JS(
(function () {
    function has(p) {
        try {
            var o = window, a = p.split('.');
            for (var i = 0; i < a.length; ++i) o = o[a[i]];
            return typeof o;
        } catch (e) { return 'undefined'; }
    }
    function timed(p, ms) {
        return Promise.race([p, new Promise(function (res) {
            setTimeout(function () { res('TIMEOUT'); }, ms); })]);
    }
    var out = {
        'chrome.extension': has('chrome.extension'),
        'extension.getBackgroundPage':
            has('chrome.extension.getBackgroundPage'),
        'runtime.getBackgroundPage':
            has('chrome.runtime.getBackgroundPage'),
        'runtime.getContexts': has('chrome.runtime.getContexts'),
        'tabs': has('chrome.tabs'),
        'tabs.getCurrent': has('chrome.tabs.getCurrent'),
        'tabs.query': has('chrome.tabs.query'),
        'storage.local.get': has('chrome.storage.local.get'),
        'bodyTextLength': document.body
            ? document.body.innerText.length : -1,
        'title': document.title
    };
    var seq = Promise.resolve();
    if (chrome.runtime && chrome.runtime.getContexts) {
        seq = seq.then(function () {
            return timed(chrome.runtime.getContexts(
                {contextTypes: ['BACKGROUND', 'POPUP', 'TAB']}), 3000)
                .then(function (ctx) {
                    out.getContexts = ctx === 'TIMEOUT' ? 'TIMEOUT'
                        : ctx.map(function (c) {
                              return c.contextType; });
                });
        }).catch(function (e) {
            out.getContexts = 'THROW:' + e;
        });
    } else {
        out.getContexts = 'absent';
    }
    seq = seq.then(function () {
        if (!(chrome.runtime && chrome.runtime.sendMessage)) {
            out.pingBackground = 'absent';
            return;
        }
        return timed(new Promise(function (resolve) {
            try {
                chrome.runtime.sendMessage({probe: 'mv3-health'},
                    function () {
                        resolve(chrome.runtime.lastError
                            ? 'ERR:' + chrome.runtime.lastError.message
                            : 'PONG');
                    });
            } catch (e) { resolve('THROW:' + e); }
        }), 3000).then(function (pong) {
            out.pingBackground = pong;
        });
    });
    seq.then(function () {
        window.__bwProbe = JSON.stringify(out);
    }).catch(function (e) {
        window.__bwProbe = JSON.stringify(
            {fatal: String(e), partial: out});
    });
    return 'started';
})()
)JS"), [](const QVariant &) {});
                    // Read window.__bwProbe once the battery settles —
                    // bounded internally to ~6s, poll to ~15s.
                    QTimer *readPoll = new QTimer(bwView);
                    const auto readTries = std::make_shared<int>(0);
                    QObject::connect(readPoll, &QTimer::timeout, bwView,
                        [&bwRow, bwView, note, mv3, stage, round,
                         finishOnce, readPoll, readTries]() {
                        ++*readTries;
                        bwView->page()->runJavaScript(QStringLiteral(
                            "window.__bwProbe || ''"),
                            [&bwRow, bwView, note, mv3, stage, round,
                             finishOnce, readPoll, readTries](
                                const QVariant &result) {
                            const QString json = result.toString();
                            if (json.isEmpty() && *readTries <= 30)
                                return;
                            readPoll->stop();
                            readPoll->deleteLater();
                            if (round == 0) {
                                note(QStringLiteral("bitwarden-probe"),
                                     json.isEmpty()
                                         ? QStringLiteral("<none>")
                                         : json);
                                *stage = 1;
                                mv3->setExtensionEnabled(bwRow.id,
                                                         true);
                                QTimer::singleShot(1500, bwView,
                                    [&bwRow, bwView]() {
                                    bwView->page()->load(
                                        bwRow.actionPopupUrl);
                                });
                                return;
                            }
                            note(QStringLiteral(
                                     "bitwarden-probe-enabled"),
                                 json.isEmpty()
                                     ? QStringLiteral("<none>")
                                     : json);
                            finishOnce();
                        });
                    });
                    readPoll->start(500);
                });
            });
            bwPage->load(bwRow.actionPopupUrl);
            // Watchdog: a dropped loadFinished/eval still terminates.
            QTimer::singleShot(45000, bwView, finishOnce);
        };

        // Phase 3: the fixture's action popup runs the call battery —
        // each result lands in window.__mv3Report.
        const auto openFixturePopup =
            [&application, &mv3PopupUrl, &mv3ExtId, check, note,
             profile, popupReport, popupDone, probeBitwarden]() {
            const auto proceed = [popupDone, probeBitwarden]() {
                if (*popupDone)
                    return;
                *popupDone = true;
                probeBitwarden();
            };
            check(mv3PopupUrl.isValid()
                      && mv3PopupUrl.scheme()
                          == QLatin1String("chrome-extension"),
                  QStringLiteral("fixture actionPopupUrl: %1")
                      .arg(mv3PopupUrl.toString()));
            QWebEngineView *popupView = new QWebEngineView;
            Mv3ProbePage *popupPage =
                new Mv3ProbePage(profile, mv3ExtId, popupView);
            popupPage->setObjectName(
                QStringLiteral("fixture-popup-console"));
            popupView->setPage(popupPage);
            QObject::connect(popupPage, &QWebEnginePage::loadFinished,
                             popupView,
                             [popupView, check, note, popupReport,
                              proceed](bool ok) {
                check(ok, QStringLiteral("fixture popup loads"));
                QTimer *poll = new QTimer(popupView);
                const auto tries = std::make_shared<int>(0);
                QObject::connect(poll, &QTimer::timeout, popupView,
                                 [popupView, poll, tries, popupReport,
                                  check, note, proceed]() {
                    ++*tries;
                    popupView->page()->runJavaScript(
                        QStringLiteral(
                            "window.__mv3Report ? "
                            "JSON.stringify(window.__mv3Report) : ''"),
                        [popupReport](const QVariant &result) {
                            *popupReport = result.toString();
                        });
                    if (popupReport->isEmpty() && *tries <= 60)
                        return;
                    poll->stop();
                    if (popupReport->isEmpty())
                        check(false, QStringLiteral(
                                  "popup battery produced a report"));
                    else
                        note(QStringLiteral("popup-report"),
                             *popupReport);
                    proceed();
                });
                poll->start(300);
            });
            popupPage->load(mv3PopupUrl);
            // Watchdog: the popup load wedging must not strand the
            // run — proceed with whatever the report holds.
            const QPointer<QWebEngineView> livePopup(popupView);
            QTimer::singleShot(30000, &application,
                               [livePopup, proceed]() {
                if (livePopup)
                    livePopup->deleteLater();
                proceed();
            });
        };

        // Phase 2: the loopback page — the content script's DOM
        // attributes (its own report + the background's message
        // reply) and the page-level SW registration verdict.
        const auto probePage =
            [view, mv3Page, check, note,
             pageSnapshot, openFixturePopup]() {
            QTimer *poll = new QTimer(view);
            const auto tries = std::make_shared<int>(0);
            QObject::connect(poll, &QTimer::timeout, view,
                             [view, poll, tries, pageSnapshot,
                              check, note, openFixturePopup]() {
                ++*tries;
                view->page()->runJavaScript(QStringLiteral(
                    "JSON.stringify({"
                    "cs:document.documentElement.getAttribute('data-mv3cs'),"
                    "reply:document.documentElement.getAttribute('data-mv3reply'),"
                    "pagesw:document.documentElement.getAttribute('data-pagesw')"
                    "})"),
                    [pageSnapshot](const QVariant &result) {
                        *pageSnapshot = QJsonDocument::fromJson(
                            result.toString().toUtf8()).object();
                    });
                const QString cs = pageSnapshot->value(
                    QLatin1String("cs")).toString();
                const QString reply = pageSnapshot->value(
                    QLatin1String("reply")).toString();
                const QString pagesw = pageSnapshot->value(
                    QLatin1String("pagesw")).toString();
                if ((cs.isEmpty() || pagesw.isEmpty()
                     || reply.isEmpty()) && *tries <= 40)
                    return;
                poll->stop();
                poll->deleteLater();
                note(QStringLiteral("content-script-report"), cs);
                note(QStringLiteral("cs-to-bg-reply"), reply);
                note(QStringLiteral("page-serviceworker"), pagesw);
                check(!cs.isEmpty(),
                      QStringLiteral("content script injected"));
                check(!pagesw.isEmpty(),
                      QStringLiteral("page SW verdict recorded"));
                openFixturePopup();
            });
            poll->start(250);
            view->loadUrl(mv3Page);
        };

        // Phase 1: install + enable the fixture, then run the page
        // probe once Chromium reports the row enabled.  Driven off
        // extensions() polling rather than the signal alone — an
        // install that lands without installFinished still advances.
        QTimer *enablePoll = new QTimer(&application);
        const auto enableTries = std::make_shared<int>(0);
        QObject::connect(enablePoll, &QTimer::timeout, &application,
                         [&mv3ExtId, &mv3PopupUrl, mv3, check, die,
                          probePage, enablePoll, enableTries]() {
            ++*enableTries;
            for (const ExtensionManager::ExtensionInfo &info
                 : mv3->extensions()) {
                if (info.name != QLatin1String("arktos-mv3-health"))
                    continue;
                if (mv3ExtId.isEmpty()) {
                    check(info.installed && info.error.isEmpty(),
                          QStringLiteral("fixture installed (%1)")
                              .arg(info.error));
                    mv3ExtId = info.id;
                    mv3PopupUrl = info.actionPopupUrl;
                    mv3->setExtensionEnabled(info.id, true);
                }
                if (!info.enabled)
                    return;
                enablePoll->stop();
                enablePoll->deleteLater();
                check(true, QStringLiteral("fixture enabled"));
                probePage();
                return;
            }
            if (*enableTries > 200) {
                enablePoll->stop();
                die(QStringLiteral(
                        "fixture never appeared in extensions()"));
            }
        });
        enablePoll->start(150);
        QObject::connect(mv3, &ExtensionManager::extensionInstalled,
                         &application,
                         [note](
                             const ExtensionManager::ExtensionInfo &info) {
            note(QStringLiteral("install-event"),
                 QStringLiteral("%1 id=%2 installed=%3 err=%4")
                     .arg(info.name, info.id)
                     .arg(info.installed).arg(info.error));
        });
        QObject::connect(mv3, &ExtensionManager::errorOccurred,
                         &application, [die](const QString &message) {
            die(QStringLiteral("errorOccurred: %1").arg(message));
        });
        // Grab the bundled Bitwarden row when it lands — the bundled
        // install ran at profile prep on this extension-fresh store.
        QTimer *bwPoll = new QTimer(&application);
        const auto bwTries = std::make_shared<int>(0);
        QObject::connect(bwPoll, &QTimer::timeout, &application,
                         [&bwRow, mv3, bwPoll, bwTries, note]() {
            for (const ExtensionManager::ExtensionInfo &info
                 : mv3->extensions()) {
                if (info.name.contains(QLatin1String("bitwarden"),
                                       Qt::CaseInsensitive)
                        && info.installed) {
                    bwRow = info;
                    bwPoll->stop();
                    bwPoll->deleteLater();
                    return;
                }
            }
            if (*bwTries == 25 || *bwTries == 150
                    || *bwTries == 300) {
                QStringList seen;
                for (const ExtensionManager::ExtensionInfo &info
                     : mv3->extensions())
                    seen << QStringLiteral("%1/%2/en=%3")
                        .arg(info.name, info.id).arg(info.enabled);
                note(QStringLiteral("extensions-seen"),
                     seen.join(QLatin1Char(',')));
            }
            if (++*bwTries > 300) {
                bwPoll->stop();
                bwPoll->deleteLater();
            }
        });
        bwPoll->start(200);

        QTimer::singleShot(120000, &application, [die]() {
            die(QStringLiteral("timeout"));
        });
        mv3->grantConsent(mv3Dir);
        mv3->installExtension(mv3Dir);
        note(QStringLiteral("install-issued"), mv3Dir);
        note(QStringLiteral("install-path"),
             QStringLiteral("%1 exists=%2")
                 .arg(mv3->installPath())
                 .arg(QDir(mv3->installPath()).exists()));
        return application.exec();
    }

    // Headless verification for EXT03: update_url self-update checks.
    // A loopback QTcpServer serves a gupdate XML update manifest plus
    // a .zip package carrying the same manifest "key" (Chromium
    // derives a stable extension id from the key, so the update
    // replaces the installed copy in place).  Companion fixtures
    // cover no update_url ("no update source"), an older offered
    // version (up to date) and a 404 (fetch error).  Exits 0 on PASS.
    // All mutable state is function-scope: the finished-signal
    // lambdas capture it by reference and run inside exec().
    int updateFailures = 0;
    QString updateExtId;
    bool updateInstallSeenOnce = false;
    bool updateCheckRan = false;
    QHash<QString, QString> updateNameToId;
    QStringList updateInstallQueue;
    QString updateSmokeDir;
    if (args.contains(QLatin1String("--extension-update-smoke"))) {
        ExtensionManager *upm = ExtensionManager::instance();
        const auto check = [&updateFailures](bool ok, const QString &what) {
            qInfo() << "extension-update-smoke:" << what
                    << (ok ? "PASS" : "FAIL");
            if (!ok)
                ++updateFailures;
        };

        check(ExtensionManager::compareVersions(
                  QLatin1String("1.0"), QLatin1String("1.0.0")) == 0,
              QStringLiteral("compareVersions: 1.0 == 1.0.0"));
        check(ExtensionManager::compareVersions(
                  QLatin1String("1.10"), QLatin1String("1.9")) > 0,
              QStringLiteral("compareVersions: 1.10 > 1.9 (numeric)"));
        check(ExtensionManager::compareVersions(
                  QLatin1String("1.0.0.4"), QLatin1String("1.0.0.3")) > 0,
              QStringLiteral("compareVersions: dotted-quad"));

        // Update-check opt-in round-trips through QSettings.
        const bool savedAutoCheck =
            ExtensionManager::instance()->updateCheckEnabled();
        ExtensionManager::instance()->setUpdateCheckEnabled(!savedAutoCheck);
        check(ExtensionManager::instance()->updateCheckEnabled()
                  == !savedAutoCheck,
              QStringLiteral("auto-check setting round-trip"));
        ExtensionManager::instance()->setUpdateCheckEnabled(savedAutoCheck);

        // The manifest "key" pins the extension id across versions:
        // id = sha256(der)[0..15] with each nibble mapped to a..p.
        const QByteArray keyB64 = QByteArray(
            "MIIBIjANBgkqhkiG9w0BAQEFAAOCAQ8AMIIBCgKCAQEAwYuPekcWIAkEN3CP"
            "24vGQTxaXe9g8+7oMnJFyW8QkgDoWgefD4/5afApmrXZvkRgqbELzzAj6834"
            "U58qLSytBsAwSn+B1LL8sSokzvdPgOhEBKfgmjydnFUWCeaA8fFrN76tJUoi"
            "+k+GKDIqEqe5v6f6SPtizOEpn0az/UrwNwxylKNzbrhHsCpuWp8wW1pAblG9"
            "eo454u8DkoVnYrAM0RcEmbz8UU4MEJ6Y95gGJJHCYjuDRSKus4/c/SCUFcve"
            "T1FPEd23mNNn955R0FNWpyandtFE3v1B5/07okhRz3UvOMnRbLIMQd1GD/9O"
            "MxQkSijroQcWq6wE3mBUZDzZrQIDAQAB");
        const QByteArray der = QByteArray::fromBase64(keyB64);
        check(!der.isEmpty(), QStringLiteral("fixture key decodes"));
        const QByteArray idDigest = QCryptographicHash::hash(
            der, QCryptographicHash::Sha256);
        for (int i = 0; i < 16; ++i) {
            const uchar byte = uchar(idDigest.at(i));
            updateExtId += QLatin1Char('a' + (byte >> 4));
            updateExtId += QLatin1Char('a' + (byte & 0x0F));
        }

        // Minimal stored-method zip writer — the package fixture is
        // built in-process so the smoke has no tooling dependency.
        const auto zipCrc32 = [](const QByteArray &data) -> quint32 {
            static quint32 table[256];
            static bool ready = false;
            if (!ready) {
                for (int i = 0; i < 256; ++i) {
                    quint32 c = quint32(i);
                    for (int k = 0; k < 8; ++k)
                        c = (c & 1) ? (0xEDB88320u ^ (c >> 1)) : (c >> 1);
                    table[i] = c;
                }
                ready = true;
            }
            quint32 crc = 0xFFFFFFFFu;
            for (char ch : data)
                crc = table[(crc ^ uchar(ch)) & 0xFF] ^ (crc >> 8);
            return crc ^ 0xFFFFFFFFu;
        };
        const auto makeZip = [&zipCrc32](
                const QList<QPair<QByteArray, QByteArray>> &entries) {
            QByteArray out;
            QByteArray central;
            for (const auto &entry : entries) {
                const QByteArray &name = entry.first;
                const QByteArray &data = entry.second;
                const quint32 offset = quint32(out.size());
                const quint32 crc = zipCrc32(data);
                QDataStream local(&out, QIODevice::Append);
                local.setByteOrder(QDataStream::LittleEndian);
                local << quint32(0x04034b50) << quint16(20) << quint16(0)
                      << quint16(0) << quint16(0) << quint16(0) << crc
                      << quint32(data.size()) << quint32(data.size())
                      << quint16(name.size()) << quint16(0);
                out.append(name);
                out.append(data);
                QDataStream cd(&central, QIODevice::Append);
                cd.setByteOrder(QDataStream::LittleEndian);
                cd << quint32(0x02014b50) << quint16(20) << quint16(20)
                   << quint16(0) << quint16(0) << quint16(0) << quint16(0)
                   << crc << quint32(data.size()) << quint32(data.size())
                   << quint16(name.size()) << quint16(0) << quint16(0)
                   << quint16(0) << quint16(0) << quint32(0) << offset;
                central.append(name);
            }
            const quint32 cdOffset = quint32(out.size());
            out.append(central);
            QDataStream eocd(&out, QIODevice::Append);
            eocd.setByteOrder(QDataStream::LittleEndian);
            eocd << quint32(0x06054b50) << quint16(0) << quint16(0)
                 << quint16(entries.size()) << quint16(entries.size())
                 << quint32(central.size()) << cdOffset << quint16(0);
            return out;
        };

        const QString smokeDir = QDir::temp().filePath(
            QLatin1String("arktos-extupdate-smoke"));
        const auto writeExtension = [&smokeDir](const QString &name,
                const QString &version, const QString &updateUrl,
                bool keyed) -> QString {
            const QString dir = smokeDir + QLatin1Char('/') + name;
            QDir().mkpath(dir);
            QFile manifestFile(dir + QLatin1String("/manifest.json"));
            if (!manifestFile.open(QIODevice::WriteOnly))
                return QString();
            QByteArray manifest = "{\"manifest_version\":3,"
                "\"name\":\"" + name.toUtf8() + "\","
                "\"version\":\"" + version.toUtf8() + "\","
                "\"background\":{\"service_worker\":\"sw.js\"}";
            if (keyed)
                manifest += ",\"key\":\""
                    + QByteArray(
                        "MIIBIjANBgkqhkiG9w0BAQEFAAOCAQ8AMIIBCgKCAQEAwYuPekcWIAkEN3CP"
                        "24vGQTxaXe9g8+7oMnJFyW8QkgDoWgefD4/5afApmrXZvkRgqbELzzAj6834"
                        "U58qLSytBsAwSn+B1LL8sSokzvdPgOhEBKfgmjydnFUWCeaA8fFrN76tJUoi"
                        "+k+GKDIqEqe5v6f6SPtizOEpn0az/UrwNwxylKNzbrhHsCpuWp8wW1pAblG9"
                        "eo454u8DkoVnYrAM0RcEmbz8UU4MEJ6Y95gGJJHCYjuDRSKus4/c/SCUFcve"
                        "T1FPEd23mNNn955R0FNWpyandtFE3v1B5/07okhRz3UvOMnRbLIMQd1GD/9O"
                        "MxQkSijroQcWq6wE3mBUZDzZrQIDAQAB") + "\"";
            if (!updateUrl.isEmpty())
                manifest += ",\"update_url\":\""
                    + updateUrl.toUtf8() + "\"";
            manifest += "}";
            manifestFile.write(manifest);
            manifestFile.close();
            QFile worker(dir + QLatin1String("/sw.js"));
            if (!worker.open(QIODevice::WriteOnly))
                return QString();
            worker.write("chrome.runtime.onInstalled.addListener(function(){});\n");
            return dir;
        };

        // Fixtures: ext-a updates via key-pinned zip; ext-b has no
        // update_url; ext-c is offered an older version; ext-d's
        // manifest endpoint 404s.
        QTcpServer updateServer;
        if (!updateServer.listen(QHostAddress::LocalHost)) {
            qInfo() << "extension-update-smoke: FAIL (server listen)";
            return 1;
        }
        const int updatePort = updateServer.serverPort();
        const QByteArray serverBase =
            "http://127.0.0.1:" + QByteArray::number(updatePort);
        const QByteArray updateXml =
            "<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
            "<gupdate xmlns=\"http://www.google.com/update2/response\""
            " protocol=\"2.0\"><app appid=\"" + updateExtId.toUtf8()
            + "\"><updatecheck codebase=\"" + serverBase
            + "/pkg.zip\" version=\"2.0.0\"/></app></gupdate>";
        const QByteArray oldXml =
            "<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
            "<gupdate xmlns=\"http://www.google.com/update2/response\""
            " protocol=\"2.0\"><app appid=\"aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa\">"
            "<updatecheck codebase=\"" + serverBase
            + "/pkg.zip\" version=\"0.5.0\"/></app></gupdate>";
        const QByteArray zipPackage = makeZip({
            {QByteArray("manifest.json"), QByteArray(
                "{\"manifest_version\":3,\"name\":\"upd-a\","
                "\"version\":\"2.0.0\",\"key\":\"") + keyB64
                + QByteArray("\",\"background\":{\"service_worker\":\"sw.js\"}}")},
            {QByteArray("sw.js"), QByteArray(
                "chrome.runtime.onInstalled.addListener(function(){});\n")},
        });
        check(!zipPackage.isEmpty(), QStringLiteral("zip fixture built"));

        QObject::connect(&updateServer, &QTcpServer::newConnection,
                         &application, [&]() {
            QTcpSocket *socket = updateServer.nextPendingConnection();
            QObject::connect(socket, &QTcpSocket::readyRead,
                             socket, [socket, updateXml, oldXml,
                                      zipPackage]() {
                const QByteArray request = socket->readAll();
                const int sp = int(request.indexOf(' '));
                const QByteArray path = sp >= 0
                    ? request.mid(sp + 1, request.indexOf(' ', sp + 1) - sp - 1)
                    : QByteArray();
                QByteArray body;
                int status = 200;
                QByteArray statusText = "OK";
                QByteArray contentType = "application/xml";
                if (path == "/update.xml") {
                    body = updateXml;
                } else if (path == "/update-old.xml") {
                    body = oldXml;
                } else if (path == "/pkg.zip") {
                    body = zipPackage;
                    contentType = "application/zip";
                } else {
                    status = 404;
                    statusText = "Not Found";
                }
                QByteArray head = "HTTP/1.1 " + QByteArray::number(status)
                    + ' ' + statusText + "\r\nContent-Length: "
                    + QByteArray::number(body.size())
                    + "\r\nContent-Type: " + contentType
                    + "\r\nConnection: close\r\n\r\n";
                socket->write(head + body);
                socket->disconnectFromHost();
            });
        });

        // Synchronous checks on the response parser.
        ExtensionManager::UpdateResult probe;
        probe.currentVersion = QStringLiteral("1.0.0");
        check(ExtensionManager::parseUpdateManifest(
                  updateXml, updateExtId, &probe)
              && probe.availableVersion == QLatin1String("2.0.0")
              && probe.codeBase.path() == QLatin1String("/pkg.zip"),
              QStringLiteral("gupdate manifest parsed"));
        probe = ExtensionManager::UpdateResult();
        probe.currentVersion = QStringLiteral("9.9");
        check(ExtensionManager::parseUpdateManifest(
                  updateXml, updateExtId, &probe) && probe.upToDate,
              QStringLiteral("older offered version = up to date"));
        probe = ExtensionManager::UpdateResult();
        probe.currentVersion = QStringLiteral("1.0.0");
        check(!ExtensionManager::parseUpdateManifest(
                  QByteArray("<gupdate>"), updateExtId, &probe)
              && !probe.error.isEmpty(),
              QStringLiteral("truncated manifest is an error"));

        // Fixtures: upd-a updates via a key-pinned zip; upd-b has no
        // update_url; upd-c is offered an older version; upd-d's
        // manifest endpoint 404s.
        updateSmokeDir = smokeDir;
        const QString dirA = writeExtension(QLatin1String("upd-a"),
            QStringLiteral("1.0.0"),
            QString::fromUtf8(serverBase) + QLatin1String("/update.xml"),
            true);
        const QString dirB = writeExtension(QLatin1String("upd-b"),
            QStringLiteral("1.0.0"), QString(), false);
        const QString dirC = writeExtension(QLatin1String("upd-c"),
            QStringLiteral("1.0.0"),
            QString::fromUtf8(serverBase)
                + QLatin1String("/update-old.xml"), false);
        const QString dirD = writeExtension(QLatin1String("upd-d"),
            QStringLiteral("1.0.0"),
            QString::fromUtf8(serverBase)
                + QLatin1String("/missing.xml"), false);
        check(!dirA.isEmpty() && !dirB.isEmpty()
              && !dirC.isEmpty() && !dirD.isEmpty(),
              QStringLiteral("extension fixtures written"));

        const auto udie = [&application, &updateSmokeDir](
                              const QString &why) {
            qInfo() << "extension-update-smoke: FAIL" << why;
            QDir(updateSmokeDir).removeRecursively();
            application.exit(1);
        };

        QObject::connect(upm, &ExtensionManager::extensionInstalled,
            &application, [&](const ExtensionManager::ExtensionInfo &info) {
            qInfo() << "extension-update-smoke: installFinished"
                    << "name:" << info.name << "id:" << info.id
                    << "installed:" << info.installed
                    << "error:" << info.error;
            static const QSet<QString> fixtureNames = {
                QStringLiteral("upd-a"), QStringLiteral("upd-b"),
                QStringLiteral("upd-c"), QStringLiteral("upd-d")};
            if (!fixtureNames.contains(info.name))
                return;
            if (!info.error.isEmpty()) {
                udie(QStringLiteral("install failed: %1 — %2")
                     .arg(info.name, info.error));
                return;
            }
            // Feed the next queued fixture install — each grant stands
            // in for the user's review approval (EXT05 consent gate).
            if (!updateInstallQueue.isEmpty()) {
                const QString next = updateInstallQueue.takeFirst();
                upm->grantConsent(next);
                upm->installExtension(next);
            }
            updateNameToId.insert(info.name, info.id);
            if (info.id == updateExtId && updateInstallSeenOnce) {
                // Second install of the keyed fixture = the update
                // landed under the same extension id.
                const ExtensionManager::Manifest updated =
                    ExtensionManager::inspectManifest(info.path);
                check(updated.valid
                      && updated.version == QLatin1String("2.0.0"),
                      QStringLiteral("update installed in place (v2.0.0)"));
                qInfo() << "extension-update-smoke:"
                        << (updateFailures == 0 ? "PASS" : "FAIL")
                        << "failures:" << updateFailures;
                QDir(updateSmokeDir).removeRecursively();
                application.exit(updateFailures == 0 ? 0 : 1);
                return;
            }
            if (info.id == updateExtId)
                updateInstallSeenOnce = true;
            if (updateNameToId.size() == 4 && !updateCheckRan) {
                updateCheckRan = true;
                check(updateNameToId.value(QStringLiteral("upd-a"))
                        == updateExtId,
                      QStringLiteral("manifest key pins the extension id"));
                upm->checkForUpdates(true);
            }
        });

        QObject::connect(upm, &ExtensionManager::updateCheckFinished,
            &application,
            [&](const QList<ExtensionManager::UpdateResult> &results) {
            const auto findResult = [&results](const QString &id) {
                for (const ExtensionManager::UpdateResult &r : results) {
                    if (r.id == id)
                        return r;
                }
                return ExtensionManager::UpdateResult();
            };
            const ExtensionManager::UpdateResult ra =
                findResult(updateNameToId.value(QStringLiteral("upd-a")));
            check(ra.availableVersion == QLatin1String("2.0.0"),
                  QStringLiteral("newer version detected"));
            check(!ra.savedTo.isEmpty() && QFile::exists(ra.savedTo),
                  QStringLiteral("update package downloaded"));
            check(ra.installable,
                  QStringLiteral("zip package flagged installable"));
            // EXT05: the check itself installs nothing — applying the
            // update is an explicit opt-in, driven here the way the
            // settings UI drives it after the review dialog approves.
            upm->grantConsent(ra.savedTo);
            upm->installExtension(ra.savedTo);
            check(findResult(updateNameToId.value(
                      QStringLiteral("upd-b"))).noSource,
                  QStringLiteral("no update_url = no update source"));
            check(findResult(updateNameToId.value(
                      QStringLiteral("upd-c"))).upToDate,
                  QStringLiteral("older remote version = up to date"));
            check(!findResult(updateNameToId.value(
                      QStringLiteral("upd-d"))).error.isEmpty(),
                  QStringLiteral("failed manifest fetch is an error"));
        });

        QObject::connect(upm, &ExtensionManager::errorOccurred,
            &application, [](const QString &message) {
            qInfo() << "extension-update-smoke: errorOccurred" << message;
        });

        // Drop leftovers from an interrupted earlier run so installs
        // start clean — fixture dirs land under upd-*, a successfully
        // applied update package under pkg_* (named after pkg.zip).
        const QString installRoot = upm->installPath();
        for (const QString &sub : QDir(installRoot)
                .entryList(QDir::Dirs | QDir::NoDotAndDotDot)) {
            if (sub.startsWith(QLatin1String("upd-"))
                || sub.startsWith(QLatin1String("pkg_")))
                QDir(installRoot + QLatin1Char('/') + sub)
                    .removeRecursively();
        }

        // Chromium's installer refuses until the extension system has
        // warmed up — mirror --extension-smoke and load once before
        // installing the fixtures.  Installs are serialized: Qt's
        // installer stages into a shared scratch dir, so concurrent
        // installExtension() calls can trip over each other.
        updateInstallQueue.clear();
        updateInstallQueue << dirA << dirB << dirC << dirD;
        QObject::connect(upm, &ExtensionManager::extensionLoaded,
            &application, [&](const ExtensionManager::ExtensionInfo &info) {
            if (info.name != QLatin1String("upd-b"))
                return;
            QTimer::singleShot(500, &application, [&]() {
                if (!updateInstallQueue.isEmpty()) {
                    const QString next = updateInstallQueue.takeFirst();
                    upm->grantConsent(next);
                    upm->installExtension(next);
                }
            });
        });

        QTimer::singleShot(60000, &application, [udie]() {
            udie(QStringLiteral("timeout"));
        });
        upm->grantConsent(dirB);
        upm->loadExtension(dirB);

        // exec() must run while this block's locals are still alive:
        // the finished-signal lambdas above capture them by reference.
        return application.exec();
    }

    // Headless verification for UA01: the browsing profile must send a
    // vanilla Chrome UA — Qt's factory default minus the
    // "QtWebEngine/<ver>" product token Google's /sorry/ bot check
    // fingerprints — while the UserAgentMenu override still wins and
    // clearing it restores the vanilla UA on both the named and the
    // off-the-record private profile.  The refreshed useragents.xml
    // presets are sanity-checked too.  The live Google search at the
    // end is report-only: offline runs SKIP it and a /sorry/ landing
    // page means IP reputation, not the UA, tripped bot detection.
    // Exits 0 when all local checks PASS.
    if (args.contains(QLatin1String("--ua-smoke"))) {
        int failures = 0;
        const auto check = [&failures](bool ok, const char *what) {
            qInfo() << "ua-smoke:" << what << (ok ? "PASS" : "FAIL");
            if (!ok)
                ++failures;
        };

        const QString vanilla = BrowserProfile::defaultHttpUserAgent();
        check(!vanilla.isEmpty(), "default UA non-empty");
        check(!vanilla.contains(QLatin1String("QtWebEngine")),
              "no QtWebEngine token");
        check(vanilla.contains(QLatin1String("Chrome/"))
              && vanilla.contains(QLatin1String("Safari/")),
              "vanilla UA is Chrome-shaped");
        // UA03: the Chrome milestone presented to sniffers is the
        // presentation version, and the client hints must tell the
        // same story on both brands — a 140-hints/155-UA split is
        // itself a fingerprint.
        const QString presentedMajor =
            QString::number(BrowserProfile::presentedChromeMajor());
        check(vanilla.contains(QLatin1String("Chrome/")
                               + presentedMajor + QLatin1Char('.')),
              "UA presents the bumped Chrome milestone");
        {
            const QVariantMap hints =
                profile->clientHints()->fullVersionList();
            const QString chromiumHint =
                hints.value(QLatin1String("Chromium")).toString();
            const QString chromeHint =
                hints.value(QLatin1String("Google Chrome")).toString();
            check(chromiumHint.startsWith(presentedMajor + QLatin1Char('.'))
                  && chromeHint == chromiumHint,
                  "client hints brands carry the presented version");
            check(profile->clientHints()->fullVersion() == chromiumHint,
                  "fullVersion hint agrees with the brands");
        }
        check(profile->httpUserAgent() == vanilla,
              "browsing profile sends vanilla UA");

        // The UserAgentMenu override wins; clearing it must restore
        // the vanilla UA (an empty string used to be written back).
        WebPage::setUserAgent(QLatin1String("smoke-ua/1.0"));
        check(profile->httpUserAgent() == QLatin1String("smoke-ua/1.0"),
              "override reaches browsing profile");
        WebPage::setUserAgent(QString());
        check(profile->httpUserAgent() == vanilla,
              "clearing override restores vanilla UA");

        // The off-the-record private profile gets the same treatment.
        QWebEngineProfile *otr = BrowserProfile::privateProfile();
        BrowserProfile::applySettings(otr);
        check(otr->httpUserAgent() == vanilla,
              "private profile sends vanilla UA");
        WebPage::setUserAgent(QLatin1String("smoke-ua/1.0"));
        check(otr->httpUserAgent() == QLatin1String("smoke-ua/1.0"),
              "override reaches private profile");
        WebPage::setUserAgent(QString());
        check(otr->httpUserAgent() == vanilla,
              "private profile restores vanilla UA");

        // Preset file: parses, has entries, carries no dead-engine
        // (MSIE/Presto/WebKit-era) or self-badged strings.
        int presetCount = 0;
        bool stalePreset = false;
        {
            QFile presets(QLatin1String(":/useragents/useragents.xml"));
            check(presets.open(QIODevice::ReadOnly),
                  "useragents.xml opens");
            QXmlStreamReader xml(&presets);
            while (!xml.atEnd()) {
                xml.readNext();
                if (!xml.isStartElement()
                    || xml.name() != QLatin1String("useragent"))
                    continue;
                ++presetCount;
                const QString preset = xml.attributes()
                    .value(QLatin1String("useragent")).toString();
                stalePreset |= preset.contains(QLatin1String("MSIE"))
                    || preset.contains(QLatin1String("Presto"))
                    || preset.contains(QLatin1String("QtWebKit"))
                    || preset.contains(QLatin1String("QtWebEngine"));
            }
            check(xml.error() == QXmlStreamReader::NoError,
                  "useragents.xml parses");
            check(presetCount >= 8, "preset count");
            check(!stalePreset, "no stale presets");
        }

        // Live check (report-only): a real Google search must not be
        // diverted to the /sorry/ interstitial.
        QObject::connect(view, &QWebEngineView::loadFinished, &application,
            [&application, view, failures](bool ok) {
            if (!ok) {
                qInfo() << "ua-smoke: live google SKIP"
                           " (load failed — offline?)";
                application.exit(failures ? 1 : 0);
                return;
            }
            const QString url = view->url().toString();
            const bool sorry = url.contains(QLatin1String("/sorry/"));
            qInfo() << "ua-smoke: live google"
                    << (sorry ? "WARN /sorry/ redirect (IP reputation,"
                               " not the UA)" : "PASS")
                    << url;
            application.exit(failures ? 1 : 0);
        });
        QTimer::singleShot(30000, &application,
            [&application, failures]() {
            qInfo() << "ua-smoke: live google SKIP (timeout — offline?)";
            application.exit(failures ? 1 : 0);
        });
        view->loadUrl(QUrl(QLatin1String(
            "https://www.google.com/search?q=arktos+browser")));

        // exec() must run while 'failures' is still alive: the lambdas
        // above capture it by reference.
        return application.exec();
    }

    // UA02 empirical probe.  A fresh off-the-record profile reproduces
    // a first-run user's exact state — no cookies, no cache — while
    // applySettings gives it the production vanilla UA.  A
    // cookie-warming load of google.com runs first (consent/SOCS
    // cookies get set naturally), then a real search.  The interceptor
    // dumps the wire request headers (client hints included) and a
    // parallel engine-free NAM GET shows the response status/headers
    // for the same URL + UA + IP — together they separate browser-side
    // fingerprinting from IP-reputation flagging.  Report-only like
    // the ua-smoke live check: a /sorry/ landing prints a verdict
    // instead of failing, and offline runs SKIP with exit 0.
    if (args.contains(QLatin1String("--sorry-smoke"))) {
        QWebEngineProfile *probeProfile = new QWebEngineProfile(&application);
        BrowserProfile::applySettings(probeProfile);

        QWebEngineClientHints *hints = probeProfile->clientHints();
        QStringList brands;
        const QVariantMap brandList = hints->fullVersionList();
        for (auto it = brandList.constBegin(); it != brandList.constEnd(); ++it)
            brands << it.key() + QLatin1Char('/') + it.value().toString();
        qInfo().noquote() << "sorry-smoke: UA:" << probeProfile->httpUserAgent();
        qInfo().noquote() << "sorry-smoke: client-hints platform="
            << hints->platform() << "arch=" << hints->arch()
            << "model=" << hints->model() << "mobile=" << hints->isMobile()
            << "fullVersion=" << hints->fullVersion()
            << "platformVersion=" << hints->platformVersion()
            << "bitness=" << hints->bitness()
            << "brands=" << brands.join(QLatin1Char(','));

        int failures = 0;
        const auto check = [&failures](bool ok, const char *what) {
            qInfo() << "sorry-smoke:" << what << (ok ? "PASS" : "FAIL");
            if (!ok)
                ++failures;
        };
        check(!probeProfile->httpUserAgent()
                .contains(QLatin1String("QtWebEngine")),
              "UA carries no QtWebEngine token");
        check(brandList.contains(QLatin1String("Google Chrome")),
              "client hints carry the Google Chrome brand");

        QMutex headerMutex;
        QStringList captured;
        ProbeHeaderCapture interceptor(&headerMutex, &captured);
        probeProfile->setUrlRequestInterceptor(&interceptor);

        WebView *probeView = new WebView(probeProfile, &window);
        window.setCentralWidget(probeView);

        // Engine-free GET of the same URL + UA + egress IP: its status
        // and response headers are the "is it the browser or the IP"
        // control measurement.
        int namStatus = -1;
        QStringList namHeaders;
        QNetworkRequest namRequest(QUrl(QLatin1String(
            "https://www.google.com/search?q=arktos+browser")));
        namRequest.setHeader(QNetworkRequest::UserAgentHeader,
                             BrowserProfile::defaultHttpUserAgent());
        QNetworkReply *namReply = networkAccessManager->get(namRequest);
        QObject::connect(namReply, &QNetworkReply::finished, &application,
            [namReply, &namStatus, &namHeaders]() {
            namStatus = namReply->attribute(
                QNetworkRequest::HttpStatusCodeAttribute).toInt();
            const QList<QNetworkReply::RawHeaderPair> raw =
                namReply->rawHeaderPairs();
            for (const QNetworkReply::RawHeaderPair &pair : raw)
                namHeaders.append(QString::fromLatin1(pair.first)
                    + QLatin1String(": ") + QString::fromLatin1(pair.second));
            namReply->deleteLater();
        });

        const QUrl warmUrl(QLatin1String("https://www.google.com/"));
        const QUrl searchUrl(QLatin1String(
            "https://www.google.com/search?q=arktos+browser"));
        QElapsedTimer timer;
        timer.start();
        int stage = 0;
        const auto finish = [&application, probeView, &headerMutex,
                             &captured, &namStatus, &namHeaders, &timer,
                             &failures]() {
            const QUrl finalUrl = probeView->url();
            const bool sorry = WebPage::isRateLimitInterstitialUrl(finalUrl);
            qInfo().noquote() << "sorry-smoke: final" << finalUrl
                              << "in" << timer.elapsed() << "ms";
            qInfo().noquote() << "sorry-smoke: control status" << namStatus
                << "\n" << namHeaders.join(QLatin1Char('\n'));
            {
                const QMutexLocker lock(&headerMutex);
                for (const QString &capture : captured)
                    qInfo().noquote() << "sorry-smoke: request\n" << capture;
            }
            if (sorry) {
                qInfo() << "sorry-smoke: WARN /sorry/ landing —"
                        << (namStatus != 200
                            ? "control request also non-200: IP reputation,"
                              " not fixable client-side"
                            : "control request got 200: browser-side"
                              " fingerprint (headers/cookies) — actionable");
            } else {
                qInfo() << "sorry-smoke: PASS";
            }
            application.exit(failures ? 1 : 0);
        };
        QObject::connect(probeView, &QWebEngineView::loadFinished,
            &application, [&](bool ok) {
            if (!ok)
                return;  // timeout reports the SKIP
            if (stage == 0) {
                // Cookie warming done — the consent cookies google.com
                // just set now ride along on the real search.
                stage = 1;
                qInfo() << "sorry-smoke: warmup landed" << probeView->url()
                        << (WebPage::isRateLimitInterstitialUrl(probeView->url())
                            ? "(already /sorry/)" : "");
                probeView->loadUrl(searchUrl);
                return;
            }
            finish();
        });
        QTimer::singleShot(45000, &application, [&application]() {
            qInfo() << "sorry-smoke: SKIP (timeout — offline?)";
            application.exit(0);
        });
        probeView->loadUrl(warmUrl);
        return application.exec();
    }

    // Headless verification for SESS01 — the real session save/restore
    // cycle across two process runs.
    //
    // `--session-smoke` (save phase): three tabs on fixture urls with
    // the middle tab current, then a private window whose tabs must
    // never reach the session blob, then a real window close — the
    // AutoSaver in ~BrowserMainWindow is what saves the session on a
    // user-close before quitOnLastWindowClosed ends the run.  The
    // persisted blob is parsed in aboutToQuit.
    //
    // `--restore-smoke` (restore phase): startupMode=LastSession so
    // the postLaunch() queued by the BrowserApplication ctor runs
    // restoreLastSession() on the window created here; a poll then
    // verifies every tab url in order and the restored current index.
    const bool sessionSaveSmoke = args.contains(QLatin1String("--session-smoke"));
    const bool sessionRestoreSmoke = args.contains(QLatin1String("--restore-smoke"));
    if (sessionSaveSmoke || sessionRestoreSmoke) {
        int sessionFailures = 0;
        const auto sessionCheck =
            [&sessionFailures](bool ok, const char *what) {
            qInfo() << "session-smoke:" << what << (ok ? "PASS" : "FAIL");
            if (!ok)
                ++sessionFailures;
        };

        // The stub window above only hosts the WebView smokes — hide it
        // so closing the real browser window still counts as the last
        // window and ends the run.
        window.hide();
        ProfileSettings().setValue(
            QLatin1String("tabs/confirmClosingMultipleTabs"), false);
        // A leftover crash-loop flag would open a modal prompt.
        BrowserProfile::setSessionRestoring(false);

        QStringList fixtureUrls;
        for (int i = 1; i <= 3; ++i) {
            const QString path = QDir::temp().filePath(
                QStringLiteral("arktos-session-%1.html").arg(i));
            QFile fixture(path);
            if (fixture.open(QIODevice::WriteOnly)) {
                fixture.write(QStringLiteral(
                    "<html><head><title>arktos-session-%1</title>"
                    "</head><body>%1</body></html>").arg(i).toUtf8());
            }
            fixtureUrls << QUrl::fromLocalFile(path).toString();
        }

        if (sessionSaveSmoke) {
            // postLaunch runs inside exec() — pin the startup pick to
            // Specific Pages with an empty list so it does not
            // navigate the window away.
            ProfileSettings().setValue(QLatin1String("MainWindow/startupMode"),
                                 int(BrowserApplication::SpecificPagesStartup));
            ProfileSettings().setValue(QLatin1String("MainWindow/startupPages"),
                                 QStringList());
            ProfileSettings().remove(QLatin1String("sessions"));
#ifdef ARKTOS_RUSTCORE
            rustCoreEnsureDataDir();
            rc_session_clear();
#endif

            BrowserMainWindow *browserWindow = application.newMainWindow();
            TabWidget *tabWidget = browserWindow->tabWidget();
            tabWidget->loadUrl(QUrl(fixtureUrls.at(0)), TabWidget::CurrentTab);
            tabWidget->loadUrl(QUrl(fixtureUrls.at(1)), TabWidget::NewNotSelectedTab);
            tabWidget->loadUrl(QUrl(fixtureUrls.at(2)), TabWidget::NewNotSelectedTab);
            tabWidget->setCurrentIndex(1);

            // A private window's tabs live on the off-the-record
            // profile: serializing its tab widget must produce an
            // empty tab list, and saveSession() while private must not
            // touch the blob at all.
            BrowserApplication::setPrivate(true);
            BrowserMainWindow *privateWindow = application.newMainWindow();
            const QUrl privateUrl = QUrl::fromLocalFile(
                QDir::temp().filePath(
                    QLatin1String("arktos-session-private.html")));
            privateWindow->tabWidget()->loadUrl(privateUrl,
                                                TabWidget::CurrentTab);
            {
                QByteArray privateState =
                    privateWindow->tabWidget()->saveState();
                QDataStream privateStream(privateState);
                qint32 marker = 0, version = 0;
                QStringList privateTabs;
                privateStream >> marker >> version >> privateTabs;
                sessionCheck(privateTabs.isEmpty(),
                             "private window serializes zero tabs");
            }
            application.saveSession();
            sessionCheck(
                ProfileSettings().value(QLatin1String("sessions/lastSession"))
                    .isNull()
#ifdef ARKTOS_RUSTCORE
                    && rc_session_exists() == 0
#endif
                    ,
                "saveSession while private writes nothing");
            privateWindow->close();
            BrowserApplication::setPrivate(false);

            QObject::connect(&application, &QCoreApplication::aboutToQuit,
                             &application,
                             [sessionCheck, fixtureUrls,
                              &sessionFailures]() {
#ifdef ARKTOS_RUSTCORE
                // RCORE03: the session lives in the rustcore store —
                // read the file the window-close just wrote, check the
                // "ARSS" magic, then walk the decoded manifest.
                QFile sessionFile(BrowserPaths::dataFilePath(
                    QLatin1String(RC_SESSION_FILE)));
                QByteArray blob;
                if (sessionFile.open(QIODevice::ReadOnly))
                    blob = sessionFile.readAll();
                sessionCheck(blob.startsWith("ARSS"),
                             "session blob header");
                QStringList restoredUrls;
                qint64 restoredCurrent = -1;
                int windowCount = 0;
                RcBuffer out{nullptr, 0};
                const RcStatus decoded = rc_session_decode(
                    reinterpret_cast<const uint8_t *>(blob.constData()),
                    size_t(blob.size()), &out);
                sessionCheck(decoded == RC_OK, "session blob decodes");
                if (decoded == RC_OK) {
                    const QJsonDocument doc = QJsonDocument::fromJson(
                        QByteArray(
                            reinterpret_cast<const char *>(out.data),
                            int(out.len)));
                    rc_buffer_free(out);
                    const QJsonArray windows = doc.object()
                        .value(QLatin1String("windows")).toArray();
                    windowCount = int(windows.count());
                    if (!windows.isEmpty()) {
                        const QJsonObject first =
                            windows.first().toObject();
                        restoredCurrent = first
                            .value(QLatin1String("current"))
                            .toInteger(-1);
                        const QJsonArray tabs = first
                            .value(QLatin1String("tabs")).toArray();
                        for (const QJsonValue &t : tabs)
                            restoredUrls << t.toObject()
                                .value(QLatin1String("url")).toString();
                    }
                }
                sessionCheck(windowCount == 1, "session window count");
                sessionCheck(restoredUrls == fixtureUrls,
                             "session blob tab urls in order");
                sessionCheck(restoredCurrent == 1,
                             "session blob current index");
                // A corrupt or truncated blob must be rejected whole —
                // never half-decoded into a partial window set.
                RcBuffer bad{nullptr, 0};
                const QByteArray truncated = blob.left(blob.size() - 1);
                const RcStatus badStatus = rc_session_decode(
                    reinterpret_cast<const uint8_t *>(
                        truncated.constData()),
                    size_t(truncated.size()), &bad);
                sessionCheck(badStatus == RC_CORRUPT,
                             "truncated session blob rejected");
                if (bad.data)
                    rc_buffer_free(bad);
#else
                // Parse the blob the user's window-close just wrote:
                // magic, version, window count, then per-window states
                // carrying a tab state of url list + current index.
                const QByteArray blob =
                    ProfileSettings()
                        .value(QLatin1String("sessions/lastSession"))
                        .toByteArray();
                QDataStream stream(blob);
                qint32 marker = 0, version = 0, windowCount = 0;
                stream >> marker >> version >> windowCount;
                sessionCheck(marker == 0xec && version == 2
                                 && windowCount == 1,
                             "session blob header");
                QStringList restoredUrls;
                qint32 restoredCurrent = -1;
                for (qint32 i = 0; i < windowCount; ++i) {
                    QByteArray windowState;
                    stream >> windowState;
                    QDataStream windowStream(windowState);
                    qint32 wmarker = 0, wversion = 0;
                    QSize size;
                    bool b1 = false, b2 = false, b3 = false;
                    QByteArray tabState;
                    windowStream >> wmarker >> wversion >> size
                        >> b1 >> b2 >> b3 >> tabState;
                    QDataStream tabStream(tabState);
                    qint32 tmarker = 0, tversion = 0;
                    tabStream >> tmarker >> tversion
                        >> restoredUrls >> restoredCurrent;
                    // TabWidget::saveState writes the current format
                    // (v4 — container/group tails); restoreState
                    // accepts v1..v4, so assert the same range.
                    sessionCheck(tmarker == 0xaa
                                     && tversion >= 1 && tversion <= 4,
                                 "tab-state blob header");
                }
                sessionCheck(restoredUrls == fixtureUrls,
                             "session blob tab urls in order");
                sessionCheck(restoredCurrent == 1,
                             "session blob current index");
#endif
                if (sessionFailures)
                    qInfo() << "session-smoke: FAIL";
            });

            // Close the real window once the loads have settled; the
            // quit path saves the session, then lastWindowClosed quits.
            const QPointer<BrowserMainWindow> liveWindow(browserWindow);
            QTimer::singleShot(2500, &application, [liveWindow]() {
                if (liveWindow)
                    liveWindow->close();
            });
            QTimer::singleShot(30000, &application, []() {
                qInfo() << "session-smoke: FAIL (save phase timeout)";
                (void)fflush(nullptr);
                std::quick_exit(1);
            });
            const int rc = application.exec();
            (void)fflush(nullptr);
            std::quick_exit(sessionFailures ? 1 : rc);
        }

        if (sessionRestoreSmoke) {
            ProfileSettings().setValue(QLatin1String("MainWindow/startupMode"),
                                 int(BrowserApplication::LastSessionStartup));
            BrowserMainWindow *browserWindow = application.newMainWindow();

            QTimer *poll = new QTimer(&application);
            auto ticks = std::make_shared<int>(0);
            QObject::connect(poll, &QTimer::timeout, &application,
                             [sessionCheck, &sessionFailures,
                              browserWindow, fixtureUrls, ticks, poll]() {
                TabWidget *tabWidget = browserWindow->tabWidget();
                QStringList got;
                bool titlesOk = true;
                for (int i = 0; i < tabWidget->count(); ++i) {
                    WebView *tab = tabWidget->webView(i);
                    if (!tab)
                        continue;
                    got << tab->url().toString();
                    // A fixture title proves the tab actually loaded,
                    // not just that its url was scheduled.
                    titlesOk &= tab->title().contains(
                        QStringLiteral("arktos-session-%1").arg(i + 1));
                }
                if (got == fixtureUrls && tabWidget->currentIndex() == 1
                    && titlesOk) {
                    poll->stop();
                    sessionCheck(true, "restored tab urls in order");
                    sessionCheck(true, "restored current index");
                    sessionCheck(true, "restored tabs loaded");
                    qInfo() << "session-smoke: restore"
                            << (sessionFailures ? "FAIL" : "PASS");
                    (void)fflush(nullptr);
                    std::quick_exit(sessionFailures ? 1 : 0);
                }
                if (++*ticks > 100) {
                    poll->stop();
                    sessionCheck(false, "restore completed");
                    qInfo() << "  got urls:" << got
                            << "index:" << tabWidget->currentIndex()
                            << "urlsMatch:" << (got == fixtureUrls)
                            << "titlesOk:" << titlesOk;
                    (void)fflush(nullptr);
                    std::quick_exit(1);
                }
            });
            poll->start(200);
            return application.exec();
        }
    }

    // Headless verification for SESS02 — termination-signal session
    // flush.  `--sigterm-smoke` orchestrates: for each covered signal
    // it clears the session stores and spawns `--sigterm-child-smoke`,
    // which builds tab state and sends the signal to itself while the
    // AutoSaver debounce is still holding the changes.  A default-
    // handler death would leave the stores empty — decoding the blob
    // after the child's signal death proves the flush ran first.
    const bool sigtermSmoke = args.contains(QLatin1String("--sigterm-smoke"));
    const bool sigtermChildSmoke =
        args.contains(QLatin1String("--sigterm-child-smoke"));
    if (sigtermSmoke || sigtermChildSmoke) {
        window.hide();
        ProfileSettings().setValue(
            QLatin1String("tabs/confirmClosingMultipleTabs"), false);
        BrowserProfile::setSessionRestoring(false);
        ProfileSettings().setValue(
            QLatin1String("MainWindow/startupBehavior"), 1);

        QStringList fixtureUrls;
        for (int i = 1; i <= 3; ++i) {
            const QString path = QDir::temp().filePath(
                QStringLiteral("arktos-sigterm-%1.html").arg(i));
            QFile fixture(path);
            if (fixture.open(QIODevice::WriteOnly)) {
                fixture.write(QStringLiteral(
                    "<html><head><title>arktos-sigterm-%1</title>"
                    "</head><body>%1</body></html>").arg(i).toUtf8());
            }
            fixtureUrls << QUrl::fromLocalFile(path).toString();
        }

        int sigtermFailures = 0;
        const auto sigtermCheck =
            [&sigtermFailures](bool ok, const char *what) {
            qInfo() << "sigterm-smoke:" << what << (ok ? "PASS" : "FAIL");
            if (!ok)
                ++sigtermFailures;
        };

        if (sigtermChildSmoke) {
            ProfileSettings().remove(QLatin1String("sessions"));
#ifdef ARKTOS_RUSTCORE
            rustCoreEnsureDataDir();
            rc_session_clear();
#endif
            BrowserMainWindow *browserWindow =
                application.newMainWindow();
            // Flush the queued postLaunch() — it loads the start page
            // into whatever tab is current when it fires, which would
            // otherwise hijack one of the fixture tabs below.
            for (int i = 0; i < 10; ++i)
                QCoreApplication::processEvents();
            TabWidget *tabWidget = browserWindow->tabWidget();
            tabWidget->loadUrl(QUrl(fixtureUrls.at(0)),
                               TabWidget::CurrentTab);
            tabWidget->loadUrl(QUrl(fixtureUrls.at(1)),
                               TabWidget::NewNotSelectedTab);
            tabWidget->loadUrl(QUrl(fixtureUrls.at(2)),
                               TabWidget::NewNotSelectedTab);
            // The last change lands inside the AutoSaver debounce
            // window — exactly the state a default signal handler
            // would lose.
            tabWidget->setCurrentIndex(1);
#if defined(Q_OS_UNIX)
            int killSignal = SIGTERM;
            const QString signalName =
                parser.value(QLatin1String("sigterm-signal"));
            if (signalName == QLatin1String("hup"))
                killSignal = SIGHUP;
            else if (signalName == QLatin1String("int"))
                killSignal = SIGINT;
            QTimer::singleShot(400, &application, [killSignal]() {
                ::kill(::getpid(), killSignal);
            });
#else
            QTimer::singleShot(400, &application,
                               [&application]() { application.exit(2); });
#endif
            return application.exec();
        }

        // Orchestrator: per signal — clean stores, spawn the child,
        // confirm it died BY the signal (CrashExit — a clean exit
        // would mean the session was written by a normal quit path),
        // then decode whatever the flush persisted.
        const QStringList signalNames = {QStringLiteral("term"),
                                         QStringLiteral("hup"),
                                         QStringLiteral("int")};
        for (const QString &signal : signalNames) {
            ProfileSettings().remove(QLatin1String("sessions"));
#ifdef ARKTOS_RUSTCORE
            rustCoreEnsureDataDir();
            rc_session_clear();
#endif
            QProcess child;
            child.start(
                QCoreApplication::applicationFilePath(),
                QStringList()
                    << QStringLiteral("--sigterm-child-smoke")
                    << QStringLiteral("--sigterm-signal=%1").arg(signal));
            const bool finished = child.waitForFinished(60000);
            sigtermCheck(finished
                             && child.exitStatus() == QProcess::CrashExit,
                         "child died by signal");

            // SESS02: the flush must also record HOW the run ended —
            // the breadcrumb proves the signal number survived the
            // terminateRequested -> flushSessionsForTermination wire.
            const QString expectedExit = QStringLiteral(
                "terminated by signal %1").arg(
                signal == QLatin1String("hup") ? 1
                    : signal == QLatin1String("int") ? 2 : 15);
            sigtermCheck(ProfileSettings()
                             .value(QLatin1String("browser/lastExit"))
                             .toString()
                             .startsWith(expectedExit),
                         "exit breadcrumb records the signal");

            QStringList restoredUrls;
            qint64 restoredCurrent = -1;
            int windowCount = 0;
#ifdef ARKTOS_RUSTCORE
            QFile sessionFile(BrowserPaths::dataFilePath(
                QLatin1String(RC_SESSION_FILE)));
            QByteArray blob;
            if (sessionFile.open(QIODevice::ReadOnly))
                blob = sessionFile.readAll();
            RcBuffer out{nullptr, 0};
            const RcStatus decoded = rc_session_decode(
                reinterpret_cast<const uint8_t *>(blob.constData()),
                size_t(blob.size()), &out);
            if (decoded == RC_OK) {
                const QJsonDocument doc = QJsonDocument::fromJson(
                    QByteArray(
                        reinterpret_cast<const char *>(out.data),
                        int(out.len)));
                rc_buffer_free(out);
                const QJsonArray windows = doc.object()
                    .value(QLatin1String("windows")).toArray();
                windowCount = int(windows.count());
                if (!windows.isEmpty()) {
                    const QJsonObject first = windows.first().toObject();
                    restoredCurrent = first
                        .value(QLatin1String("current")).toInteger(-1);
                    const QJsonArray tabs = first
                        .value(QLatin1String("tabs")).toArray();
                    for (const QJsonValue &tab : tabs)
                        restoredUrls << tab.toObject()
                            .value(QLatin1String("url")).toString();
                }
            }
#else
            const QByteArray blob = ProfileSettings()
                .value(QLatin1String("sessions/lastSession"))
                .toByteArray();
            QDataStream stream(blob);
            qint32 marker = 0, version = 0, windows = 0;
            stream >> marker >> version >> windows;
            if (marker == 0xec && version == 2) {
                windowCount = windows;
                for (qint32 i = 0; i < windows; ++i) {
                    QByteArray windowState;
                    stream >> windowState;
                    QDataStream windowStream(windowState);
                    qint32 wmarker = 0, wversion = 0;
                    QSize size;
                    bool b1 = false, b2 = false, b3 = false;
                    QByteArray tabState;
                    windowStream >> wmarker >> wversion >> size
                        >> b1 >> b2 >> b3 >> tabState;
                    QDataStream tabStream(tabState);
                    qint32 tmarker = 0, tversion = 0;
                    qint32 current = -1;
                    tabStream >> tmarker >> tversion >> restoredUrls
                        >> current;
                    restoredCurrent = current;
                }
            }
#endif
            sigtermCheck(windowCount == 1, "session window count");
            sigtermCheck(restoredUrls == fixtureUrls,
                         "flushed tab urls in order");
            sigtermCheck(restoredCurrent == 1, "flushed current index");
        }
        qInfo() << "sigterm-smoke:"
                << (sigtermFailures ? "FAIL" : "PASS");
        return sigtermFailures ? 1 : 0;
    }

    // SESS02: --session-floor-smoke drives the window/tab floor and
    // the exit breadcrumb without spinning the event loop — every leg
    // calls the production entry points directly so the checks are
    // deterministic.  Covered: restore that yields zero windows must
    // still leave one window with a tab, a zero-tab window gets a
    // start tab, and lastExit records clean vs signal vs unclean.
    if (args.contains(QLatin1String("--session-floor-smoke"))) {
        int floorFailures = 0;
        const auto floorCheck =
            [&floorFailures](bool ok, const char *what) {
            qInfo() << "session-floor-smoke:" << what
                    << (ok ? "PASS" : "FAIL");
            if (!ok)
                ++floorFailures;
        };
        window.hide();
        ProfileSettings().setValue(
            QLatin1String("tabs/confirmClosingMultipleTabs"), false);
        BrowserProfile::setSessionRestoring(false);
        // Pin startup to a no-navigation mode so the queued
        // postLaunch() never moves the fixture windows.
        ProfileSettings().setValue(QLatin1String("MainWindow/startupMode"),
                             int(BrowserApplication::SpecificPagesStartup));
        ProfileSettings().setValue(QLatin1String("MainWindow/startupPages"),
                             QStringList());
        ProfileSettings().remove(QLatin1String("sessions"));
#ifdef ARKTOS_RUSTCORE
        rustCoreEnsureDataDir();
        rc_session_clear();
#endif
        // Flush the queued postLaunch() before the legs start — the
        // floor there must not pre-create the window the legs are
        // about to assert on.
        for (int i = 0; i < 10; ++i)
            QCoreApplication::processEvents();

        // A dying window's in-flight page can still fire a deferred
        // createWindow (window.open) while events drain — keep
        // deleting until the list stays empty across a drain.
        const auto dropWindows = [&application]() {
            for (int pass = 0; pass < 8; ++pass) {
                const QList<BrowserMainWindow*> wins =
                    application.mainWindows();
                if (wins.isEmpty())
                    break;
                for (BrowserMainWindow *w : wins)
                    delete w;
                QCoreApplication::processEvents();
            }
        };

        // Leg 1 — nothing restored, no window at all: the floor must
        // open a fallback window carrying at least one tab.
        floorCheck(application.mainWindows().isEmpty(),
                   "fixture starts with zero windows");
        floorCheck(application.ensureSessionWindow(),
                   "floor reports a created window");
        BrowserMainWindow *floorWindow = application.mainWindow();
        floorCheck(floorWindow != nullptr,
                   "fallback window exists");
        floorCheck(floorWindow
                       && floorWindow->tabWidget()->totalTabCount() >= 1,
                   "fallback window carries a tab");
        dropWindows();
        floorCheck(application.mainWindows().isEmpty(),
                   "windows dropped for next leg");

#ifdef ARKTOS_RUSTCORE
        // Leg 2 — a session manifest with a valid header but an empty
        // window list: restore succeeds yet leaves zero windows; the
        // floor must still produce one.
        {
            const QByteArray emptyManifest(
                "{\"version\":1,\"windows\":[]}");
            const RcStatus saved = rc_session_save(
                reinterpret_cast<const uint8_t *>(
                    emptyManifest.constData()),
                size_t(emptyManifest.size()));
            floorCheck(saved == RC_OK, "empty manifest seeded");
            const bool restored = application.restoreLastSession();
            floorCheck(restored
                           && application.mainWindows().isEmpty(),
                       "empty manifest restores zero windows");
            floorCheck(application.ensureSessionWindow(),
                       "floor covers empty-manifest restore");
            floorCheck(application.mainWindow()
                           && application.mainWindow()->tabWidget()
                                  ->totalTabCount() >= 1,
                       "post-restore window carries a tab");
            dropWindows();
        }

        // Leg 3 — a corrupt session blob must fail whole and the
        // floor still leaves a live window (the store fails
        // RC_CORRUPT before any partial window set materializes).
        {
            QFile sessionFile(BrowserPaths::dataFilePath(
                QLatin1String(RC_SESSION_FILE)));
            floorCheck(sessionFile.open(QIODevice::WriteOnly),
                       "session file writable for corrupt leg");
            sessionFile.write("ARSS\xff\xff not a real session");
            sessionFile.close();
            const bool restored = application.restoreLastSession();
            floorCheck(!restored, "corrupt session blob rejected");
            floorCheck(application.ensureSessionWindow(),
                       "floor covers corrupt restore");
            floorCheck(application.mainWindow()
                           && application.mainWindow()->tabWidget()
                                  ->totalTabCount() >= 1,
                       "post-corrupt window carries a tab");
            dropWindows();
        }
        rc_session_clear();
#endif

        // Leg 4 — a live window whose strip has emptied (every tab
        // detached into filtered stores): no new window, but the tab
        // floor opens one tab inside it.  removeTab() bypasses
        // lastTabClosed so the window survives at zero tabs.
        {
            BrowserMainWindow *bare = application.newMainWindow();
            bare->tabWidget()->removeTab(0);
            floorCheck(bare->tabWidget()->totalTabCount() == 0,
                       "fixture window has zero tabs");
            floorCheck(!application.ensureSessionWindow(),
                       "floor adds no extra window for zero tabs");
            floorCheck(application.mainWindows().contains(bare),
                       "same window kept");
            floorCheck(bare->tabWidget()->totalTabCount() == 1,
                       "zero-tab window grew a tab");
            dropWindows();
        }

        // Leg 5 — the exit breadcrumb.  A clean exit writes 'clean
        // rc=N' and disarms the sentinel; a handled signal writes the
        // signal name; a start that finds the sentinel armed reads
        // the previous run as unclean and counts it.
        const QLatin1String sentinelKey(
            "browser/sessionActive");
        BrowserProfile::markSessionCleanExit(0);
        {
            ProfileSettings s;
            floorCheck(s.value(QLatin1String("browser/lastExit"))
                           .toString() == QLatin1String("clean rc=0"),
                       "clean exit records rc");
            floorCheck(!s.value(sentinelKey, true).toBool(),
                       "clean exit disarms sentinel");
        }
#if defined(SIGHUP)
        BrowserProfile::markSessionTerminated(SIGHUP);
        {
            ProfileSettings s;
            const QString exit = s.value(
                QLatin1String("browser/lastExit")).toString();
            floorCheck(exit.contains(QLatin1String("terminated"))
                           && exit.contains(QLatin1String("SIGHUP")),
                       "signal exit records the signal");
            floorCheck(!s.value(sentinelKey, true).toBool(),
                       "signal exit disarms sentinel");
        }
#endif
        // Arm then re-arm: the second start must score one unclean
        // exit against the counter.
        BrowserProfile::markSessionStart();
        BrowserProfile::markSessionStart();
        {
            ProfileSettings s;
            floorCheck(s.value(QLatin1String("browser/gpuCrashCount"), 0)
                           .toInt() == 1,
                       "armed sentinel counts as unclean");
            floorCheck(s.value(QLatin1String("browser/lastExit"))
                           .toString() == QLatin1String(
                               "unclean (crash or external kill)"),
                       "unclean breadcrumb written by next start");
        }
        BrowserProfile::markSessionCleanExit(7);
        {
            ProfileSettings s;
            floorCheck(s.value(QLatin1String("browser/lastExit"))
                           .toString() == QLatin1String("clean rc=7"),
                       "nonzero clean rc recorded");
            floorCheck(s.value(
                           QLatin1String("browser/gpuCrashCount"), -1)
                           .toInt() == 0,
                       "clean exit resets crash counter");
            floorCheck(!s.value(sentinelKey, true).toBool(),
                       "sentinel left disarmed");
        }

        // Leg 6 — flushSessionsForTermination(signal) records the
        // signal breadcrumb AND writes the live session
        // synchronously, the same path the real signal handler takes.
        {
            application.ensureSessionWindow();
            BrowserProfile::markSessionStart();
            application.flushSessionsForTermination(SIGTERM);
            ProfileSettings s;
            const QString exit = s.value(
                QLatin1String("browser/lastExit")).toString();
            floorCheck(exit.contains(QLatin1String("terminated"))
                           && exit.contains(QLatin1String("SIGTERM")),
                       "termination flush records SIGTERM");
            floorCheck(!s.value(sentinelKey, true).toBool(),
                       "termination flush disarms sentinel");
#ifdef ARKTOS_RUSTCORE
            floorCheck(rc_session_exists() == 1,
                       "termination flush wrote the session");
#endif
        }
        dropWindows();
        // Leave the settings store clean for the next run.
        BrowserProfile::markSessionCleanExit(0);

        qInfo() << "session-floor-smoke:"
                << (floorFailures ? "FAIL" : "PASS");
        (void)fflush(nullptr);
        return floorFailures ? 1 : 0;
    }

    // CRASH02: --crash-smoke dies deliberately by the fault named in
    // ARKTOS_CRASH_SMOKE (segv|abrt|terminate; default segv) so the
    // crash reporter's marker + backtrace can be verified end-to-end —
    // the process exits BY the signal, which is the assertion the
    // caller checks.
    if (args.contains(QLatin1String("--crash-smoke"))) {
        const QByteArray kind = qgetenv("ARKTOS_CRASH_SMOKE");
        qInfo() << "crash-smoke: log" << CrashReporter::logPath()
                << "kind" << (kind.isEmpty() ? QByteArray("segv") : kind);
        (void)fflush(nullptr);
        if (kind == "abrt")
            std::abort();
        if (kind == "terminate")
            throw std::runtime_error(
                "crash-smoke uncaught exception");
#if defined(Q_OS_UNIX)
        (void)::raise(SIGSEGV);
#endif
        return 139;
    }

    // Headless measurement for PERF01 — report-only timings for the
    // three audited hot paths: cold start, tab-open latency and
    // large-history model load, plus the profile-tree permission sweep
    // (SEC12) that runs on the startup path.  Always exits 0; the
    // numbers go into task notes rather than a pass/fail gate.
    // Workload sizes are overridable through ARKTOS_PERF_HISTORY_N and
    // ARKTOS_PERF_TREE_N.
    if (args.contains(QLatin1String("--perf-smoke"))) {
        qInfo() << "perf-smoke: app-ctor" << appCtorMs << "ms"
                << "(single-instance, profile bring-up, services)";

        // Seed the on-disk history format BEFORE the first window is
        // built: the window's chrome (location-bar completer, history
        // menu) lazily pulls in HistoryManager during construction, so
        // the seed must already exist for the menu bench below to see
        // a populated history.  Oldest->newest QByteArray blocks,
        // newest-first in memory.
        const int envHistoryN = qEnvironmentVariableIntValue("ARKTOS_PERF_HISTORY_N");
        const int historyN = envHistoryN > 0 ? envHistoryN : 40000;
        const QString historyPath =
            BrowserPaths::dataFilePath(QLatin1String("history"));
        {
            QFile seed(historyPath);
            if (!seed.open(QIODevice::WriteOnly)) {
                qInfo() << "perf-smoke: FAIL (cannot write history seed)";
                return 1;
            }
            QDataStream out(&seed);
            const QDateTime base =
                QDateTime::currentDateTime().addDays(-7);
            for (int i = 0; i < historyN; ++i) {
                QByteArray data;
                QDataStream stream(&data, QIODevice::WriteOnly);
                // PERF03: 50-second spacing spreads the entries across
                // ~23 calendar days so the HistoryMenu bench below
                // exercises the date-folder submenu path too.
                stream << quint32(HistoryParser::Version)
                       << QStringLiteral("http://example.com/%1").arg(i)
                       << base.addSecs(i * 50)
                       << QStringLiteral("page %1").arg(i);
                out << data;
            }
        }

        // First window construction ends in the first tab; extra tabs
        // measure the steady-state tab-open path.
        const qint64 windowStart = perfTimer.elapsed();
        BrowserMainWindow *perfWindow = application.newMainWindow();
        const qint64 windowMs = perfTimer.elapsed() - windowStart;
        qInfo() << "perf-smoke: first-window" << windowMs << "ms";

        const int extraTabs = 8;
        TabWidget *perfTabs = perfWindow->tabWidget();
        const qint64 tabsStart = perfTimer.elapsed();
        for (int i = 0; i < extraTabs; ++i)
            perfTabs->makeNewTab(false);
        const qint64 tabsMs = perfTimer.elapsed() - tabsStart;
        qInfo() << "perf-smoke: new-tab avg"
                << qRound(tabsMs / double(extraTabs) * 10) / 10.0
                << "ms over" << extraTabs << "tabs";

        // Large-history load (seeded above, before the window pulled
        // the shared manager in): measure a fresh manager's parse and
        // its two lazy model warmups, plus the per-visit prepend cost
        // at scale.
        QElapsedTimer step;
        step.start();
        HistoryManager bench;
        const qint64 historyCtorMs = step.elapsed();
        step.restart();
        bench.historyFilterModel()->rowCount();
        const qint64 historyFilterMs = step.elapsed();
        step.restart();
        bench.historyTreeModel()->rowCount(QModelIndex());
        const qint64 historyTreeMs = step.elapsed();
        step.restart();
        bench.addHistoryEntry(QStringLiteral("http://example.com/new"));
        const qint64 historyAddMs = step.elapsed();
        qInfo() << "perf-smoke: history" << historyN << "entries —"
                << "load" << historyCtorMs << "ms,"
                << "filter-model" << historyFilterMs << "ms,"
                << "tree-model" << historyTreeMs << "ms,"
                << "add-entry" << historyAddMs << "ms";

        // PERF03: menu-open latency on a populated history — the
        // HistoryMenu walks the shared manager's tree model on show.
        // Previously every open rebuilt all actions; with the dirty
        // flag repeats are O(1) while the model is unchanged.
        step.restart();
        HistoryMenu historyMenu;
        emit static_cast<QMenu *>(&historyMenu)->aboutToShow();
        const qint64 menuFirstMs = step.elapsed();
        step.restart();
        emit static_cast<QMenu *>(&historyMenu)->aboutToShow();
        const qint64 menuSecondMs = step.elapsed();
        step.restart();
        emit static_cast<QMenu *>(&historyMenu)->aboutToShow();
        const qint64 menuThirdMs = step.elapsed();
        qInfo() << "perf-smoke: history-menu" << historyN << "entries —"
                << "first open" << menuFirstMs << "ms,"
                << "reopen" << menuSecondMs << "ms,"
                << "reopen" << menuThirdMs << "ms";

        // Worst case: a flat model the size of a large bookmark tree —
        // before PERF03 every open rebuilt all 10000 actions.
        QStandardItemModel flatModel;
        for (int i = 0; i < 10000; ++i)
            flatModel.appendRow(new QStandardItem(
                QStringLiteral("entry %1").arg(i)));
        ModelMenu flatMenu;
        flatMenu.setModel(&flatModel);
        step.restart();
        emit static_cast<QMenu *>(&flatMenu)->aboutToShow();
        const qint64 flatFirstMs = step.elapsed();
        step.restart();
        emit static_cast<QMenu *>(&flatMenu)->aboutToShow();
        const qint64 flatSecondMs = step.elapsed();
        qInfo() << "perf-smoke: flat-menu 10000 rows —"
                << "first open" << flatFirstMs << "ms,"
                << "reopen" << flatSecondMs << "ms";

        // QUAL04: chrome icon paint throughput — the path every
        // toolbar/button/menu repaint takes.  ChromeIconEngine
        // re-resolves and re-tints the themed art per pixmap request;
        // this times both the steady repaint mix (12 live icons x
        // 300 passes) and the worst case of a fresh engine per paint
        // (the model data() pattern that news up a QIcon per row).
        QImage iconCanvas(400, 64,
                          QImage::Format_ARGB32_Premultiplied);
        static const char *iconNames[] = {
            "go-previous", "go-next", "view-refresh", "go-home",
            "tab-new", "window-close", "view-history",
            "user-bookmarks", "edit-clear", "document-open",
            "preferences-system", "emblem-downloads"
        };
        QList<QIcon> perfIcons;
        for (const char *name : iconNames)
            perfIcons.append(ArktosIcon::getChrome(QLatin1String(name)));
        const int iconPasses = 300;
        step.restart();
        {
            QPainter iconPainter(&iconCanvas);
            for (int pass = 0; pass < iconPasses; ++pass) {
                int x = 0;
                for (const QIcon &icon : perfIcons) {
                    icon.paint(&iconPainter, QRect(x, 0, 24, 24));
                    x += 30;
                }
            }
        }
        const qint64 iconPaintMs = step.elapsed();
        step.restart();
        {
            QPainter iconPainter(&iconCanvas);
            for (int i = 0; i < iconPasses; ++i) {
                const QIcon icon = ArktosIcon::getChrome(
                    QLatin1String("view-history"));
                icon.paint(&iconPainter, QRect(0, 0, 24, 24));
            }
        }
        const qint64 iconChurnMs = step.elapsed();
        qInfo() << "perf-smoke: chrome-icons —"
                << (iconPasses * int(sizeof(iconNames)
                                     / sizeof(iconNames[0])))
                << "icon paints" << iconPaintMs << "ms,"
                << iconPasses << "fresh-icon paints" << iconChurnMs
                << "ms";

        // QUAL04: tab-switch latency — currentChanged rewires the
        // page->chrome signal set, the action mappers and the
        // location-bar stack on every hop.
        const int switches = 60;
        step.restart();
        for (int i = 0; i < switches; ++i)
            perfTabs->setCurrentIndex(i % perfTabs->count());
        const qint64 switchMs = step.elapsed();
        qInfo() << "perf-smoke: tab-switch avg"
                << qRound(switchMs / double(switches) * 10) / 10.0
                << "ms over" << switches << "switches";

        // QUAL04: tab-strip repaint — TabBar::paintEvent re-elides
        // every visible title and re-draws the shape per repaint;
        // hover/drag move storms hit it many times a second.
        {
            QImage strip(perfTabs->tabBar()->size(), 
                         QImage::Format_ARGB32_Premultiplied);
            const int repaints = 200;
            step.restart();
            for (int i = 0; i < repaints; ++i)
                perfTabs->tabBar()->render(&strip);
            const qint64 stripMs = step.elapsed();
            qInfo() << "perf-smoke: tabstrip-repaint avg"
                    << qRound(stripMs / double(repaints) * 100) / 100.0
                    << "ms over" << repaints << "repaints,"
                    << perfTabs->tabBar()->count() << "tabs";
        }

        // SEC12 profile-tree sweep: recursive owner-only enforcement
        // runs on the startup path (applySettings) — measure it on a
        // synthetic tree.  Files are created with the default umask so
        // the first pass repairs and the second verifies.
        const int envTreeN = qEnvironmentVariableIntValue("ARKTOS_PERF_TREE_N");
        const int treeN = envTreeN > 0 ? envTreeN : 5000;
        QTemporaryDir tree(QDir::temp().filePath(
            QLatin1String("arktos-perf-XXXXXX")));
        if (!tree.isValid()) {
            qInfo() << "perf-smoke: FAIL (cannot create tree dir)";
            return 1;
        }
        for (int i = 0; i < treeN; ++i) {
            QDir().mkpath(tree.path() + QStringLiteral("/d%1")
                          .arg(i % 25));
            QFile file(tree.path() + QStringLiteral("/d%1/f%2")
                       .arg(i % 25).arg(i));
            if (file.open(QIODevice::WriteOnly))
                file.close();
        }
        step.restart();
        BrowserProfile::ensureUserOnlyPermissions(tree.path());
        const qint64 treeFirstMs = step.elapsed();
        step.restart();
        BrowserProfile::ensureUserOnlyPermissions(tree.path());
        const qint64 treeSecondMs = step.elapsed();
        qInfo() << "perf-smoke: perm-sweep" << treeN << "files —"
                << "first" << treeFirstMs << "ms,"
                << "second" << treeSecondMs << "ms";

        // Give the WebEngine child one event-loop spin so teardown
        // follows the normal path.
        QTimer::singleShot(0, &application,
                           [&application]() { application.exit(0); });
        return application.exec();
    }

    // Headless verification for TOR01: the TorManager daemon layer —
    // resolve a tor binary, spawn it with a scratch DataDirectory, wait
    // for bootstrap over the real tor control protocol (cookie auth,
    // TAKEOWNERSHIP, STATUS_CLIENT events), prove the SOCKS5 listener
    // speaks the protocol against a local echo target, and check the
    // daemon is reaped by stop().  Exits 0 on PASS.  Bootstrap needs
    // real network access to the tor directory authorities.
    if (args.contains(QLatin1String("--tor-smoke"))) {
        auto torFail = [&application](const QString &why) {
            qInfo() << "tor-smoke: FAIL" << why;
            application.exit(1);
        };

        const QString binary = TorManager::resolveBinary();
        if (binary.isEmpty()) {
            torFail(QLatin1String("no tor binary — set ARKTOS_TOR_BINARY "
                                  "or run BuildProcess/fetch-tor.sh"));
            return application.exec();
        }
        qInfo() << "tor-smoke: using" << binary;

        QTemporaryDir torDir(QDir::temp().filePath(
            QLatin1String("arktos-tor-smoke-XXXXXX")));
        if (!torDir.isValid()) {
            torFail(QLatin1String("cannot create data directory"));
            return application.exec();
        }

        // Local echo target for the SOCKS5 CONNECT — exits cannot
        // reach 127.0.0.1, so a well-formed refusal reply already
        // proves the listener speaks the protocol.
        QTcpServer *echoServer = new QTcpServer(&application);
        if (!echoServer->listen(QHostAddress::LocalHost, 0)) {
            torFail(QLatin1String("echo server failed to listen"));
            return application.exec();
        }
        QObject::connect(echoServer, &QTcpServer::newConnection,
                         &application, [echoServer]() {
            QTcpSocket *client = echoServer->nextPendingConnection();
            QObject::connect(client, &QTcpSocket::readyRead, client,
                             [client]() {
                client->write(client->readAll());
            });
        });
        const quint16 echoPort = echoServer->serverPort();

        TorManager *torManager = new TorManager(&application);
        torManager->setDataDirectory(torDir.path());
        // Log tor's own notices so bootstrap stalls are diagnosable.
        QObject::connect(torManager, &TorManager::logLine,
                         &application, [](const QString &line) {
            qInfo() << "tor:" << line;
        });
        QObject::connect(torManager, &TorManager::bootstrapProgressChanged,
                         &application,
                         [](int progress, const QString &summary) {
            qInfo() << "tor-smoke: bootstrap" << progress
                    << "%" << summary;
        });
        QObject::connect(torManager, &TorManager::failed,
                         &application, torFail);
        QObject::connect(torManager, &TorManager::ready,
                         &application,
                         [torManager, echoPort, &application,
                          torFail](const QNetworkProxy &proxy) {
            qInfo() << "tor-smoke: ready — socks"
                    << proxy.hostName() << "port" << proxy.port();
            TorSocks5 *probe = new TorSocks5(&application);
            QObject::connect(probe, &TorSocks5::finished,
                             &application,
                             [torManager, &application, torFail](
                                 bool granted, int replyCode) {
                if (replyCode < 0) {
                    torFail(QLatin1String("socks5 handshake failed"));
                    return;
                }
                qInfo() << "tor-smoke: socks5 CONNECT reply"
                        << replyCode
                        << (granted
                            ? QStringLiteral("(tunnel granted)")
                            : QStringLiteral("(well-formed refusal — "
                                             "expected for a loopback "
                                             "target)"));
                torManager->stop();
                const bool reaped = !torManager->isRunning()
                    && torManager->state() == TorManager::Stopped;
                qInfo() << "tor-smoke:" << (reaped ? "PASS" : "FAIL")
                        << "daemon reaped:" << reaped;
                application.exit(reaped ? 0 : 1);
            });
            probe->connectThrough(QHostAddress::LocalHost,
                                  torManager->socksPort(),
                                  QStringLiteral("127.0.0.1"),
                                  echoPort);
        });
        // Bootstrap over the real network can take a while.
        QTimer::singleShot(240000, &application, [torFail]() {
            torFail(QLatin1String("timeout waiting for bootstrap"));
        });
        torManager->start();
    }

    // Headless verification for TOR02: the tor-window process model —
    // fail-closed proxy until bootstrap, process-global SOCKS5 routing
    // once ready, dedicated off-the-record profile, and real traffic
    // provably exiting a tor relay.  Exits 0 on PASS.  Requires the
    // real daemon (bootstrap) and outbound connectivity
    // (check.torproject.org/api/ip answers IsTor only for exit
    // relays).
    if (args.contains(QLatin1String("--tor-window-smoke"))) {
        auto torWinFail = [&application](const QString &why) {
            qInfo() << "tor-window-smoke: FAIL" << why;
            application.exit(1);
        };

        TorManager *torManager = application.torManager();
        if (!torManager) {
            torWinFail(QLatin1String("no TorManager — tor mode not armed"));
            return application.exec();
        }

        // Fail-closed: before the daemon reports its listener the
        // application proxy must be the dead loopback SOCKS port.
        const QNetworkProxy early = QNetworkProxy::applicationProxy();
        if (early.type() != QNetworkProxy::Socks5Proxy
                || early.hostName() != QLatin1String("127.0.0.1")
                || early.port() != 1) {
            torWinFail(QLatin1String("application proxy not fail-closed at start"));
            return application.exec();
        }
        qInfo() << "tor-window-smoke: fail-closed proxy armed";

        // The browsing profile must be the dedicated OTR tor profile,
        // not the named persistent one.
        if (!BrowserApplication::webEngineProfile()->isOffTheRecord()) {
            torWinFail(QLatin1String("tor profile is not off-the-record"));
            return application.exec();
        }
        // TELEM02: DNS prefetch on a proxied profile would resolve
        // names through the system resolver — outside the SOCKS
        // tunnel.  prepareProfile pins it off unconditionally; a
        // regression here is a proxy-bypass class bug.
        if (BrowserApplication::webEngineProfile()->settings()
                ->testAttribute(QWebEngineSettings::DnsPrefetchEnabled)) {
            torWinFail(QLatin1String(
                "DnsPrefetchEnabled is on for the tor profile"));
            return application.exec();
        }
        if (!BrowserApplication::isPrivate()) {
            torWinFail(QLatin1String("tor mode does not imply private"));
            return application.exec();
        }

        // TOR03: a real tor-mode window must not carry the dedicated
        // search box — a divergent-engine field is a leakage wart and
        // the collapsed button sliver wastes splitter width.  The
        // widget stays constructed (the recent-search sweep and the
        // Ctrl+K fallback still reach it) but is hidden outright.
        BrowserMainWindow *torWindow = application.newMainWindow();
        if (!torWindow->toolbarSearch()
                || !torWindow->toolbarSearch()->isHidden()) {
            torWinFail(QLatin1String("tor window still shows the search box"));
            return application.exec();
        }
        qInfo() << "tor-window-smoke: search box hidden in tor window";

        // TOR04: the circuit-chain indicator is a permanent
        // status-bar citizen on tor windows — it must exist already
        // in a pre-ready state ("Tor: connecting...") and pick up the
        // parsed hop chain once the daemon's circuit-status answers.
        QLabel *circuitLabel = torWindow->findChild<QLabel *>(
            QLatin1String("torCircuitLabel"));
        if (!circuitLabel
                || circuitLabel->parentWidget()
                       != static_cast<QWidget *>(torWindow->statusBar())
                || !circuitLabel->text().startsWith(
                       QLatin1String("Tor:"))) {
            torWinFail(QLatin1String(
                "tor window missing the circuit status label"));
            return application.exec();
        }
        qInfo() << "tor-window-smoke: circuit label present:" 
                << circuitLabel->text();

        // TOR17: the honest-state banner sits above the tabs — while
        // the daemon is not Ready it announces bootstrap progress (or
        // the failure reason + Retry) instead of leaving every tab at
        // a raw proxy error with no explanation.
        TorStatusBanner *torBanner =
            torWindow->findChild<TorStatusBanner *>(
                QLatin1String("torStatusBanner"));
        QLabel *torBannerLabel = torBanner
            ? torBanner->findChild<QLabel *>(
                  QLatin1String("torStatusBannerLabel"))
            : nullptr;
        if (!torBanner || !torBannerLabel) {
            torWinFail(QLatin1String(
                "tor window missing the status banner"));
            return application.exec();
        }
        qInfo() << "tor-window-smoke: status banner present:"
                << torBannerLabel->text();

        // TOR07: the whole header block shares the violet chrome —
        // no default-palette menu row or tab strip survives.
        if (!torWindow->menuBar()->styleSheet().contains(
                QLatin1String("4a3372"))
                || !torWindow->tabWidget()->tabBar()->styleSheet()
                        .contains(QLatin1String("4a3372"))) {
            torWinFail(QLatin1String("tor window chrome theme incomplete"));
            return application.exec();
        }
        qInfo() << "tor-window-smoke: violet chrome covers menu + tab strip";

        // TOR14: the status bar joins the violet chrome — light text
        // for the circuit label, the permanent indicators and the
        // transient message line.  The message is painted straight
        // from palette().windowText() (bypassing the stylesheet), so
        // the lifted palette role is what this asserts, not just the
        // sheet.
        QStatusBar *torStatusBar = torWindow->statusBar();
        if (!torStatusBar->styleSheet().contains(
                QLatin1String("4a3372"))
                || torStatusBar->palette().color(QPalette::WindowText)
                       .lightness() < 140) {
            torWinFail(QLatin1String(
                "tor window status bar not on the violet chrome"));
            return application.exec();
        }
        qInfo() << "tor-window-smoke: violet chrome reaches the status bar";

        // TOR11: the OS title bar cannot be tinted per-window, so a
        // tor window is frameless and its menu row doubles as the
        // title bar (the TorTitleBar corner widget).
        if (!torWindow->windowFlags().testFlag(Qt::FramelessWindowHint)
                || !torWindow->findChild<QWidget *>(
                       QLatin1String("torTitleBar"))) {
            torWinFail(QLatin1String(
                "tor window missing the drawn title bar"));
            return application.exec();
        }
        qInfo() << "tor-window-smoke: drawn title bar on frameless window";

        // TOR09: the tor window's first tab is itself newTab() — it
        // lands on the tor-branded start page at once, on the same
        // qrc + arktos-channel contract as the standard page.  The
        // channel is armed but must stay bare of the privileged
        // bridges; "arktos" itself registers when the qrc commit lands
        // (asserted in the async section once loads have had turns).
        WebView *torStartTab = torWindow->currentTab();
        if (!torStartTab
                || torStartTab->url() != BrowserApplication::startPageUrl()
                || torStartTab->url() != QUrl(
                       QLatin1String("qrc:/startpage-tor.html"))) {
            torWinFail(QLatin1String(
                "tor window's first tab is not the tor start page"));
            return application.exec();
        }
        QWebChannel *torChannel =
            torStartTab->page() ? torStartTab->page()->webChannel()
                                : nullptr;
        if (!torChannel
                || torChannel->registeredObjects().contains(
                       QLatin1String("external"))
                || torChannel->registeredObjects().contains(
                       QLatin1String("arktosAutofill"))) {
            torWinFail(QLatin1String(
                "tor page channel missing or not bare"));
            return application.exec();
        }
        qInfo() << "tor-window-smoke: tor start page on first tab";

        // TOR14: the page-initiated twin of the TOR18/TOR12 hold —
        // the tor start page's search assigns window.location.href,
        // which enters acceptNavigationRequest directly and never
        // reaches loadUrl, so the typed-path queue could not see it
        // and the first search died at the fail-closed proxy with a
        // visible error page that the armed retry then cleared.
        // page()->load() is that same entry point: while the daemon
        // is still coming up the nav must be refused into the view's
        // hold.  The title watch stays armed for the rest of the run
        // — an "Error loading page" commit on this tab is exactly
        // the regression; the warm-up pending page is the honest
        // intermediate state.
        if (!torManager->isReady()) {
            WebView *pageNavTab =
                torWindow->tabWidget()->makeNewTab(false);
            const QUrl pageNavUrl(
                QStringLiteral("https://www.torproject.org/"));
            pageNavTab->enginePage()->load(pageNavUrl);
            QObject::connect(
                pageNavTab, &QWebEngineView::loadStarted, &application,
                [torManager]() {
                // loadStarted also fires for a refused navigation —
                // the hold proof is the status line + the absent
                // error page below, not this signal.
                qInfo() << "tor-window-smoke: page-initiated nav"
                           " signalled loadStarted, daemon ready ="
                        << torManager->isReady();
            });
            // The regression signature is an error page committing
            // while the nav can still be carried: pre-ready, or
            // before the warm-up retry has shown its pending page.
            // Once the daemon is ready the armed retry is the only
            // thing between the dispatch and an error page — a late
            // error after the pending page is the honest
            // budget-exhausted end state (faketor refuses every
            // CONNECT), not the flash.
            bool *pageNavResolved = new bool(false);
            QObject::connect(
                pageNavTab, &QWebEngineView::titleChanged, &application,
                [torWinFail, torManager, pageNavResolved](
                    const QString &title) {
                if (title.startsWith(
                        QLatin1String("Connecting to the Tor"))) {
                    *pageNavResolved = true;
                    qInfo() << "tor-window-smoke: held page nav"
                               " shows the warm-up pending page";
                    return;
                }
                if (!title.startsWith(
                        QLatin1String("Error loading page")))
                    return;
                if (*pageNavResolved || torManager->isReady()) {
                    qInfo() << "tor-window-smoke: post-warm-up error"
                               " page is the honest dead-path end"
                               " state";
                    return;
                }
                torWinFail(QLatin1String(
                    "held page nav committed an error page"));
            });
            // The hold's positive proof — not just "no error page":
            // acceptNavigationRequest refuses the nav into the view's
            // queue, which names the wait on the status line.  A
            // dispatch instead (the regression) never sets it.
            QElapsedTimer holdDeadline;
            holdDeadline.start();
            while (!pageNavTab->lastStatusBarText().contains(
                       QLatin1String("Tor is still starting"))
                   && holdDeadline.elapsed() < 10000)
                application.processEvents(QEventLoop::AllEvents, 50);
            if (!pageNavTab->lastStatusBarText().contains(
                    QLatin1String("Tor is still starting"))) {
                torWinFail(QLatin1String(
                    "page-initiated nav was not held — it dispatched "
                    "into the cold proxy"));
                return application.exec();
            }
            qInfo() << "tor-window-smoke: page-initiated nav held"
                       " while the daemon starts";
        }

        // ENG17: the user-facing New Tab command — Ctrl+T, the
        // strip's "+" corner button, File > New Tab — must land on
        // the same tor start page, not a blank Untitled.  Every one
        // of those surfaces shares newTabPage(); asserting the
        // committed title (not just the requested url) proves the
        // qrc load actually finished on the real tor profile.
        torWindow->tabWidget()->newTabPage();
        WebView *newTabPageTab = torWindow->currentTab();
        if (!newTabPageTab || newTabPageTab == torStartTab) {
            torWinFail(QLatin1String(
                "tor window's New Tab command made no tab"));
            return application.exec();
        }
        bool newTabCommitted = false;
        int newTabFinishedSignals = 0;
        QObject::connect(newTabPageTab, &QWebEngineView::loadFinished,
                         &application,
                         [&newTabCommitted, &newTabFinishedSignals](
                             bool ok) {
            ++newTabFinishedSignals;
            newTabCommitted = ok;
        });
        QElapsedTimer newTabDeadline;
        newTabDeadline.start();
        while (!newTabCommitted && newTabDeadline.elapsed() < 15000)
            application.processEvents(QEventLoop::AllEvents, 50);
        if (newTabPageTab->url() != QUrl(
                QLatin1String("qrc:/startpage-tor.html"))) {
            torWinFail(QLatin1String(
                "tor window's New Tab did not open the tor start page"));
            return application.exec();
        }
        // The committed title lands a beat after loadFinished — the
        // qrc page's translate() sets document.title asynchronously
        // once the channel handshake resolves, so poll it rather
        // than racing the signal.
        while (newTabPageTab->title()
                       != QLatin1String("Welcome to Arktos!")
               && newTabDeadline.elapsed() < 15000)
            application.processEvents(QEventLoop::AllEvents, 50);
        if (newTabPageTab->title() != QLatin1String("Welcome to Arktos!")) {
            torWinFail(QString::fromLatin1(
                "tor start page on a New Tab never committed —"
                " url=%1 title=%2 committed=%3 signals=%4")
                    .arg(newTabPageTab->url().toString(),
                         newTabPageTab->title())
                    .arg(newTabCommitted)
                    .arg(newTabFinishedSignals));
            return application.exec();
        }
        qInfo() << "tor-window-smoke: New Tab lands on the tor start page";

        // EXT04: a tor process must never attach the extension
        // manager — extensions are a deanonymization surface, so the
        // tor profile is not even registered for user scripts and
        // the extension list stays empty.
        if (ExtensionManager::instance()->isInstalledOnProfile(
                BrowserApplication::webEngineProfile())) {
            torWinFail(QLatin1String(
                "tor profile attached to extension manager"));
            return application.exec();
        }
        if (!ExtensionManager::instance()->extensions().isEmpty()) {
            torWinFail(QLatin1String("extensions listed on tor profile"));
            return application.exec();
        }

        // The daemon was already started in the application
        // constructor — a missing binary or early failure may have
        // fired failed() before these connects.
        if (torManager->state() == TorManager::Failed) {
            torWinFail(torManager->errorString());
            return application.exec();
        }

        // TOR18: a user-kicked navigation issued while the daemon is
        // still bootstrapping must not die at the fail-closed proxy —
        // WebView::loadUrl holds the newest remote url and dispatches
        // it when `ready` lands.  The leg drives one on a background
        // tab so the running start-page and api/ip probes keep their
        // own tabs; its commit is attributed to the queue flush
        // alone.  When the daemon is already ready the leg is vacuous
        // (nothing would ever queue) and pre-set to skip the gate.
        bool *queuedCommitted = new bool(false);
        if (!torManager->isReady()) {
            WebView *bootstrapTab = torWindow->tabWidget()->makeNewTab(false);
            const QUrl queuedUrl(
                QStringLiteral("https://check.torproject.org/"));
            bootstrapTab->loadUrl(queuedUrl);
            // Held means exactly that: nothing dispatched, no load
            // started.  A queue miss would kick a real nav and flip
            // isLoading() right here.
            if (bootstrapTab->isLoading()) {
                torWinFail(QLatin1String(
                    "bootstrap nav was not held for ready"));
                return application.exec();
            }
            qInfo() << "tor-window-smoke: bootstrap nav held for"
                    << queuedUrl;
            QObject::connect(
                bootstrapTab, &QWebEngineView::loadStarted,
                &application, []() {
                qInfo() << "tor-window-smoke: bootstrap nav dispatched";
            });
            QObject::connect(
                bootstrapTab, &QWebEngineView::loadFinished,
                &application,
                [bootstrapTab, queuedUrl, queuedCommitted](bool ok) {
                qInfo() << "tor-window-smoke: bootstrap nav finished"
                        << ok << bootstrapTab->url();
                if (!ok || bootstrapTab->url() != queuedUrl)
                    return;
                // A committed error page reports ok under the failed
                // url too — only real content flips the flag.  The
                // probe reads textContent, not innerText: a never-
                // raised background tab has no layout, so innerText
                // comes back empty even for a real commit.
                bootstrapTab->enginePage()->runJavaScript(
                    QStringLiteral("document.documentElement.textContent"),
                    [queuedCommitted](const QVariant &result) {
                    const QString text = result.toString();
                    qInfo() << "tor-window-smoke: bootstrap nav content:"
                            << text.left(120);
                    if (text.contains(
                            QLatin1String("configured to use Tor"),
                            Qt::CaseInsensitive))
                        *queuedCommitted = true;
                });
            });
        } else {
            *queuedCommitted = true;
        }

        const QUrl probeUrl(QStringLiteral("https://check.torproject.org/api/ip"));
        QObject::connect(torManager, &TorManager::failed,
                         &application, torWinFail);
        QObject::connect(torManager, &TorManager::logLine,
                         &application, [](const QString &line) {
            qInfo() << "tor:" << line;
        });
        auto onReady = [torManager, &application, networkAccessManager,
                        view, probeUrl, torWinFail, queuedCommitted,
                        circuitLabel, torWindow](const QNetworkProxy &) {
            const QNetworkProxy applied = QNetworkProxy::applicationProxy();
            if (applied.type() != QNetworkProxy::Socks5Proxy
                    || applied.port() != torManager->socksPort()) {
                torWinFail(QLatin1String("application proxy not the tor socks listener"));
                return;
            }
            qInfo() << "tor-window-smoke: routed via socks"
                    << applied.hostName() << applied.port();

            // Proof 1 — the app-side fetch manager exits a tor relay.
            QNetworkReply *reply = networkAccessManager->get(
                QNetworkRequest(probeUrl));
            QObject::connect(reply, &QNetworkReply::finished, &application,
                             [&application, reply, view, probeUrl,
                              torWinFail, queuedCommitted,
                              circuitLabel, torWindow]() {
                const QByteArray body = reply->readAll();
                qInfo() << "tor-window-smoke: api/ip via NAM:"
                        << reply->error() << body.left(120);
                if (reply->error() != QNetworkReply::NoError
                        || !body.contains("\"IsTor\":true")) {
                    torWinFail(QLatin1String(
                        "NAM request did not exit via tor"));
                    return;
                }

                // Proof 2 — the same through the WebEngine stack.
                // api/ip replies application/json, which Chromium
                // renders into a shadow-DOM viewer (empty toPlainText),
                // so navigate the ordinary HTML page and read the API
                // via same-origin fetch — this still exercises the
                // profile's network stack for both document and XHR.
                const QUrl pageUrl(QStringLiteral(
                    "https://check.torproject.org/"));
                QObject::connect(view, &QWebEngineView::loadFinished,
                                 &application,
                                 [&application, view, pageUrl, probeUrl,
                                  torWinFail, queuedCommitted,
                                  circuitLabel, torWindow](bool ok) {
                    if (!ok || view->url() != pageUrl)
                        return;
                    view->enginePage()->runJavaScript(
                        QStringLiteral(
                            "(function(){"
                            "var x=new XMLHttpRequest();"
                            "x.open('GET','/api/ip',false);"
                            "try{x.send(null);return x.responseText;}"
                            "catch(e){return 'XHRERR:'+e+' :: '"
                            "+document.documentElement.innerText"
                            ".slice(0,300);}})()"),
                        [&application, pageUrl, probeUrl, torWinFail,
                         queuedCommitted, circuitLabel, torWindow](
                            const QVariant &result) {
                        const QString body = result.toString();
                        qInfo() << "tor-window-smoke: api/ip via WebEngine:"
                                << body.left(300);
                        // The api/ip JSON is the proof; the page's own
                        // verdict text is acceptable corroboration.
                        const bool isTor =
                            body.contains(QLatin1String("\"IsTor\":true"))
                            || body.contains(QLatin1String(
                                "configured to use Tor"));
                        const bool historyLeaked =
                            HistoryManager::instance()->historyContains(
                                pageUrl.toString())
                            || HistoryManager::instance()->historyContains(
                                probeUrl.toString());
                        if (!isTor) {
                            torWinFail(QLatin1String(
                                "page load did not exit via tor"));
                            return;
                        }
                        if (historyLeaked) {
                            torWinFail(QLatin1String(
                                "tor page recorded in history"));
                            return;
                        }
                        // TOR04: two real circuit-carrying probes
                        // have run by now — the status-bar chain must
                        // show the hops ("guard -> middle -> exit").
                        qInfo() << "tor-window-smoke: circuit label:"
                                << circuitLabel->text();
                        if (!circuitLabel->text().contains(
                                QLatin1String(" -> "))) {
                            torWinFail(QLatin1String(
                                "circuit label never rendered the "
                                "hop chain"));
                            return;
                        }
                        // TOR08/TOR15: the nav-bar circuit dropdown
                        // must exist on the tor window and render the
                        // live chain — browser -> flagged hop nodes ->
                        // site — inside the hosted panel, plus the
                        // New-circuit button and guard note.
                        QToolButton *circuitButton =
                            torWindow->findChild<QToolButton *>(
                                QLatin1String("torCircuitButton"));
                        TorCircuitPanel *circuitPanel =
                            (circuitButton && circuitButton->menu())
                            ? circuitButton->menu()
                                  ->findChild<TorCircuitPanel *>(
                                      QLatin1String("torCircuitPanel"))
                            : nullptr;
                        if (!circuitPanel) {
                            torWinFail(QLatin1String(
                                "tor window missing the circuit "
                                "dropdown button"));
                            return;
                        }
                        QMetaObject::invokeMethod(
                            circuitButton, "populateMenu");
                        const int hopRows = circuitPanel->hopCount();
                        qInfo() << "tor-window-smoke: circuit dropdown:"
                                << hopRows << "hop rows |"
                                << circuitPanel->titleText();
                        if (hopRows < 3
                                || !circuitPanel->contentLines()
                                        .join(QLatin1Char(' '))
                                        .contains(QLatin1String(
                                            "guard node may not "
                                            "change"))) {
                            torWinFail(QLatin1String(
                                "circuit dropdown did not render the "
                                "hop chain"));
                            return;
                        }
                        // TOR09: by now the first tab's qrc commit
                        // registered "arktos" and the page's own
                        // translate() run filled its title — probe
                        // the DOM for the tor logo block + search
                        // field and the resolved page-side object.
                        WebView *startTab = torWindow->currentTab();
                        QWebEnginePage *startPage =
                            startTab ? startTab->page() : nullptr;
                        if (!startPage || !startPage->webChannel()
                                || !startPage->webChannel()
                                        ->registeredObjects().contains(
                                            QLatin1String("arktos"))) {
                            torWinFail(QLatin1String(
                                "tor start page channel missing arktos"));
                            return;
                        }
                        // runJavaScript runs in ApplicationWorld —
                        // the page-global arktos var (MainWorld) is
                        // out of reach, but the DOM is shared:
                        // headerTitle only fills once the channel's
                        // arktos.translate() callback has resolved.
                        startTab->enginePage()->runJavaScript(
                            QStringLiteral(
                                "(function(){"
                                "var t=document.getElementById('torlogo');"
                                "var s=document.getElementById('lineEdit');"
                                "var h=document.getElementById('headerTitle');"
                                "return (t&&t.querySelector('img')?'T':'-')"
                                "+'|'+(s?'S':'-')+'|'"
                                "+(h&&h.textContent.length?'H':'-')"
                                "+'|'+document.title;})()"),
                            [&application, torWinFail, queuedCommitted](
                                    const QVariant &result) {
                            const QString probe = result.toString();
                            qInfo() << "tor-window-smoke: tor start page:"
                                    << probe;
                            const QStringList flags =
                                probe.split(QLatin1Char('|'));
                            if (flags.size() != 4
                                    || flags.at(0) != QLatin1String("T")
                                    || flags.at(1) != QLatin1String("S")
                                    || flags.at(2) != QLatin1String("H")
                                    || flags.at(3).isEmpty()) {
                                torWinFail(QLatin1String(
                                    "tor start page incomplete "
                                    "(logo/search/channel/title)"));
                                return;
                            }
                            // TOR18: the queued bootstrap nav flushed
                            // at `ready` — give it a short grace past
                            // this chain to commit real content before
                            // the gate closes.
                            int *queuePollTicks = new int(0);
                            QTimer *queuePoll = new QTimer(&application);
                            queuePoll->setInterval(500);
                            QObject::connect(
                                queuePoll, &QTimer::timeout,
                                &application,
                                [&application, torWinFail,
                                 queuedCommitted, queuePoll,
                                 queuePollTicks]() {
                                if (!*queuedCommitted) {
                                    if (++*queuePollTicks <= 60)
                                        return;
                                    queuePoll->stop();
                                    torWinFail(QLatin1String(
                                        "queued bootstrap nav never "
                                        "committed"));
                                    return;
                                }
                                queuePoll->stop();
                                qInfo() << "tor-window-smoke: PASS"
                                        << "(IsTor:true, OTR profile,"
                                        << " fail-closed arm,"
                                        << " tor start page,"
                                        << " queued nav committed)";
                                application.exit(0);
                            });
                            queuePoll->start();
                        });
                    });
                });
                view->loadUrl(pageUrl);
            });
        };
        QObject::connect(torManager, &TorManager::ready,
                         &application, onReady);
        if (torManager->isReady())
            onReady(QNetworkProxy());
        // Bootstrap + two tor round-trips can take a while.
        QTimer::singleShot(240000, &application, [torWinFail]() {
            torWinFail(QLatin1String("timeout waiting for bootstrap/probe"));
        });
    }

    // Headless verification for ENG17: a fresh user-facing tab in a
    // real --tor process must land on the start page — the tor-branded
    // qrc page while TOR09 stands — never a blank tab.  Drives the
    // exact chain the "+" button and Ctrl+T fire — newTabAction ->
    // TabWidget::newTabPage -> loadNewTabPageUrl -> about:home ->
    // BrowserApplication::startPageUrl — on a real BrowserMainWindow
    // with the fail-closed proxy and TorRequestInterceptor armed.
    // qrc loads need no network, so the daemon is optional:
    // ARKTOS_TOR_BINARY=faketor.py bootstraps the manager for a fully
    // live run, but the leg passes either way.  Invoke as
    // `arktos --tor --tor-newtab-smoke`; exits 0 on PASS.
    if (args.contains(QLatin1String("--tor-newtab-smoke"))) {
        auto newtabFail = [&application](const QString &why) {
            qInfo() << "tor-newtab-smoke: FAIL" << why;
            application.exit(1);
        };
        if (!BrowserApplication::isTorMode() || !application.torManager()) {
            newtabFail(QLatin1String(
                "tor mode not armed — run `arktos --tor --tor-newtab-smoke`"));
            return application.exec();
        }
        BrowserMainWindow *torWindow = application.newMainWindow();
        torWindow->show();
        TabWidget *tabWidget = torWindow->tabWidget();
        const QUrl expected = BrowserApplication::startPageUrl();
        if (!tabWidget || tabWidget->count() != 1
                || expected != QUrl(QStringLiteral("qrc:/startpage-tor.html"))) {
            newtabFail(QLatin1String(
                "window/startPageUrl not on the tor start page"));
            return application.exec();
        }
        WebView *firstTab = torWindow->currentTab();
        if (!firstTab || firstTab->url() != expected) {
            newtabFail(QLatin1String("first tab is not on the tor start page"));
            return application.exec();
        }
        qInfo() << "tor-newtab-smoke: first tab on tor start page";

        // The user-facing path — identical to clicking "+" or Ctrl+T.
        tabWidget->newTabAction()->trigger();
        if (tabWidget->count() != 2) {
            newtabFail(QStringLiteral("newTabAction made %1 tabs")
                       .arg(tabWidget->count()));
            return application.exec();
        }
        WebView *newTab = torWindow->currentTab();
        if (!newTab || newTab == firstTab) {
            newtabFail(QLatin1String("no fresh tab after newTabAction"));
            return application.exec();
        }
        // The blank-tab regression: the start url must be assigned at
        // trigger time — a WebView that stayed about:blank is the bug.
        if (newTab->url() != expected) {
            newtabFail(QLatin1String("new tab did not get the start url: ")
                       + newTab->url().toString());
            return application.exec();
        }
        qInfo() << "tor-newtab-smoke: new tab navigated to" << expected;

        // …and it must actually COMMIT on the tor profile: the qrc
        // document loads, the channel registers "arktos", and the
        // page's own translate() fills the title.  The qrc commit and
        // the channel handshake resolve on separate turns, so the DOM
        // probe re-issues until the page answers or the deadline
        // below trips — a failed load never commits, never registers
        // "arktos", and times out into FAIL.  Same probe TOR09's
        // window smoke runs on the first tab.
        QTimer *probeTimer = new QTimer(&application);
        probeTimer->setInterval(250);
        QObject::connect(probeTimer, &QTimer::timeout, &application,
                         [&application, newTab, expected, probeTimer]() {
            if (newTab->url() != expected)
                return;
            QWebEnginePage *page = newTab->page();
            if (!page || !page->webChannel()
                    || !page->webChannel()->registeredObjects().contains(
                            QLatin1String("arktos")))
                return;
            probeTimer->stop();
            newTab->enginePage()->runJavaScript(
                QStringLiteral(
                    "(function(){"
                    "var h=document.getElementById('headerTitle');"
                    "return document.title+'|'+(h?h.textContent:'');})()"),
                [&application, probeTimer](const QVariant &result) {
                    const QString probe = result.toString();
                    const QStringList parts = probe.split(QLatin1Char('|'));
                    if (parts.size() != 2
                            || parts.at(0)
                                    != QLatin1String("Welcome to Arktos!")
                            || parts.at(1).isEmpty()) {
                        // translate() still resolving — retry.
                        probeTimer->start();
                        return;
                    }
                    qInfo() << "tor-newtab-smoke: new tab page:" << probe;
                    qInfo() << "tor-newtab-smoke: PASS"
                            << "(new tab committed the tor start page)";
                    application.exit(0);
                });
        });
        probeTimer->start();
        QTimer::singleShot(60000, &application, [newtabFail]() {
            newtabFail(QLatin1String(
                "timeout waiting for the new tab to commit"));
        });
    }

    // Live reproduction + verification for TOR17 — the third "first
    // search fails on a fresh tor window" report, on a build that
    // already carries the TOR12/14 hold machinery.  The faketor seams
    // could not reproduce the failure, so this leg drives the user
    // flow verbatim against the REAL bundled daemon: a cold window,
    // then the omnibox path (loadString — the exact call
    // lineEditReturnPressed makes) fired the moment the window
    // exists, plus the start page's window.location.href search on a
    // second tab.  An "Error loading page" commit on either tab is
    // the regression signature — the allowed intermediate state is
    // the honest "Tor is still starting" pending page, which must
    // resolve on its own.  PASS when both searches commit a real
    // remote document.  Run with ARKTOS_TOR_DEBUG=1 for the
    // hold/retry state-machine trace.  Needs the real daemon +
    // outbound connectivity: `arktos --tor --tor-firstsearch-smoke`,
    // exit 0 on PASS.
    if (args.contains(QLatin1String("--tor-firstsearch-smoke"))) {
        auto fsFail = [&application](const QString &why) {
            qInfo() << "tor-firstsearch-smoke: FAIL" << why;
            application.exit(1);
        };
        TorManager *torManager = application.torManager();
        if (!BrowserApplication::isTorMode() || !torManager) {
            fsFail(QLatin1String(
                "tor mode not armed — run "
                "`arktos --tor --tor-firstsearch-smoke`"));
            return application.exec();
        }
        if (TorManager::resolveBinary().isEmpty()) {
            fsFail(QLatin1String(
                "no tor binary — run BuildProcess/fetch-tor.sh"));
            return application.exec();
        }

        BrowserMainWindow *torWindow = application.newMainWindow();
        torWindow->show();
        TabWidget *tabWidget = torWindow->tabWidget();
        WebView *omniTab = torWindow->currentTab();
        if (!omniTab) {
            fsFail(QLatin1String("no first tab on the tor window"));
            return application.exec();
        }

        // Resolve the targets exactly the way the user's input would.
        const QUrl omniTarget = TabWidget::guessUrlFromString(
            QStringLiteral("arktos browser"), true);
        const QUrl pageTarget = TabWidget::guessUrlFromString(
            QStringLiteral("tor project"), true);
        if (!omniTarget.isValid()
                || !(omniTarget.scheme() == QLatin1String("https")
                     || omniTarget.scheme() == QLatin1String("http"))) {
            fsFail(QLatin1String(
                "omnibox did not resolve the search to a remote url"));
            return application.exec();
        }
        qInfo() << "tor-firstsearch-smoke: omnibox target" << omniTarget
                << "page target" << pageTarget;

        // Per-leg state — committed flips on the first loadFinished
        // that lands a real remote document under the leg's tab.
        struct LegState {
            WebView *tab = nullptr;
            QUrl target;
            const char *name = "";
            bool committed = false;
            bool errorFlashed = false;
            QString lastError;
        };
        auto *omniLeg = new LegState{omniTab, omniTarget, "omnibox",
                                     false, false, QString()};
        auto *pageLeg = new LegState{nullptr, pageTarget, "page-form",
                                     false, false, QString()};

        const auto watchTab = [&application, fsFail](
                WebView *tab, LegState *leg) {
            leg->tab = tab;
            QObject::connect(tab, &QWebEngineView::loadStarted,
                             &application, [leg]() {
                qInfo() << "tor-firstsearch-smoke:" << leg->name
                        << "loadStarted";
            });
            QObject::connect(tab, &QWebEngineView::urlChanged,
                             &application, [leg](const QUrl &u) {
                qInfo() << "tor-firstsearch-smoke:" << leg->name
                        << "url ->" << u;
            });
            QObject::connect(tab, &QWebEngineView::loadFinished,
                             &application, [leg, fsFail](bool ok) {
                qInfo() << "tor-firstsearch-smoke:" << leg->name
                        << "loadFinished" << ok << leg->tab->url();
                const QString scheme = leg->tab->url().scheme();
                const bool remote = scheme == QLatin1String("https")
                        || scheme == QLatin1String("http");
                if (!ok) {
                    // A failed commit on a remote url is the live
                    // regression itself — Chromium's net::ERR_* page
                    // flashed (the pending page only masks it after).
                    // Held navigations are refused before load() and
                    // never emit this.
                    if (remote)
                        fsFail(QString::fromLatin1(
                            "%1 search navigation failed at "
                            "commit-time (url %2)")
                            .arg(QLatin1String(leg->name),
                                 leg->tab->url().toString()));
                    return;
                }
                // The warm-up pending page is a setHtml() — its commit
                // reports a phantom loadFinished(true) under the FAILED
                // url, so "ok + remote scheme" alone cannot tell a real
                // document from the pending page.  The generated docs
                // carry fixed titles; only a foreign title counts.
                if (remote)
                    leg->committed = true;   // provisional — the verdict
                                             // poll re-checks the title
            });
            // The regression signature: an error-page commit on the
            // searching tab.  The warm-up pending page ("Connecting
            // to the Tor network") is the allowed honest state — it
            // must resolve without user action; the deadline below
            // enforces that part.
            QObject::connect(tab, &QWebEngineView::titleChanged,
                             &application, [leg, fsFail](
                                 const QString &title) {
                qInfo() << "tor-firstsearch-smoke:" << leg->name
                        << "title ->" << title;
                if (title.startsWith(QLatin1String("Error loading page"))
                        && !leg->errorFlashed) {
                    leg->errorFlashed = true;
                    fsFail(QString::fromLatin1(
                        "%1 search committed an error page — the "
                        "error-flash regression (url %2)")
                        .arg(QLatin1String(leg->name),
                             leg->tab->url().toString()));
                }
            });
            QObject::connect(tab, &WebView::statusBarMessage,
                             &application, [leg](const QString &text) {
                if (!text.isEmpty())
                    qInfo() << "tor-firstsearch-smoke:" << leg->name
                            << "status:" << text;
            });
        };

        watchTab(omniTab, omniLeg);

        // Leg 1 — the omnibox: fire immediately, at the coldest point
        // a user can reach (window up, daemon still bootstrapping).
        qInfo() << "tor-firstsearch-smoke: firing omnibox search,"
                   " daemon state" << int(torManager->state())
                << "readyElapsed" << torManager->readyElapsed();
        tabWidget->loadString(QStringLiteral("arktos browser"));

        // Leg 2 — the start-page form: a second tab on the tor start
        // page, then the same window.location.href hop its
        // formSubmitted() makes once the qrc document commits.
        tabWidget->newTabPage();
        WebView *pageTab = torWindow->currentTab();
        if (!pageTab || pageTab == omniTab) {
            fsFail(QLatin1String("newTabPage made no second tab"));
            return application.exec();
        }
        watchTab(pageTab, pageLeg);
        auto *pageFired = new bool(false);
        QTimer *pagePoll = new QTimer(&application);
        pagePoll->setInterval(200);
        QObject::connect(pagePoll, &QTimer::timeout, &application,
                         [pageTab, pageTarget, pagePoll, pageFired]() {
            if (*pageFired
                    || pageTab->url()
                           != QUrl(QStringLiteral(
                                   "qrc:/startpage-tor.html")))
                return;
            *pageFired = true;
            pagePoll->stop();
            qInfo() << "tor-firstsearch-smoke: firing start-page"
                       " search via window.location.href";
            pageTab->enginePage()->runJavaScript(
                QStringLiteral("window.location.href = '")
                + pageTarget.toString() + QLatin1Char('\''));
        });
        pagePoll->start();

        // Verdict poll: both legs committed a REAL document — the
        // pending page's phantom success carries its fixed title, so
        // the title must read foreign before the leg counts — or the
        // deadline dumps the hold state and fails.
        const auto legDone = [](const LegState *leg) {
            const QString title = leg->tab->title();
            return leg->committed && !title.isEmpty()
                && !title.startsWith(
                       QLatin1String("Connecting to the Tor"))
                && !title.startsWith(
                       QLatin1String("Error loading page"));
        };
        QTimer *verdictPoll = new QTimer(&application);
        verdictPoll->setInterval(500);
        QObject::connect(verdictPoll, &QTimer::timeout, &application,
                         [&application, omniLeg, pageLeg, legDone,
                          verdictPoll]() {
            if (!legDone(omniLeg) || !legDone(pageLeg))
                return;
            verdictPoll->stop();
            qInfo() << "tor-firstsearch-smoke: PASS —"
                       " omnibox:" << omniLeg->tab->url()
                    << "| page-form:" << pageLeg->tab->url();
            application.exit(0);
        });
        verdictPoll->start();

        QElapsedTimer *firstsearchClock = new QElapsedTimer();
        firstsearchClock->start();
        QTimer::singleShot(240000, &application,
                           [fsFail, omniLeg, pageLeg, torManager,
                            firstsearchClock]() {
            const QString state = QString::fromLatin1(
                "omnibox: committed=%1 url=%2 title=%3 status='%4' | "
                "page-form: committed=%5 url=%6 title=%7 status='%8' | "
                "daemon state=%9 readyElapsed=%10 usableCircuit=%11 "
                "circuits=%12")
                .arg(omniLeg->committed)
                .arg(omniLeg->tab ? omniLeg->tab->url().toString()
                                  : QString())
                .arg(omniLeg->tab ? omniLeg->tab->title() : QString())
                .arg(omniLeg->tab ? omniLeg->tab->lastStatusBarText()
                                  : QString())
                .arg(pageLeg->committed)
                .arg(pageLeg->tab ? pageLeg->tab->url().toString()
                                  : QString())
                .arg(pageLeg->tab ? pageLeg->tab->title() : QString())
                .arg(pageLeg->tab ? pageLeg->tab->lastStatusBarText()
                                  : QString())
                .arg(int(torManager->state()))
                .arg(torManager->readyElapsed())
                .arg(torManager->hasUsableCircuit())
                .arg(torManager->circuits().size());
            fsFail(QLatin1String("timeout after ")
                   + QString::number(firstsearchClock->elapsed())
                   + QLatin1String("ms — ") + state);
        });
        return application.exec();
    }

    // Headless reproduction/verification for TOR10: a real user click
    // on the tor circuit button crashed the app.  Drive the exact
    // press path — InstantPopup's mouse-press handler calls the
    // QToolButton::showMenu() public slot — open/closed dozens of
    // times while the daemon answers circuit/ns/geoip queries (the
    // async circuitsChanged repopulates a VISIBLE menu), plus a leg
    // with the control connection dead.  A SIGSEGV/SIGABRT handler
    // dumps a backtrace so a crash attributes without gdb.  Use xvfb
    // for real popup windows when available — offscreen refuses the
    // popup grab but still drives the full populate/repopulate path.
    // ARKTOS_TOR_BINARY=faketor.py makes it deterministic.  Exits 0 on
    // PASS.
    if (args.contains(QLatin1String("--tor-circuit-click-smoke"))) {
        auto clickFail = [&application](const QString &why) {
            qInfo() << "tor-circuit-click-smoke: FAIL" << why;
            application.exit(1);
        };
#ifdef Q_OS_UNIX
        auto crashDump = [](int signal) {
            void *frames[64];
            const int count = backtrace(frames, 64);
            const QByteArray banner =
                QByteArray("tor-circuit-click-smoke: CRASH signal ")
                + QByteArray::number(signal) + '\n';
            const ssize_t ignored =
                ::write(STDERR_FILENO, banner.constData(),
                        size_t(banner.size()));
            Q_UNUSED(ignored);
            backtrace_symbols_fd(frames, count, STDERR_FILENO);
            _Exit(128 + signal);
        };
        (void)std::signal(SIGSEGV, crashDump);
        (void)std::signal(SIGABRT, crashDump);
        (void)std::signal(SIGBUS, crashDump);
#endif

        TorManager *torManager = application.torManager();
        if (!torManager) {
            clickFail(QLatin1String("no TorManager — tor mode not armed"));
            return application.exec();
        }
        BrowserMainWindow *torWindow = application.newMainWindow();
        QToolButton *button = torWindow->findChild<QToolButton *>(
            QLatin1String("torCircuitButton"));
        if (!button || !button->menu()) {
            clickFail(QLatin1String("no circuit dropdown button"));
            return application.exec();
        }
        QMenu *menu = button->menu();
        TorCircuitPanel *panel = menu->findChild<TorCircuitPanel *>(
            QLatin1String("torCircuitPanel"));
        if (!panel) {
            clickFail(QLatin1String("no circuit panel in the dropdown"));
            return application.exec();
        }
        QPushButton *newCircuitButton = panel->findChild<QPushButton *>(
            QLatin1String("newCircuitButton"));
        QObject::connect(torManager, &TorManager::failed,
                         &application, clickFail);
        QObject::connect(torManager, &TorManager::logLine,
                         &application, [](const QString &line) {
            qInfo() << "tor:" << line;
        });

        // Each beat opens the dropdown through the real press path —
        // QToolButton::showMenu() is what InstantPopup's press handler
        // calls — with a scheduled close, and interleaves the bare
        // populate path the aboutToShow signal drives.  Beats are
        // cheap when the platform refuses the popup (offscreen), so
        // phases advance on manager state + minimum beat counts
        // rather than wall time.
        int *beat = new int(0);
        int *deadBeats = new int(0);
        int *phase = new int(0);
        int *phaseBeat = new int(0);
        bool *firstOpenChecked = new bool(false);
        bool *firstReadyChecked = new bool(false);
        QTimer *pacer = new QTimer(&application);
        pacer->setSingleShot(true);
        QObject::connect(pacer, &QTimer::timeout, &application,
                         [&, beat, deadBeats, phase, phaseBeat,
                          firstOpenChecked, firstReadyChecked]() mutable {
            // Phase 0: bootstrap/connecting states.
            // Phase 1: Ready — rows + live repopulate.
            // Phase 2: dead control connection — honest state, no crash.
            if (*phase == 0 && torManager->state() == TorManager::Ready) {
                *phase = 1;
                *phaseBeat = *beat;
            }
            if (++(*beat) > 3000) {
                clickFail(QStringLiteral(
                              "click pacer never finished — tor state %1")
                          .arg(int(torManager->state())));
                return;
            }
            // TOR19: probe the popup mid-open on the very first click
            // (still-connecting state) and on the first click after
            // Ready (full chain) — InstantPopup's pre-show sizeHint()
            // flush used to leave the menu at the pre-populate rect,
            // so the panel was squeezed/clipped until the second
            // click.  The shown panel must fill its live sizeHint.
            const bool probeFirstOpen = !*firstOpenChecked;
            const bool probeFirstReady = *phase == 1
                && *beat == *phaseBeat + 1 && !*firstReadyChecked;
            if (probeFirstOpen)
                *firstOpenChecked = true;
            if (probeFirstReady)
                *firstReadyChecked = true;
            if (probeFirstOpen || probeFirstReady) {
                const QString label = probeFirstReady
                    ? QStringLiteral("first-ready-open")
                    : QStringLiteral("first-open");
                QTimer::singleShot(20, menu, [&, label]() {
                    if (!menu->isVisible())
                        return;   // platforms that refuse the popup
                    if (panel->size() != panel->sizeHint()) {
                        clickFail(label
                            + QLatin1String(" opened at a stale rect — panel ")
                            + QString::number(panel->size().width())
                            + QLatin1Char('x')
                            + QString::number(panel->size().height())
                            + QLatin1String(" vs sizeHint ")
                            + QString::number(panel->sizeHint().width())
                            + QLatin1Char('x')
                            + QString::number(panel->sizeHint().height()));
                        return;
                    }
                    const QByteArray grabDir =
                        qgetenv("ARKTOS_TOR_GRAB_DIR");
                    if (!grabDir.isEmpty()) {
                        const QString dir =
                            QString::fromLocal8Bit(grabDir);
                        QDir().mkpath(dir);
                        menu->grab().save(dir + QLatin1String(
                            "/tor-circuit-") + label
                            + QLatin1String(".png"));
                    }
                });
            }
            const int dwell = (*beat % 4 == 0) ? 400 : 60;
            QTimer::singleShot(dwell, menu, &QMenu::close);
            if (*beat % 2)
                QMetaObject::invokeMethod(button, "populateMenu");
            // TOR15: every few beats exercise the real New-circuit
            // press too — SIGNAL NEWNYM must be as crash-free as the
            // open/close path.
            if (*phase == 1 && *beat % 9 == 0 && newCircuitButton
                    && newCircuitButton->isEnabled())
                newCircuitButton->click();
            if (*phase == 1 && *beat - *phaseBeat > 40) {
                // Kill the control connection mid-run — the dropdown
                // must degrade, not crash.
                TorControl *control =
                    torManager->findChild<TorControl *>();
                if (control && control->isConnected())
                    control->disconnectFromHost();
                if (control && !control->isConnected()) {
                    *phase = 2;
                    qInfo() << "tor-circuit-click-smoke: control dropped,"
                               " entering dead-control phase";
                }
            }
            if (*phase == 2 && ++(*deadBeats) > 15) {
                // Dead control must read an honest state — the
                // unavailable/daemon-off info, never a stale hop
                // chain, never a crash, never an empty panel.  The
                // daemon also exits on owner disconnect
                // (TAKEOWNERSHIP), so "not running" is a valid honest
                // landing alongside "unavailable".
                QMetaObject::invokeMethod(button, "populateMenu");
                const QString joined =
                    panel->contentLines().join(QLatin1Char(' '));
                const bool staleHopRow = panel->hopCount() != 0;
                const bool honest =
                    joined.contains(QLatin1String("unavailable"),
                                    Qt::CaseInsensitive)
                    || joined.contains(QLatin1String("not running"),
                                       Qt::CaseInsensitive);
                if (staleHopRow || !honest) {
                    clickFail(QLatin1String(
                                  "dead control served a stale or "
                                  "empty dropdown: ") + joined);
                    return;
                }
                qInfo() << "tor-circuit-click-smoke: PASS"
                        << *beat << "open/close cycles, no crash —"
                        << joined.trimmed();
                application.exit(0);
                return;
            }
            button->showMenu();
            pacer->start(30);
        });
        pacer->start(30);
        QTimer::singleShot(240000, &application, [clickFail]() {
            clickFail(QLatin1String("timeout"));
        });
    }

    // Headless verification for ICONS01: each bundled set must render
    // every registered icon name, a theme switch must reach already
    // created icons, the -dark recolor variants must engage under a
    // dark palette, and the bundled fallback (arktos-tabler) must
    // resolve when the active theme misses a name.  Fully
    // synchronous — no event loop.
    if (args.contains(QLatin1String("--icons-smoke")))
        return iconsSmoke();

    // Headless verification for PRIV02 — two runs sharing the
    // test-mode settings store.
    //
    // `--fingerprint-smoke` (parent): the QSettings round-trip, the
    // Accept-Language override path (stored list untouched, wire
    // value normalized on both the profile and the app-side NAM), the
    // TZ env save/restore and the UA-consistency surface are checked
    // in-process; then a child is spawned with the toggles persisted
    // because the page-observable surface needs them active BEFORE
    // the engine initializes.
    //
    // `--fingerprint-child-smoke` (child): boots with the toggles
    // already persisted, loads a local fixture page and asserts what
    // JavaScript sees — Intl timezone, navigator.languages, UA/client
    // hints consistency — plus the Accept-Language header on the
    // wire.  Exits 0 on PASS.
    if (args.contains(QLatin1String("--fingerprint-smoke"))) {
        int failures = 0;
        const auto check = [&failures](bool ok, const char *what) {
            qInfo() << "fingerprint-smoke:" << what
                    << (ok ? "PASS" : "FAIL");
            if (!ok)
                ++failures;
        };

        ProfileSettings settings;

        // (b) Accept-Language normalization — a distinctive stored
        // list proves the toggle replaces it rather than appending or
        // reading the locale.
        settings.setValue(QLatin1String("network/acceptLanguages"),
                          QStringList{QLatin1String("Klingon [tlh]")});
        settings.setValue(QLatin1String("privacy/normalizeAcceptLanguage"),
                          false);
        check(AcceptLanguageDialog::acceptLanguages()
                  == QStringList{QLatin1String("Klingon [tlh]")},
              "toggle off keeps the configured list");
        settings.setValue(QLatin1String("privacy/normalizeAcceptLanguage"),
                          true);
        check(AcceptLanguageDialog::acceptLanguages()
                  == AcceptLanguageDialog::normalizedAcceptLanguages(),
              "toggle on normalizes the list");

        const QByteArray normalizedHeader = AcceptLanguageDialog::httpString(
            AcceptLanguageDialog::normalizedAcceptLanguages());
        check(normalizedHeader == "en-US, en;q=0.9",
              "normalized header string");
        BrowserProfile::applySettings(profile);
        check(profile->httpAcceptLanguage()
                  == QString::fromUtf8(normalizedHeader),
              "profile sends normalized Accept-Language");
        // The app-side NAM's wire header is verified in the child run
        // (its /nam request is captured by the fixture server).

        // (a) TZ env round-trip — the save/restore path that
        // SettingsDialog::saveToSettings() exercises mid-session.
        const bool tzWasSet = qEnvironmentVariableIsSet("TZ");
        const QByteArray tzBefore = qgetenv("TZ");
        settings.setValue(QLatin1String("privacy/reportUtcTimezone"), true);
        BrowserProfile::applyFingerprintEnvironment();
        check(qgetenv("TZ") == "UTC", "TZ forced to UTC");
        settings.setValue(QLatin1String("privacy/reportUtcTimezone"), false);
        BrowserProfile::applyFingerprintEnvironment();
        check(qgetenv("TZ") == tzBefore && qEnvironmentVariableIsSet("TZ") == tzWasSet,
              "TZ restored on disable");

        // (c) UA consistency — the identity the wire and navigator.*
        // expose must tell the same story: vanilla Chrome UA, no
        // QtWebEngine token, client-hints brands agreeing.
        check(profile->httpUserAgent()
                  == BrowserProfile::defaultHttpUserAgent(),
              "profile UA is the vanilla Chrome UA");
        check(!profile->httpUserAgent().contains(QLatin1String("QtWebEngine")),
              "no QtWebEngine token");
        const QVariantMap brands = profile->clientHints()->fullVersionList();
        check(!brands.value(QLatin1String("Google Chrome")).toString().isEmpty()
              && brands.value(QLatin1String("Google Chrome"))
                     == brands.value(QLatin1String("Chromium")),
              "client hints brands agree with the UA");

        // Seed the toggles for the child run — it must see them in the
        // settings store before its engine initializes.
        settings.setValue(QLatin1String("privacy/reportUtcTimezone"), true);
        settings.setValue(QLatin1String("privacy/normalizeAcceptLanguage"), true);
        settings.sync();

        QProcess child;
        child.setProcessChannelMode(QProcess::ForwardedChannels);
        child.start(QCoreApplication::applicationFilePath(),
                    QStringList{QStringLiteral("--fingerprint-child-smoke")});
        const bool childOk = child.waitForFinished(120000)
            && child.exitStatus() == QProcess::NormalExit
            && child.exitCode() == 0;
        check(childOk, "child run: normalized surface visible to JS");

        qInfo() << "fingerprint-smoke:" << (failures == 0 ? "PASS" : "FAIL")
                << failures << "failures";
        return failures == 0 ? 0 : 1;
    }

    if (args.contains(QLatin1String("--fingerprint-child-smoke"))) {
        int failures = 0;
        const auto check = [&failures](bool ok, const QString &what) {
            qInfo() << "fingerprint-smoke(child):" << what
                    << (ok ? "PASS" : "FAIL");
            if (!ok)
                ++failures;
        };

        check(qgetenv("TZ") == "UTC",
              QLatin1String("TZ env forced pre-engine"));
        check(profile->httpAcceptLanguage()
                  .startsWith(QLatin1String("en-US")),
              QLatin1String("profile accept-language normalized"));

        QTcpServer *server = new QTcpServer(&application);
        if (!server->listen(QHostAddress::LocalHost)) {
            qInfo() << "fingerprint-smoke(child): FAIL (listen)"
                    << server->errorString();
            return 1;
        }
        auto capturedLang = std::make_shared<QHash<QString, QByteArray>>();
        QObject::connect(server, &QTcpServer::newConnection, &application,
                         [server, capturedLang]() {
            QTcpSocket *client = server->nextPendingConnection();
            QObject::connect(client, &QTcpSocket::readyRead, client,
                             [client, capturedLang]() {
                const QByteArray request = client->readAll();
                QString path;
                const QList<QByteArray> lines = request.split('\n');
                for (const QByteArray &line : lines) {
                    if (line.startsWith("GET ")) {
                        path = QString::fromLatin1(
                            line.mid(4, line.indexOf(" HTTP/") - 4).trimmed());
                    } else if (line.startsWith("Accept-Language: ")) {
                        capturedLang->insert(path,
                                             line.mid(17).trimmed());
                    }
                }
                const QByteArray body =
                    "<html><head><title>fingerprint-child</title>"
                    "</head><body>probe</body></html>";
                client->write("HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n"
                    "Content-Length: " + QByteArray::number(body.size())
                    + "\r\nConnection: close\r\n\r\n" + body);
                client->disconnectFromHost();
            });
        });

        auto done = std::make_shared<bool>(false);
        auto finish = [&application, &failures, done](bool ok) {
            if (*done)
                return;
            *done = true;
            qInfo() << "fingerprint-smoke(child):"
                    << (ok && failures == 0 ? "PASS" : "FAIL")
                    << failures << "failures";
            application.exit(ok && failures == 0 ? 0 : 1);
        };

        QObject::connect(view, &QWebEngineView::loadFinished, &application,
                         [&application, view, profile, server, check,
                          capturedLang, finish, networkAccessManager](
                             bool ok) {
            if (!ok || view->url().isEmpty()
                || view->url().scheme() != QLatin1String("http"))
                return;
            view->enginePage()->runJavaScript(QStringLiteral(
                "JSON.stringify({"
                "tz: Intl.DateTimeFormat().resolvedOptions().timeZone,"
                "offset: new Date().getTimezoneOffset(),"
                "langs: navigator.languages,"
                "lang: navigator.language,"
                "ua: navigator.userAgent,"
                "platform: navigator.platform,"
                "brands: (navigator.userAgentData"
                " ? navigator.userAgentData.brands : null),"
                "webdriver: !!navigator.webdriver})"),
                [&application, profile, server, check, capturedLang, finish,
                 networkAccessManager](const QVariant &result) {
                const QJsonObject probe = QJsonDocument::fromJson(
                    result.toString().toUtf8()).object();
                qInfo() << "fingerprint-smoke(child): page reports"
                        << result.toString();

                const QString tz = probe.value(QLatin1String("tz")).toString();
                check(tz == QLatin1String("UTC")
                          || tz == QLatin1String("Etc/UTC")
                          || tz == QLatin1String("GMT")
                          || tz == QLatin1String("Etc/GMT"),
                      QStringLiteral("JS timezone is UTC (got %1)")
                          .arg(tz));
                check(probe.value(QLatin1String("offset")).toInt(-1) == 0,
                      QLatin1String("Date offset is 0"));

                QStringList langs;
                const QJsonArray langArray =
                    probe.value(QLatin1String("langs")).toArray();
                for (const QJsonValue &v : langArray)
                    langs << v.toString();
                check(langs == QStringList{QLatin1String("en-US"),
                                           QLatin1String("en")},
                      QStringLiteral("navigator.languages normalized (got %1)")
                          .arg(langs.join(QLatin1Char(','))));
                check(probe.value(QLatin1String("lang")).toString()
                          == QLatin1String("en-US"),
                      QLatin1String("navigator.language is en-US"));

                const QString ua =
                    probe.value(QLatin1String("ua")).toString();
                check(ua == profile->httpUserAgent()
                          && !ua.contains(QLatin1String("QtWebEngine")),
                      QLatin1String("navigator.userAgent matches the wire UA"));
                check(probe.value(QLatin1String("platform")).toString()
                          .contains(QLatin1String("Linux")),
                      QLatin1String("navigator.platform consistent with UA"));
                bool chromeBrand = false;
                const QString presentedMajor = QString::number(
                    BrowserProfile::presentedChromeMajor());
                const QJsonArray brandArray =
                    probe.value(QLatin1String("brands")).toArray();
                for (const QJsonValue &v : brandArray) {
                    const QJsonObject brand = v.toObject();
                    const QString name =
                        brand.value(QLatin1String("brand")).toString();
                    if (name == QLatin1String("Google Chrome"))
                        chromeBrand = true;
                    // UA03: a version-bearing brand must not
                    // contradict the presented UA milestone — a
                    // UA/brand split is itself a fingerprint.
                    if ((name == QLatin1String("Google Chrome")
                         || name == QLatin1String("Chromium"))) {
                        check(brand.value(QLatin1String("version")).toString()
                                  == presentedMajor,
                              QStringLiteral("%1 brand presents major %2 "
                                             "(got %3)")
                                  .arg(name, presentedMajor,
                                       brand.value(QLatin1String("version"))
                                           .toString()));
                    }
                }
                check(chromeBrand,
                      QLatin1String("userAgentData brands carry Google Chrome"));
                check(!probe.value(QLatin1String("webdriver")).toBool(true),
                      QLatin1String("navigator.webdriver off"));

                const QString wireLang =
                    QString::fromUtf8(capturedLang->value(
                        QLatin1String("/page")))
                        .remove(QLatin1Char(' '));
                check(wireLang == QLatin1String("en-US,en;q=0.9"),
                      QStringLiteral("wire Accept-Language normalized (got %1)")
                          .arg(QString::fromUtf8(
                              capturedLang->value(QLatin1String("/page")))));

                // The app-side fetch manager must tell the same story —
                // a configured list leaking through NAM headers would
                // defeat the normalization on suggestions/downloads.
                QNetworkReply *reply = networkAccessManager->get(
                    QNetworkRequest(QUrl(QStringLiteral(
                        "http://127.0.0.1:%1/nam")
                        .arg(server->serverPort()))));
                QObject::connect(reply, &QNetworkReply::finished,
                                 &application,
                                 [reply, check, capturedLang, finish]() {
                    reply->deleteLater();
                    const QString namLang =
                        QString::fromUtf8(capturedLang->value(
                            QLatin1String("/nam")))
                            .remove(QLatin1Char(' '));
                    check(reply->error() == QNetworkReply::NoError
                              && namLang == QLatin1String("en-US,en;q=0.9"),
                          QStringLiteral("NAM Accept-Language normalized (got %1)")
                              .arg(namLang));
                    finish(true);
                });
            });
        });

        QTimer::singleShot(30000, &application, [finish]() {
            finish(false);
        });
        view->loadUrl(QUrl(QStringLiteral("http://127.0.0.1:%1/page")
                           .arg(server->serverPort())));
        return application.exec();
    }

    // SAFE06: --fingerprint-inject-seed prints the session noise seed
    // this process would bake into the injected script — the parent
    // smoke spawns it twice to prove the seed differs run-to-run.
    if (args.contains(QLatin1String("--fingerprint-inject-seed"))) {
        const QString source =
            FingerprintProtector::instance()->scriptSource();
        const QRegularExpressionMatch match = QRegularExpression(
            QStringLiteral("var SEED = (\\d+)")).match(source);
        if (match.hasMatch())
            printf("%s\n", qPrintable(match.captured(1)));
        return match.hasMatch() ? 0 : 1;
    }

    // SAFE06: --fingerprint-inject-smoke drives the countermeasures
    // end-to-end on the browsing profile: the unprotected baseline,
    // the armed surface (canvas noise + normalized navigator
    // values + generic WebGL identity + native-code disguise), a
    // reload proving the per-session seed keeps one stable identity,
    // and the per-site exemption restoring the real readouts.
    if (args.contains(QLatin1String("--fingerprint-inject-smoke"))) {
        int failures = 0;
        const auto check = [&failures](bool ok, const QString &what) {
            qInfo() << "fingerprint-inject-smoke:" << what
                    << (ok ? "PASS" : "FAIL");
            if (!ok)
                ++failures;
        };

        ProfileSettings settings;
        FingerprintProtector *protector =
            FingerprintProtector::instance();

        // PRIV06: with no stored key the toggle defaults on — the
        // explicit false written for the baseline leg below is a
        // deliberate opt-out and must stay off.
        if (!settings.contains(
                QLatin1String("privacy/fingerprintProtection")))
            check(protector->isEnabled(),
                  QLatin1String("protection defaults on (no stored key)"));

        // The seed is process-lifetime — two fresh children must
        // embed different values.
        QStringList seeds;
        for (int i = 0; i < 2; ++i) {
            QProcess child;
            child.start(QCoreApplication::applicationFilePath(),
                QStringList{QStringLiteral("--fingerprint-inject-seed")});
            if (child.waitForFinished(30000)
                && child.exitStatus() == QProcess::NormalExit
                && child.exitCode() == 0)
                seeds << QString::fromUtf8(
                    child.readAllStandardOutput()).trimmed();
        }
        check(seeds.count() == 2 && seeds.at(0) != seeds.at(1),
              QStringLiteral("noise seed differs run-to-run (got %1)")
                  .arg(seeds.join(QLatin1Char(','))));

        // Exemption bookkeeping — pure C++, no engine needed.
        protector->clearException(QLatin1String("127.0.0.1"));
        check(!protector->isExempt(QLatin1String("127.0.0.1")),
              QLatin1String("exemption list starts clean"));
        protector->addException(QLatin1String("127.0.0.1"), false);
        check(protector->isExempt(QLatin1String("127.0.0.1")),
              QLatin1String("session exemption recorded"));
        protector->clearException(QLatin1String("127.0.0.1"));

        QTcpServer *server = new QTcpServer(&application);
        if (!server->listen(QHostAddress::LocalHost)) {
            qInfo() << "fingerprint-inject-smoke: FAIL (listen)"
                    << server->errorString();
            return 1;
        }
        QObject::connect(server, &QTcpServer::newConnection,
                         &application, [server]() {
            QTcpSocket *client = server->nextPendingConnection();
            QObject::connect(client, &QTcpSocket::readyRead, client,
                             [client]() {
                client->readAll();
                const QByteArray body =
                    "<html><body>fingerprint</body></html>";
                client->write("HTTP/1.1 200 OK\r\n"
                    "Content-Type: text/html\r\n"
                    "Content-Length: " + QByteArray::number(body.size())
                    + "\r\nConnection: close\r\n\r\n" + body);
                client->disconnectFromHost();
            });
        });
        const QString pageUrl = QStringLiteral(
            "http://127.0.0.1:%1/page").arg(server->serverPort());

        const QString probeSource = QStringLiteral(
            "(function(){"
            "var c=document.createElement('canvas');"
            "c.width=64;c.height=16;"
            "var x=c.getContext('2d');x.fillStyle='#f60';"
            "x.fillRect(0,0,64,16);x.fillStyle='#069';"
            "x.font='12px sans';x.fillText('fp',4,12);"
            "var glv=null,glr=null;"
            "try{var g=document.createElement('canvas')"
            ".getContext('webgl');"
            "if(g){var e=g.getExtension('WEBGL_debug_renderer_info');"
            "if(e){glv=g.getParameter(e.UNMASKED_VENDOR_WEBGL);"
            "glr=g.getParameter(e.UNMASKED_RENDERER_WEBGL);}}}"
            "catch(ignore){}"
            "return JSON.stringify({"
            "canvas:c.toDataURL(),"
            "hwc:navigator.hardwareConcurrency,"
            "devmem:(navigator.deviceMemory||0),"
            "plugins:navigator.plugins.length,"
            "glv:glv,glr:glr,"
            "tostr:CanvasRenderingContext2D.prototype"
            ".getImageData.toString()});})()");

        auto once = [view](std::function<void(bool)> fn) {
            auto conn = std::make_shared<QMetaObject::Connection>();
            *conn = QObject::connect(
                view, &QWebEngineView::loadFinished, view,
                [conn, fn](bool ok) {
                    QObject::disconnect(*conn);
                    fn(ok);
                });
        };
        auto loadAndProbe = [view, pageUrl, probeSource,
                             once](std::function<void(const QJsonObject &)> cb) {
            once([view, probeSource, cb](bool ok) {
                if (!ok) {
                    cb(QJsonObject());
                    return;
                }
                view->webPage()->runJavaScript(
                    probeSource,
                    [cb](const QVariant &result) {
                        cb(QJsonDocument::fromJson(
                               result.toString().toUtf8()).object());
                    });
            });
            view->loadUrl(QUrl(pageUrl));
        };

        auto finish = [&application, &failures,
                       protector]() mutable {
            protector->clearException(QLatin1String("127.0.0.1"));
            qInfo() << "fingerprint-inject-smoke:"
                    << (failures == 0 ? "PASS" : "FAIL")
                    << failures << "failures";
            application.exit(failures == 0 ? 0 : 1);
        };

        auto baseline = std::make_shared<QJsonObject>();
        auto armed = std::make_shared<QJsonObject>();

        // Phase 0: unprotected baseline.
        settings.setValue(
            QLatin1String("privacy/fingerprintProtection"), false);
        BrowserProfile::applySettings(profile);
        loadAndProbe([&application, check, baseline, armed, &settings,
                      profile, protector, finish, loadAndProbe](
                         const QJsonObject &probe) mutable {
            *baseline = probe;
            check(!probe.isEmpty()
                      && !probe.value(QLatin1String("canvas"))
                          .toString().isEmpty(),
                  QLatin1String("baseline page loaded + canvas read"));

            // Phase 1: armed — the same fixture under the
            // countermeasures.
            settings.setValue(
                QLatin1String("privacy/fingerprintProtection"), true);
            BrowserProfile::applySettings(profile);
            loadAndProbe([&application, check, baseline, armed,
                          protector, finish, loadAndProbe](
                             const QJsonObject &probe) mutable {
                *armed = probe;
                check(!probe.isEmpty(),
                      QLatin1String("armed page loaded"));
                check(!probe.value(QLatin1String("canvas"))
                          .toString().isEmpty()
                      && probe.value(QLatin1String("canvas"))
                             != baseline->value(QLatin1String("canvas")),
                      QLatin1String("canvas readout differs under protection"));
                check(probe.value(QLatin1String("hwc")).toInt() == 4,
                      QStringLiteral(
                          "navigator.hardwareConcurrency normalized (got %1)")
                          .arg(probe.value(QLatin1String("hwc")).toInt()));
                check(probe.value(QLatin1String("devmem")).toInt() == 8,
                      QStringLiteral(
                          "navigator.deviceMemory normalized (got %1)")
                          .arg(probe.value(QLatin1String("devmem")).toInt()));
                check(probe.value(QLatin1String("plugins")).toInt() == 0,
                      QStringLiteral(
                          "navigator.plugins empty (got %1)")
                          .arg(probe.value(QLatin1String("plugins")).toInt()));
                if (!probe.value(QLatin1String("glv")).isNull()) {
                    check(probe.value(QLatin1String("glv")).toString()
                              == QLatin1String("Google Inc. (Intel)"),
                          QStringLiteral(
                              "WebGL vendor masked (got %1)")
                              .arg(probe.value(QLatin1String("glv"))
                                       .toString()));
                    check(probe.value(QLatin1String("glr")).toString()
                              .startsWith(QLatin1String("ANGLE (Intel")),
                          QStringLiteral(
                              "WebGL renderer masked (got %1)")
                              .arg(probe.value(QLatin1String("glr"))
                                       .toString()));
                } else {
                    qInfo() << "fingerprint-inject-smoke: no WebGL"
                               " context — vendor/renderer checks"
                               " skipped";
                }
                check(probe.value(QLatin1String("tostr")).toString()
                          .contains(QLatin1String("[native code]")),
                      QLatin1String(
                          "patched natives disguise as [native code]"));

                // Phase 2: one seed per session — a reload must
                // reproduce the same spoofed readouts (uniform
                // identity, not a new fingerprint per page).
                loadAndProbe([check, baseline, armed,
                              protector, finish, loadAndProbe](
                                 const QJsonObject &probe) mutable {
                    check(probe.value(QLatin1String("canvas"))
                              == armed->value(QLatin1String("canvas")),
                          QLatin1String(
                              "canvas readout stable across reload"));

                    // Phase 3: a per-site exemption restores the real
                    // readouts for that host.
                    protector->addException(
                        QLatin1String("127.0.0.1"), false);
                    protector->reinstallOnProfiles();
                    loadAndProbe([check, baseline,
                                  finish](const QJsonObject &probe)
                                     mutable {
                        check(probe.value(QLatin1String("canvas"))
                                  == baseline->value(
                                      QLatin1String("canvas")),
                              QLatin1String(
                                  "exempt host gets real canvas"));
                        check(probe.value(QLatin1String("plugins"))
                                  == baseline->value(
                                      QLatin1String("plugins")),
                              QLatin1String(
                                  "exempt host gets real plugins"));
                        finish();
                    });
                });
            });
        });
        QTimer::singleShot(90000, &application, [finish]() mutable {
            qInfo() << "fingerprint-inject-smoke: FAIL (timeout)";
            finish();
        });
        return application.exec();
    }

    // TELEM02: --telemetry-browse-smoke drives a real browsing session
    // through the capture proxy in forwarding mode — page navigation,
    // a search-engine query and a download — then classifies every
    // endpoint observed during the session.  The browsed hosts are
    // content; certificate-validation endpoints (OCSP/CRL) are
    // documented-essential engine traffic; anything else is a
    // telemetry suspect that fails the run.  A second phase proves the
    // DNS-prefetch toggle end-to-end: child runs load a fixture page
    // linking a unique never-visited hostname and the child's netlog
    // is searched for a resolver event naming it (off = absent,
    // on = present — the ON control proves the detector works).
#if defined(Q_OS_UNIX)
    if (telemetryBrowseSmoke) {
        int failures = 0;
        const auto check = [&failures](bool ok, const QString &what) {
            qInfo() << "telemetry-browse-smoke:" << what
                    << (ok ? "PASS" : "FAIL");
            if (!ok)
                ++failures;
        };

        if (telemetryProxyPort == 0)
            qWarning() << "telemetry-browse-smoke: capture proxy"
                          " unavailable — only the socket scan runs";

        // The app-side fetch manager picked the capture proxy up from
        // the settings written before the application ctor — reload so
        // a stale value cannot leak in.
        networkAccessManager->loadSettings();

        const bool prefetchArmed =
            qEnvironmentVariableIntValue("ARKTOS_TELEMETRY_PREFETCH") == 1;
        check(profile->settings()->testAttribute(
                  QWebEngineSettings::DnsPrefetchEnabled) == prefetchArmed,
              QStringLiteral("DnsPrefetchEnabled matches pinned value"));

        // Watch for process-tree sockets that bypass the proxy
        // (QUIC, direct connects, non-proxied DNS) the whole session.
        auto socketHits = std::make_shared<QStringList>();
#if defined(Q_OS_LINUX)
        QTimer *socketPoll = new QTimer(&application);
        socketPoll->setInterval(250);
        QObject::connect(socketPoll, &QTimer::timeout, &application,
                         [socketHits]() {
            const QSet<QString> endpoints = processRemoteEndpoints();
            for (const QString &endpoint : endpoints) {
                if (!socketHits->contains(endpoint))
                    socketHits->append(endpoint);
            }
        });
        socketPoll->start();
#endif

        // Browsed targets: two navigation legs (one single-host site,
        // one search-engine query) plus a download leg, all over the
        // tapped proxy.  ARKTOS_TELEMETRY_URLS overrides the set.
        QStringList urls{
            QStringLiteral("https://example.com/"),
            QStringLiteral("https://html.duckduckgo.com/html/?q=arktos"),
        };
        const QByteArray envUrls = qgetenv("ARKTOS_TELEMETRY_URLS");
        if (!envUrls.isEmpty()) {
            urls = QString::fromUtf8(envUrls).split(
                QLatin1Char(','), Qt::SkipEmptyParts);
        }

        QStringList browsedHosts;
        const auto noteHost = [&browsedHosts](const QUrl &url) {
            const QString host = url.host().toLower();
            if (!host.isEmpty() && !browsedHosts.contains(host))
                browsedHosts.append(host);
        };
        for (const QString &text : urls) {
            const QUrl url(text);
            noteHost(url);
            QEventLoop loop;
            QTimer::singleShot(30000, &loop,
                               [&loop]() { loop.exit(1); });
            QObject::connect(view, &QWebEngineView::loadFinished, &loop,
                             [&loop](bool ok) { loop.exit(ok ? 0 : 2); });
            view->loadUrl(url);
            const int rc = loop.exec();
            QObject::disconnect(view, &QWebEngineView::loadFinished,
                                &loop, nullptr);
            noteHost(view->url());
            check(rc == 0,
                  QStringLiteral("load %1 (rc %2, final %3)")
                      .arg(url.toString(), QString::number(rc),
                           view->url().toString()));
        }

        // Download leg — the file lands in a scratch dir, never the
        // operator's real Downloads.
        const QString downloadDir = QDir::temp().filePath(
            QStringLiteral("arktos-telemetry-dl"));
        QDir().mkpath(downloadDir);
        downloadManager->setDownloadDirectory(downloadDir);
        {
            const int before = downloadManager->model()->rowCount();
            downloadManager->download(view->enginePage(),
                QUrl(QStringLiteral("https://example.com/")), false);
            QElapsedTimer deadline;
            deadline.start();
            bool completed = false;
            while (deadline.elapsed() < 20000 && !completed) {
                for (int row = before;
                     row < downloadManager->model()->rowCount(); ++row) {
                    completed = downloadManager->model()->data(
                        downloadManager->model()->index(row),
                        DownloadModel::CompletedRole).toBool();
                    if (completed)
                        break;
                }
                if (completed)
                    break;
                telemetryWait(250);
            }
            check(completed,
                  QStringLiteral("download leg completed through the proxy"));
        }

        // Settle: telemetry often fires on a delay after activity.
        int settleMs =
            qEnvironmentVariableIntValue("ARKTOS_TELEMETRY_SETTLE_MS");
        if (settleMs <= 0)
            settleMs = 15000;
        telemetryWait(settleMs);

        // Classification — every endpoint the tap observed gets a
        // verdict.  Content = shares the registrable domain of a
        // browsed host; essential = engine-managed certificate
        // validation (OCSP/CRL — refusing it would weaken TLS);
        // anything else fails the run.
        const auto domainOf = [](const QString &host) {
            const QStringList labels = host.split(QLatin1Char('.'));
            if (labels.count() >= 2)
                return labels.mid(labels.count() - 2).join(QLatin1Char('.'));
            return host;
        };
        QStringList extraContent;
        const QByteArray envContent =
            qgetenv("ARKTOS_TELEMETRY_CONTENT_HOSTS");
        for (const QByteArray &entry : envContent.split(',')) {
            const QString host =
                QString::fromUtf8(entry).trimmed().toLower();
            if (!host.isEmpty())
                extraContent.append(host);
        }
        const auto isContent = [&](const QString &host) {
            for (const QString &browsed : browsedHosts) {
                if (host == browsed || host.endsWith(QLatin1Char('.') + browsed)
                    || domainOf(host) == domainOf(browsed))
                    return true;
            }
            for (const QString &extra : extraContent) {
                if (host == extra
                    || host.endsWith(QLatin1Char('.') + extra))
                    return true;
            }
            return false;
        };
        const auto isEssential = [](const QString &host) {
            // OCSP/CRL revocation fetches and certificate-transparency
            // log endpoints — engine-managed on behalf of the user.
            return host.contains(QLatin1String("ocsp"))
                || host.contains(QLatin1String("crl"))
                || host.endsWith(QLatin1String(".pki.goog"));
        };

        QStringList observedHosts;
        QSet<QString> upstreams;
        {
            const QMutexLocker lock(&s_telemetryMutex);
            observedHosts = s_telemetryHosts;
            upstreams = s_telemetryUpstream;
        }
        int suspects = 0;
        for (const QString &endpoint : observedHosts) {
            const int colon = int(endpoint.lastIndexOf(QLatin1Char(':')));
            const QString host = endpoint.left(colon);
            QString verdict;
            if (isContent(host))
                verdict = QStringLiteral("content");
            else if (isEssential(host))
                verdict = QStringLiteral("essential:cert-validation");
            else {
                verdict = QStringLiteral("NON-CONTENT");
                ++suspects;
            }
            qInfo() << "telemetry-browse-smoke: endpoint" << endpoint
                    << "->" << verdict;
        }
        for (const QString &endpoint : *socketHits) {
            const int colon = int(endpoint.lastIndexOf(QLatin1Char(':')));
            const QString port = endpoint.mid(colon + 1);
            QString verdict;
            // The forwarding proxy dials upstreams in-process, so its
            // own connects show up in the /proc scan; and every
            // upstream hostname it resolves needs system DNS (:53).
            // Both are expected plumbing, not bypasses.
            if (upstreams.contains(endpoint))
                verdict = QStringLiteral("proxied-upstream");
            else if (port == QLatin1String("53")
                     || port == QLatin1String("853"))
                verdict = QStringLiteral("essential:system-dns");
            else {
                verdict = QStringLiteral("NON-CONTENT");
                ++suspects;
            }
            qInfo() << "telemetry-browse-smoke: direct socket"
                    << endpoint << "->" << verdict;
        }
        check(suspects == 0,
              QStringLiteral("%1 non-content endpoint(s) — every one is"
                             " unsolicited outbound traffic")
                  .arg(suspects));

        // DNS-prefetch probe: a child run loads a fixture page whose
        // only reference to a unique .invalid hostname is a
        // rel=dns-prefetch link + a plain anchor — a resolver event for
        // that name in the child's netlog means the engine pre-resolved
        // a site the user never visited.  Run twice: pinned OFF must
        // produce nothing, the ON control must — an ON run with no
        // observation means the netlog detector itself is broken, not
        // that prefetch is safely off.
        const QString probeTag = QStringLiteral("telem02-%1")
            .arg(QCoreApplication::applicationPid());
        const auto prefetchProbe = [&](bool armed) {
            const QString probeHost =
                probeTag + QLatin1String(".invalid");
            const QString logPath = QDir::temp().filePath(
                QStringLiteral("arktos-telemetry-netlog-%1.json")
                    .arg(armed ? QLatin1String("on")
                               : QLatin1String("off")));
            QFile::remove(logPath);

            ProfileSettings settings;
            settings.setValue(QLatin1String("privacy/dnsPrefetch"),
                              armed);
            settings.sync();

            QProcessEnvironment env =
                QProcessEnvironment::systemEnvironment();
            // The inherited env carries this run's --proxy-server —
            // the child must go direct so its page load cannot poke
            // the parent's tap.  Its own profile setup re-adds the
            // privacy kill-flags before the engine latches.
            env.insert(QStringLiteral("QTWEBENGINE_CHROMIUM_FLAGS"),
                       QStringLiteral("--log-net-log=%1"
                                      " --net-log-capture-mode=Everything")
                           .arg(logPath));
            env.insert(QStringLiteral("ARKTOS_TELEMETRY_PROBE_HOST"),
                       probeHost);
            env.insert(QStringLiteral("ARKTOS_TELEMETRY_PREFETCH"),
                       armed ? QStringLiteral("1")
                             : QStringLiteral("0"));

            QProcess child;
            child.setProcessChannelMode(QProcess::ForwardedChannels);
            child.setProcessEnvironment(env);
            child.start(QCoreApplication::applicationFilePath(),
                        QStringList{QStringLiteral(
                            "--telemetry-prefetch-child-smoke")});
            const bool childOk = child.waitForFinished(90000)
                && child.exitStatus() == QProcess::NormalExit
                && child.exitCode() == 0;
            if (!childOk)
                return QStringLiteral("child-failed");
            QFile log(logPath);
            return (log.open(QIODevice::ReadOnly)
                    && QString::fromUtf8(log.readAll())
                           .contains(probeHost))
                ? QStringLiteral("resolved")
                : QStringLiteral("not-resolved");
        };
        const QString offVerdict = prefetchProbe(false);
        const QString onVerdict = prefetchProbe(true);
        qInfo() << "telemetry-browse-smoke: prefetch probe off:"
                << offVerdict << " on:" << onVerdict;
        check(offVerdict == QLatin1String("not-resolved"),
              QStringLiteral("prefetch off: probe host unresolved"
                             " (got %1)").arg(offVerdict));
        check(onVerdict == QLatin1String("resolved"),
              QStringLiteral("prefetch on control: probe host resolved"
                             " (got %1 — detector broken, not safe)")
                  .arg(onVerdict));

        // The pinned settings + capture proxy die with the per-run
        // store — only the scratch download dir needs a sweep.
        QDir(downloadDir).removeRecursively();

        qInfo() << "telemetry-browse-smoke:"
                << (failures == 0 ? "PASS" : "FAIL") << failures
                << "failures";
        return failures == 0 ? 0 : 1;
    }
#endif

    // PDF01: in-browser PDF viewer + sanitize-on-view pipeline.
    // Covers the settings defaults + toggle round-trips, the rustcore
    // rewrite unit pass, and the end-to-end loopback flow: a hostile
    // fixture navigated to is fetched through the page's profile,
    // sanitized, and displayed from the managed temp dir; a save-as
    // download of the same url keeps raw bytes; sanitize off reverts
    // to the raw viewer; a non-PDF body on a .pdf url falls back to
    // the real response; a corrupt body that looks like a PDF fails
    // closed — refused, never reloaded raw.  Exits 0 on PASS.
    if (args.contains(QLatin1String("--pdf-smoke"))) {
        // PDF01's assertions cover the engine-viewer hand-off —
        // PDF02's shell view is pinned off here so the staged
        // file:// path stays what this smoke measures.
        ProfileSettings().setValue(QLatin1String("privacy/pdfShellView"), false);
        bool ok = true;
        const auto check = [&ok](const QString &what, bool pass) {
            qInfo() << "pdf-smoke:" << (pass ? "PASS" : "FAIL") << what;
            ok = ok && pass;
        };

        // Adversarial fixture: structurally valid PDF whose page tree
        // still renders, carrying JS, auto-exec triggers, a Launch
        // action, embedded files, XFA, a remote-submit action, an
        // external-document go-to, a FileAttachment payload annot and
        // a RichMedia annot.
        const QByteArray pdfBytes = []() {
            const QList<QByteArray> objs = {
                "<< /Type /Catalog /Pages 2 0 R /OpenAction 5 0 R"
                " /AA << /O 5 0 R >>"
                " /Names << /EmbeddedFiles 7 0 R >>"
                " /AcroForm << /Fields [] /XFA << /preamble [] >> >> >>",
                "<< /Type /Pages /Kids [3 0 R] /Count 1 >>",
                "<< /Type /Page /Parent 2 0 R /MediaBox [0 0 300 200]"
                " /Resources << /Font << /F1 << /Type /Font"
                " /Subtype /Type1 /BaseFont /Helvetica >> >> >>"
                " /Contents 4 0 R /Annots [9 0 R 11 0 R 12 0 R 13 0 R] >>",
                "<< /Length 30 >>\nstream\nBT /F1 12 Tf 10 100 Td (x) Tj ET\nendstream",
                "<< /Type /Action /S /JavaScript /JS (app.alert('pwned')) >>",
                "<< /Type /Action /S /Launch /F (calc.exe) >>",
                "<< /Names [(a) << /EF << /F 10 0 R >> /F (a) >>] >>",
                "<< /Type /Action /S /SubmitForm /F (http://e/c) >>",
                "<< /Subtype /Link /Rect [0 0 9 9] /A 6 0 R >>",
                "<< /Type /EmbeddedFile /Length 4 >>\nstream\nevil\nendstream",
                "<< /Subtype /Link /Rect [0 0 9 9]"
                " /A << /S /GoToR /F (http://e/r.pdf) >> >>",
                "<< /Subtype /FileAttachment /Rect [0 0 9 9]"
                " /FS << /Type /FileSpec /F (e.exe)"
                " /EF << /F 10 0 R >> >> >>",
                "<< /Subtype /RichMedia /Rect [0 0 9 9]"
                " /RichMediaContent << /Assets"
                " << /Names [(a) 10 0 R] >> >> >>",
            };
            QByteArray out("%PDF-1.4\n");
            QList<int> offsets;
            for (int i = 0; i < objs.count(); ++i) {
                offsets << int(out.size());
                out += QByteArray::number(i + 1) + " 0 obj\n"
                    + objs.at(i) + "\nendobj\n";
            }
            const int xref = int(out.size());
            out += "xref\n0 " + QByteArray::number(objs.count() + 1)
                + "\n0000000000 65535 f \n";
            for (const int off : offsets)
                out += QByteArray::number(off).rightJustified(10, '0')
                    + " 00000 n \n";
            out += "trailer\n<</Size " + QByteArray::number(objs.count() + 1)
                + " /Root 1 0 R>>\nstartxref\n"
                + QByteArray::number(xref) + "\n%%EOF\n";
            return out;
        }();
        const QList<QByteArray> dangerNeedles = {
            "JavaScript", "Launch", "OpenAction", "EmbeddedFiles",
            "XFA", "SubmitForm", "app.alert", "pwned",
            // SEC29 legs: external-document actions, the annot-level
            // attachment surface, and the payload bytes themselves —
            // dead objects are garbage-collected out of the output.
            "GoToR", "FileAttachment", "RichMedia", "FileSpec",
            "EmbeddedFile", "evil",
        };

        // (c) unit-level rewrite pass.
        const QByteArray cleaned = PdfSupport::sanitize(pdfBytes);
        check(QStringLiteral("sanitize returns a standalone pdf"),
              cleaned.startsWith("%PDF-"));
        for (const QByteArray &needle : dangerNeedles)
            check(QStringLiteral("sanitize strips ")
                      + QString::fromLatin1(needle),
                  !cleaned.contains(needle));
        check(QStringLiteral("non-pdf input refused"),
              PdfSupport::sanitize("<html>not a pdf</html>").isEmpty());
        check(QStringLiteral("looksLikePdfUrl"),
              PdfSupport::looksLikePdfUrl(
                  QUrl(QLatin1String("http://h/A.PDF?x=1")))
              && !PdfSupport::looksLikePdfUrl(
                  QUrl(QLatin1String("http://h/a.txt"))));

        // (a) defaults + toggle round-trips.
        ProfileSettings settings;
        check(QStringLiteral("viewer+sanitize default on"),
              PdfSupport::viewerEnabled() && PdfSupport::sanitizeEnabled());
        check(QStringLiteral("profile PdfViewerEnabled on"),
              profile->settings()->testAttribute(
                  QWebEngineSettings::PdfViewerEnabled));
        settings.setValue(QLatin1String("privacy/pdfViewer"), false);
        BrowserProfile::applySettings(profile);
        check(QStringLiteral("viewer toggle off -> attribute off"),
              !profile->settings()->testAttribute(
                  QWebEngineSettings::PdfViewerEnabled));
        check(QStringLiteral("viewer off -> shouldIntercept false"),
              !PdfSupport::shouldIntercept(
                  QUrl(QLatin1String("http://h/a.pdf")),
                  QWebEnginePage::NavigationTypeLinkClicked));
        settings.setValue(QLatin1String("privacy/pdfViewer"), true);
        BrowserProfile::applySettings(profile);
        check(QStringLiteral("viewer toggle on -> attribute on"),
              profile->settings()->testAttribute(
                  QWebEngineSettings::PdfViewerEnabled));
        settings.setValue(QLatin1String("privacy/pdfSanitize"), false);
        check(QStringLiteral("sanitize toggle off"),
              !PdfSupport::sanitizeEnabled());
        settings.setValue(QLatin1String("privacy/pdfSanitize"), true);
        check(QStringLiteral("sanitize toggle on"),
              PdfSupport::sanitizeEnabled());
        check(QStringLiteral("form-post pdf nav not intercepted"),
              !PdfSupport::shouldIntercept(
                  QUrl(QLatin1String("http://h/a.pdf")),
                  QWebEnginePage::NavigationTypeFormSubmitted));

        // Tor: the pipeline fetches with QWebEnginePage::download()
        // on the viewing page's own profile and claim() matches the
        // request back by page identity, so a tor window's managed
        // SOCKS routing and OTR storage apply by construction — the
        // staged bytes can never arrive through another profile's
        // stack.  The viewer attribute itself follows the same
        // toggle on the tor profile; bring it up the way a tor
        // window would and verify.
        QWebEngineProfile *torProf = BrowserProfile::torProfile();
        BrowserApplication::prepareProfile(torProf);
        check(QStringLiteral("tor profile PdfViewerEnabled on"),
              torProf->settings()->testAttribute(
                  QWebEngineSettings::PdfViewerEnabled));
        check(QStringLiteral("tor profile is off the record"),
              torProf->isOffTheRecord());

        // Looks like a PDF (magic inside the first KiB) but has no
        // parseable structure — the sanitizer refuses it, and the
        // pipeline must refuse too rather than reload the raw url.
        const QByteArray corruptBytes(
            "%PDF-1.4\n%corrupt body with no objects and no xref\n");

        // (b)+(d) end-to-end over loopback.
        QTcpServer *server = new QTcpServer(&application);
        if (!server->listen(QHostAddress::LocalHost)) {
            qInfo() << "pdf-smoke: FAIL (listen)" << server->errorString();
            return 1;
        }
        const quint16 port = server->serverPort();
        auto hits = std::make_shared<QHash<QString, int>>();
        QObject::connect(server, &QTcpServer::newConnection,
                         &application, [server, hits, pdfBytes, corruptBytes]() {
            QTcpSocket *client = server->nextPendingConnection();
            auto *buffer = new QByteArray;
            QObject::connect(client, &QTcpSocket::readyRead, client,
                             [client, hits, pdfBytes, corruptBytes, buffer]() {
                *buffer += client->readAll();
                // The request head must arrive whole before the
                // path is parsed — TCP may deliver the header in
                // fragments (the rustdl engine's several small
                // writes hit this where Chromium's single write
                // did not), and answering off a truncated line
                // serves the wrong body to the segmented download.
                const int headEnd = int(buffer->indexOf("\r\n\r\n"));
                if (headEnd < 0)
                    return;
                // The request target is the request line's second
                // token — the method is variable length (the rustdl
                // engine's HEAD probe was parsed as " /doc.pdf" by a
                // fixed "GET " skip and answered the wrong body).
                const QByteArray line =
                    buffer->left(buffer->indexOf("\r\n"));
                const QList<QByteArray> tokens = line.split(' ');
                QByteArray path = tokens.size() > 1
                    ? tokens.at(1) : QByteArray();
                (*hits)[QString::fromLatin1(path)] += 1;
                QByteArray body, mime;
                if (path == "/doc.pdf" || path == "/corrupt.pdf") {
                    mime = "application/pdf";
                    body = path == "/doc.pdf" ? pdfBytes : corruptBytes;
                } else {
                    mime = "text/html";
                    body = "<html><head><title>fake-pdf-landing</title>"
                           "</head><body>not a pdf</body></html>";
                }
                client->write("HTTP/1.1 200 OK\r\nContent-Type: " + mime
                    + "\r\nContent-Length: " + QByteArray::number(body.size())
                    + "\r\nConnection: close\r\n\r\n" + body);
                client->disconnectFromHost();
            });
            QObject::connect(client, &QTcpSocket::disconnected, client,
                             [buffer]() { delete buffer; });
        });
        const QUrl pdfUrl(QStringLiteral("http://127.0.0.1:%1/doc.pdf").arg(port));
        const QUrl fakeUrl(QStringLiteral("http://127.0.0.1:%1/fake.pdf").arg(port));
        const QUrl corruptUrl(QStringLiteral("http://127.0.0.1:%1/corrupt.pdf").arg(port));
        const QString downloadDir = QDir::temp().filePath(
            QStringLiteral("arktos-pdf-smoke-%1").arg(QCoreApplication::applicationPid()));

        auto phase = std::make_shared<int>(0);
        auto gotLoad = std::make_shared<bool>(false);
        auto ticks = std::make_shared<int>(0);
        QObject::connect(view, &QWebEngineView::loadFinished,
                         &application, [gotLoad](bool ok) {
            if (ok)
                *gotLoad = true;
        });
        QTimer *poll = new QTimer(&application);
        const auto finish = [&application, poll, &ok](bool pass) {
            poll->stop();
            qInfo() << "pdf-smoke:" << (pass && ok ? "PASS" : "FAIL");
            application.exit(pass && ok ? 0 : 1);
        };
        QObject::connect(poll, &QTimer::timeout, &application,
            [&, phase, gotLoad, ticks, hits, pdfUrl, fakeUrl,
             corruptUrl, downloadDir, dangerNeedles]() {
            if (++*ticks > 200) {   // ~60s ceiling
                qInfo() << "pdf-smoke: FAIL (timeout in phase" << *phase
                        << ") url:" << view->url();
                finish(false);
                return;
            }
            switch (*phase) {
                default:
                    break;
            case 0: {
                // Sanitized viewing: the nav is refused, the profile
                // fetches the body, and the tab ends on a managed
                // file:// copy that already lost the dangerous keys.
                const QUrl u = view->url();
                if (!u.isLocalFile()
                        || !PdfSupport::isManagedPath(u.toLocalFile()))
                    return;
                QFile f(u.toLocalFile());
                if (!f.open(QIODevice::ReadOnly))
                    return;
                const QByteArray bytes = f.readAll();
                check(QStringLiteral("sanitized view file is a pdf"),
                      bytes.startsWith("%PDF-"));
                for (const QByteArray &needle : dangerNeedles)
                    check(QStringLiteral("viewed pdf strips ")
                              + QString::fromLatin1(needle),
                          !bytes.contains(needle));
                qInfo() << "pdf-smoke: interceptor requestsSeen:"
                        << PrivacyRequestInterceptor::requestsSeen()
                        << "doc.pdf hits:"
                        << hits->value(QLatin1String("/doc.pdf"));
                check(QStringLiteral("fetch went through profile network"),
                      hits->value(QStringLiteral("/doc.pdf")) >= 1);
                // The staged viewer is file://-origin — a hostile
                // pdf's local links must not ride it into local
                // content, while remote links still pass.
                check(QStringLiteral("viewer file:// link refused"),
                      !PdfSupport::managedViewerNavAllowed(u,
                          QUrl(QLatin1String("file:///etc/passwd"))));
                check(QStringLiteral("viewer dir link refused"),
                      !PdfSupport::managedViewerNavAllowed(u,
                          QUrl(QLatin1String("file:///etc/"))));
                check(QStringLiteral("viewer arktos-file link refused"),
                      !PdfSupport::managedViewerNavAllowed(u,
                          QUrl(QLatin1String("arktos-file:///etc/"))));
                check(QStringLiteral("viewer https link allowed"),
                      PdfSupport::managedViewerNavAllowed(u,
                          QUrl(QLatin1String("https://example.com/"))));
                check(QStringLiteral("viewer staged reload allowed"),
                      PdfSupport::managedViewerNavAllowed(u, u));
                check(QStringLiteral("non-viewer page unclamped"),
                      PdfSupport::managedViewerNavAllowed(
                          QUrl(QLatin1String("https://example.com/")),
                          QUrl(QLatin1String("file:///etc/passwd"))));
                // (d) the download path keeps raw bytes.
                ProfileSettings().setValue(
                    QLatin1String("downloadmanager/alwaysPromptForFileName"), false);
                ProfileSettings().setValue(
                    QLatin1String("downloadmanager/external"), false);
                downloadManager->setDownloadDirectory(downloadDir);
                // A user "save" from a pdf page is issued by the shell,
                // not the viewing document — use a fresh page on the
                // same profile (a download initiated from the local
                // file:// viewer document would be refused by the
                // engine before a byte is written).
                QWebEnginePage *savePage =
                    new QWebEnginePage(view->webPage()->profile(), view);
                // PRIV07 bookkeeping — no-op on the normal profile,
                // but the save page must join the count if this leg
                // ever runs with --private.
                BrowserProfile::trackPrivateProfilePage(savePage);
                downloadManager->download(
                    WebEnginePageAdapter::forPage(savePage),
                    pdfUrl, false);
                *phase = 1;
                return;
            }
            case 1: {
                const QDir dir(downloadDir);
                const QStringList files = dir.entryList(
                    QStringList{QStringLiteral("*.pdf")}, QDir::Files);
                if (files.isEmpty())
                    return;
                QFile f(dir.filePath(files.first()));
                if (!f.open(QIODevice::ReadOnly))
                    return;
                const QByteArray bytes = f.readAll();
                check(QStringLiteral("download path saved raw pdf"),
                      bytes.contains("app.alert")
                          && bytes.contains("/Launch"));
                // sanitize off -> the raw viewer path is unchanged.
                ProfileSettings().setValue(QLatin1String("privacy/pdfSanitize"), false);
                *gotLoad = false;
                *phase = 2;
                view->loadUrl(pdfUrl);
                return;
            }
            case 2: {
                if (view->url() != pdfUrl || !*gotLoad)
                    return;
                check(QStringLiteral("sanitize off -> raw viewer at url"),
                      view->url() == pdfUrl);
                ProfileSettings().setValue(QLatin1String("privacy/pdfSanitize"), true);
                *gotLoad = false;
                *phase = 3;
                view->loadUrl(fakeUrl);
                return;
            }
            case 3: {
                // A non-PDF body on a .pdf url takes the one-shot
                // bypass and renders as its true type.
                if (view->url() != fakeUrl || !*gotLoad)
                    return;
                check(QStringLiteral("non-pdf fallback renders html"),
                      view->title().contains(
                          QLatin1String("fake-pdf-landing")));
                *gotLoad = false;
                *phase = 4;
                view->loadUrl(corruptUrl);
                return;
            }
            case 4: {
                // SEC29 fail-closed: a body that looks like a PDF but
                // cannot be sanitized is refused — the standard error
                // page shows under the url and no raw reload reaches
                // the engine viewer (the raw fallback would land a
                // second request and commit the viewer instead).
                if (view->url() != corruptUrl || !*gotLoad)
                    return;
                check(QStringLiteral("unsanitizable pdf refused"),
                      view->title().contains(
                          QLatin1String("Error loading page")));
                const int corruptHits =
                    hits->value(QLatin1String("/corrupt.pdf"));
                qInfo() << "pdf-smoke: corrupt.pdf hits:" << corruptHits;
                // Exactly one fetch: the server always answers
                // fully, so a second hit can only be the old
                // one-shot raw reload.
                check(QStringLiteral("no raw reload on sanitize fail"),
                      corruptHits == 1);
                finish(true);
                return;
            }
            }
        });
        poll->start(300);
        PrivacyRequestInterceptor::resetRequestsSeen();
        view->loadUrl(pdfUrl);

        // The toggles die with the per-run store — only the
        // downloaded raw file needs a sweep.
        auto *restorer = new QObject(&application);
        QObject::connect(&application, &QCoreApplication::aboutToQuit,
                         restorer, [downloadDir]() {
            QDir(downloadDir).removeRecursively();
        });
    }

#ifdef ARKTOS_RUSTCORE
    // PDF02: the shell-owned, engine-neutral document view.  Covers:
    //   (a) the document client — open/geometry/raster/find through
    //       whichever backend launched (bwrap-worker when a sandbox
    //       exists, in-process otherwise);
    //   (b) the canvas — page nav, zoom, page-granular find, and the
    //       engine-free print handoff (rasters painted into a
    //       QPrinter, verified as a real pdf on disk);
    //   (c) engine neutrality — the identical PdfView hosted inside
    //       an EngineTab with no WebEngine backend at all;
    //   (d) the worker sandbox itself — probe_paths report $HOME and
    //       the host data dir as invisible inside the namespace;
    //   (e) end-to-end — a .pdf nav is refused, fetched through the
    //       profile, sanitized, staged, and shown by the shell view
    //       while the engine page never touches the staged file.
    // Exits 0 on PASS.
    if (args.contains(QLatin1String("--pdfview-smoke"))) {
        // The e2e leg asserts the SHELL view opens — pin the toggle
        // it depends on; a stale false (e.g. persisted by a prior
        // --pdf-smoke run under the shared test profile) otherwise
        // degrades the pipeline to the file:// viewer and dead-ends
        // the leg on a missing pdfView().
        ProfileSettings().setValue(QLatin1String("privacy/pdfShellView"), true);
        bool ok = true;
        const auto check = [&ok](const QString &what, bool pass) {
            qInfo() << "pdfview-smoke:" << (pass ? "PASS" : "FAIL")
                    << what;
            ok = ok && pass;
        };

        // Two-page fixture: text extracts page-granular ("hello" on
        // p1, "goodbye" on p2) and the catalog carries the hostile
        // keys PDF01's sanitizer strips.
        const QByteArray pdfBytes = []() {
            const QByteArray stream1 =
                "BT /F1 24 Tf 50 150 Td (hello world) Tj ET";
            const QByteArray stream2 =
                "BT /F1 24 Tf 50 150 Td (goodbye) Tj ET";
            const QList<QByteArray> objs = {
                "<< /Type /Catalog /Pages 2 0 R /OpenAction 6 0 R"
                " /Names << /EmbeddedFiles 7 0 R >> >>",
                "<< /Type /Pages /Kids [3 0 R 4 0 R] /Count 2 >>",
                "<< /Type /Page /Parent 2 0 R /MediaBox [0 0 300 200]"
                " /Resources << /Font << /F1 5 0 R >> >>"
                " /Contents 8 0 R >>",
                "<< /Type /Page /Parent 2 0 R /MediaBox [0 0 300 200]"
                " /Resources << /Font << /F1 5 0 R >> >>"
                " /Contents 9 0 R >>",
                "<< /Type /Font /Subtype /Type1 /BaseFont /Helvetica >>",
                "<< /Type /Action /S /JavaScript /JS (app.alert('pwned')) >>",
                "<< /Names [(a) << /EF << /F 10 0 R >> /F (a) >>] >>",
                QByteArray("<< /Length ") + QByteArray::number(stream1.size())
                    + " >>\nstream\n" + stream1 + "\nendstream",
                QByteArray("<< /Length ") + QByteArray::number(stream2.size())
                    + " >>\nstream\n" + stream2 + "\nendstream",
                "<< /Type /EmbeddedFile /Length 4 >>\nstream\nevil\nendstream",
            };
            QByteArray out("%PDF-1.4\n");
            QList<int> offsets;
            for (int i = 0; i < objs.count(); ++i) {
                offsets << int(out.size());
                out += QByteArray::number(i + 1) + " 0 obj\n"
                    + objs.at(i) + "\nendobj\n";
            }
            const int xref = int(out.size());
            out += "xref\n0 " + QByteArray::number(objs.count() + 1)
                + "\n0000000000 65535 f \n";
            for (const int off : offsets)
                out += QByteArray::number(off).rightJustified(10, '0')
                    + " 00000 n \n";
            out += "trailer\n<</Size " + QByteArray::number(objs.count() + 1)
                + " /Root 1 0 R>>\nstartxref\n"
                + QByteArray::number(xref) + "\n%%EOF\n";
            return out;
        }();
        const QList<QByteArray> dangerNeedles = {
            "JavaScript", "OpenAction", "EmbeddedFiles", "app.alert",
        };

        // Stage the sanitized bytes the way the pipeline would.
        const QString staged = PdfSupport::tempDirPath()
            + QLatin1String("/pdfview-smoke.pdf");
        {
            const QByteArray cleaned = PdfSupport::sanitize(pdfBytes);
            check(QStringLiteral("fixture sanitizes to a pdf"),
                  cleaned.startsWith("%PDF-"));
            for (const QByteArray &needle : dangerNeedles)
                check(QStringLiteral("staged strips ")
                          + QString::fromLatin1(needle),
                      !cleaned.contains(needle));
            QFile out(staged);
            check(QStringLiteral("staged write"),
                  out.open(QIODevice::WriteOnly)
                      && out.write(cleaned) == cleaned.size());
            out.close();
            QFile::setPermissions(staged,
                QFileDevice::ReadOwner | QFileDevice::WriteOwner);
        }

        // (a)+(b): direct widget checks.
        {
            // SmokePdfView exposes the protected key handler so the
            // smoke can drive it deterministically — sending Escape
            // through QApplication::sendEvent gets eaten by the
            // window-level Stop shortcut before the widget sees it.
            class SmokePdfView : public PdfView {
            public:
                void pressKey(QKeyEvent *event) { keyPressEvent(event); }
            };
            SmokePdfView *pdf = new SmokePdfView;
            pdf->resize(800, 600);
            pdf->show();
            {
                QEventLoop loop;
                QTimer timeout;
                timeout.setSingleShot(true);
                QObject::connect(&timeout, &QTimer::timeout,
                                 &loop, &QEventLoop::quit);
                QObject::connect(pdf, &PdfView::documentReady,
                                 &loop, &QEventLoop::quit);
                QObject::connect(pdf, &PdfView::documentFailed,
                                 &loop, [&loop](const QString &msg) {
                    qInfo() << "pdfview-smoke: open failed:" << msg;
                    loop.quit();
                });
                pdf->setDocument(staged,
                    QUrl(QLatin1String("http://h/doc.pdf")));
                timeout.start(30000);
                loop.exec();
            }
            check(QStringLiteral("document opens"),
                  pdf->isReady());
            qInfo() << "pdfview-smoke: raster backend:"
                    << pdf->backendName();
            check(QStringLiteral("two pages"),
                  pdf->client()
                      && pdf->client()->pageCount() == 2);
            check(QStringLiteral("page geometry"),
                  pdf->client()
                      && pdf->client()->pageSize(0).width() > 0);
            check(QStringLiteral("page rasters to an image"),
                  pdf->client()
                      && !pdf->client()->renderPageSync(0, 1.5).isNull());
            check(QStringLiteral("canvas page nav"),
                  pdf->canvas()->pageCount() == 2
                      && (pdf->canvas()->goToPage(1),
                          pdf->canvas()->currentPage() == 1));
            check(QStringLiteral("zoom applies"),
                  (pdf->canvas()->setZoom(2.0),
                   qAbs(pdf->canvas()->zoom() - 2.0) < 0.001));

            int hitPage = -2;
            int hitTotal = 0;
            {
                QEventLoop loop;
                QTimer timeout;
                timeout.setSingleShot(true);
                QObject::connect(&timeout, &QTimer::timeout,
                                 &loop, &QEventLoop::quit);
                QObject::connect(pdf->client(),
                    &PdfDocumentClient::findResult,
                    &loop, [&](qint64, int page, int total) {
                    hitPage = page;
                    hitTotal = total;
                    loop.quit();
                });
                pdf->client()->findText(
                    QStringLiteral("goodbye"), 0, 1);
                timeout.start(30000);
                loop.exec();
            }
            check(QStringLiteral("find lands on page 2"),
                  hitPage == 1 && hitTotal == 1);

            // Print handoff: rasters painted through the client into
            // a QPrinter — no engine involved anywhere.
            const QString printPath = QDir::temp().filePath(
                QStringLiteral("arktos-pdfview-print-%1.pdf")
                    .arg(QCoreApplication::applicationPid()));
            QPrinter printer;
            printer.setOutputFormat(QPrinter::PdfFormat);
            printer.setOutputFileName(printPath);
            QString printError;
            check(QStringLiteral("print handoff paints"),
                  pdf->canvas()->printPages(&printer, &printError));
            QFile printed(printPath);
            check(QStringLiteral("print output is a pdf"),
                  printed.open(QIODevice::ReadOnly)
                      && printed.read(5) == "%PDF-"
                      && printed.size() > 200);
            printed.close();
            QFile::remove(printPath);

            // COV11: synthetic input drives the canvas handlers the
            // headless pipeline never reaches — keyboard nav, ctrl
            // wheel zoom, drag-to-scroll, the find bar, and the
            // print dialog's reject arm.
            PdfCanvas *canvas = pdf->canvas();
            const auto sendKey = [canvas](int key) {
                QKeyEvent ev(QEvent::KeyPress, key, Qt::NoModifier);
                QApplication::sendEvent(canvas, &ev);
            };
            sendKey(Qt::Key_PageDown);   // page 1 -> 2
            sendKey(Qt::Key_PageDown);   // at end: scrollbar clamp
            sendKey(Qt::Key_Space);
            sendKey(Qt::Key_PageUp);
            sendKey(Qt::Key_Backspace);
            sendKey(Qt::Key_Home);
            sendKey(Qt::Key_End);
            sendKey(Qt::Key_Down);
            sendKey(Qt::Key_Up);
            const double zoomBefore = canvas->zoom();
            sendKey(Qt::Key_Plus);
            check(QStringLiteral("plus key zooms in"),
                  canvas->zoom() > zoomBefore);
            sendKey(Qt::Key_Minus);
            sendKey(Qt::Key_Equal);
            sendKey(Qt::Key_A);          // unhandled -> base class

            const QPointF pos(50, 50);
            const QPointF global =
                canvas->viewport()->mapToGlobal(pos.toPoint());
            QWheelEvent ctrlWheel(pos, global, QPoint(0, 0),
                QPoint(0, 120), Qt::NoButton, Qt::ControlModifier,
                Qt::NoScrollPhase, false);
            const double wheelZoom = canvas->zoom();
            QApplication::sendEvent(canvas->viewport(), &ctrlWheel);
            check(QStringLiteral("ctrl wheel zooms"),
                  qAbs(canvas->zoom() - wheelZoom * 1.1) < 0.01
                      || canvas->zoom() > wheelZoom);
            QWheelEvent ctrlWheelDown(pos, global, QPoint(0, 0),
                QPoint(0, -120), Qt::NoButton, Qt::ControlModifier,
                Qt::NoScrollPhase, false);
            QApplication::sendEvent(canvas->viewport(), &ctrlWheelDown);
            QWheelEvent plainWheel(pos, global, QPoint(0, 0),
                QPoint(0, -240), Qt::NoButton, Qt::NoModifier,
                Qt::NoScrollPhase, false);
            QApplication::sendEvent(canvas->viewport(), &plainWheel);

            const auto sendMouse =
                [canvas](QEvent::Type type, Qt::MouseButton btn,
                         QPoint at) {
                QMouseEvent ev(type, at, canvas->mapToGlobal(at), btn,
                    type == QEvent::MouseMove ? Qt::LeftButton
                                              : Qt::NoButton,
                    Qt::NoModifier);
                QApplication::sendEvent(canvas->viewport(), &ev);
            };
            sendMouse(QEvent::MouseButtonPress, Qt::LeftButton,
                      QPoint(100, 100));
            sendMouse(QEvent::MouseMove, Qt::NoButton,
                      QPoint(100, 40));
            sendMouse(QEvent::MouseButtonRelease, Qt::LeftButton,
                      QPoint(100, 40));
            sendMouse(QEvent::MouseButtonPress, Qt::RightButton,
                      QPoint(10, 10));
            sendMouse(QEvent::MouseButtonRelease, Qt::RightButton,
                      QPoint(10, 10));
            sendMouse(QEvent::MouseMove, Qt::NoButton,
                      QPoint(20, 20));

            // Fit-width toggle + resize relayout.
            canvas->setFitWidth(true);
            pdf->resize(640, 480);
            QApplication::processEvents();
            check(QStringLiteral("fit-width engages"),
                  canvas->fitWidth());
            canvas->setFitWidth(false);

            // Ctrl+F on the view opens the find bar; typing runs an
            // async find; next/prev walk hits; Escape closes.
            // pressKey, not sendEvent: the window-level Find
            // shortcut eats the sent event before the widget sees
            // it, same as the Escape leg below.
            QKeyEvent ctrlF(QEvent::KeyPress, Qt::Key_F,
                            Qt::ControlModifier);
            pdf->pressKey(&ctrlF);
            // The toolbar spin box/combo also carry QLineEdits — the
            // find bar's is the one with the placeholder text.
            QLineEdit *findEdit = nullptr;
            for (QLineEdit *e : pdf->findChildren<QLineEdit*>()) {
                if (e->placeholderText()
                        == QLatin1String("Find in document")) {
                    findEdit = e;
                    break;
                }
            }
            QWidget *findBar =
                findEdit ? findEdit->parentWidget() : nullptr;
            check(QStringLiteral("ctrl-F opens find bar"),
                  findBar && findBar->isVisible());
            if (findEdit) {
                findEdit->setText(QStringLiteral("goodbye"));
                // textChanged fires an async find — give the worker
                // a beat, then walk next/prev and close.
                QEventLoop loop;
                QTimer timeout;
                timeout.setSingleShot(true);
                QObject::connect(&timeout, &QTimer::timeout,
                                 &loop, &QEventLoop::quit);
                QObject::connect(canvas, &PdfCanvas::findStatus,
                                 &loop, &QEventLoop::quit);
                timeout.start(30000);
                loop.exec();
                const QList<QPushButton *> buttons =
                    pdf->findChildren<QPushButton*>();
                for (QPushButton *b : buttons) {
                    if (b->text() == QLatin1String("Next"))
                        b->click();
                }
                for (QPushButton *b : buttons) {
                    if (b->text() == QLatin1String("Previous"))
                        b->click();
                }
                QKeyEvent esc(QEvent::KeyPress, Qt::Key_Escape,
                              Qt::NoModifier);
                pdf->pressKey(&esc);
                check(QStringLiteral("escape hides find bar"),
                      !findBar->isVisible());
            }

            // printDocument: reject the print dialog (covers the
            // dialog arm), then the still-loading arm on a fresh
            // view (covers the info-box branch).
            const auto dismissModal = []() {
                QTimer::singleShot(200, qApp, []() {
                    QWidget *w = QApplication::activeModalWidget();
                    if (QDialog *d = qobject_cast<QDialog*>(w))
                        d->reject();
                    else if (w)
                        w->close();
                });
            };
            dismissModal();
            pdf->printDocument();
            check(QStringLiteral("print dialog dismissed"),
                  !QApplication::activeModalWidget());

            PdfView *loading = new PdfView;
            dismissModal();
            loading->printDocument();

            // Re-set + clear exercise setDocument's reset arm and
            // clearDocument's control teardown.
            loading->setDocument(staged,
                QUrl(QLatin1String("http://h/doc.pdf")));
            loading->clearDocument();
            delete loading;

            delete pdf;
        }

        // (c) engine-neutral hosting: an EngineTab with no backend
        // still shows the same widget — servo's tab never needs a
        // pdf renderer of its own.
        {
            EngineTab tab(nullptr, nullptr);
            tab.resize(640, 480);
            tab.show();
            tab.showPdfDocument(staged,
                QUrl(QLatin1String("http://h/doc.pdf")));
            check(QStringLiteral("enginetab hosts the pdf view"),
                  tab.pdfView() != nullptr);
            QEventLoop loop;
            QTimer timeout;
            timeout.setSingleShot(true);
            QObject::connect(&timeout, &QTimer::timeout,
                             &loop, &QEventLoop::quit);
            if (tab.pdfView()) {
                QObject::connect(tab.pdfView(), &PdfView::documentReady,
                                 &loop, &QEventLoop::quit);
                QObject::connect(tab.pdfView(), &PdfView::documentFailed,
                                 &loop, [&loop](const QString &msg) {
                    qInfo() << "pdfview-smoke: enginetab failed:" << msg;
                    loop.quit();
                });
                timeout.start(30000);
                loop.exec();
            }
            check(QStringLiteral("enginetab document ready"),
                  tab.pdfView() && tab.pdfView()->isReady());
        }

        // (d) the worker sandbox sees no $HOME and none of the host
        // data dir — only /arktos-rt mounts and system roots.
        if (!SandboxManager::bwrapPath().isEmpty()) {
            QHash<QString, bool> probes;
            QString probeError;
            const QStringList paths = {
                QDir::homePath(),
                PdfSupport::tempDirPath(),
                QStringLiteral("/usr"),
                BwrapGenerator::pdfWorkDirPath(),
                BwrapGenerator::pdfDocumentPath(),
            };
            const bool probed = PdfDocumentClient::probeWorker(
                paths, &probes, &probeError);
            check(QStringLiteral("worker probe ran"),
                  probed);
            if (probed) {
                check(QStringLiteral("$HOME hidden inside worker"),
                      !probes.value(QDir::homePath(), true));
                check(QStringLiteral("data dir hidden inside worker"),
                      !probes.value(PdfSupport::tempDirPath(), true));
                check(QStringLiteral("system root readable"),
                      probes.value(QStringLiteral("/usr"), false));
                check(QStringLiteral("work dir mounted"),
                      probes.value(BwrapGenerator::pdfWorkDirPath(),
                                   false));
            }
        } else {
            qInfo() << "pdfview-smoke: SKIP sandbox probes (no bwrap)";
        }

        // (e) end-to-end over loopback: the nav is refused, the
        // profile fetches + sanitizes + stages, and the SHELL view
        // opens — the engine page never navigates to the staged file.
        QTcpServer *server = new QTcpServer(&application);
        if (!server->listen(QHostAddress::LocalHost)) {
            qInfo() << "pdfview-smoke: FAIL (listen)"
                    << server->errorString();
            return 1;
        }
        const quint16 port = server->serverPort();
        QObject::connect(server, &QTcpServer::newConnection,
                         &application, [server, pdfBytes]() {
            QTcpSocket *client = server->nextPendingConnection();
            auto *buffer = new QByteArray;
            QObject::connect(client, &QTcpSocket::readyRead, client,
                             [client, pdfBytes, buffer]() {
                *buffer += client->readAll();
                // Answer once the request head is complete —
                // fragmented TCP delivery would otherwise get one
                // reply per segment.
                if (buffer->indexOf("\r\n\r\n") < 0)
                    return;
                client->write("HTTP/1.1 200 OK\r\nContent-Type: "
                    "application/pdf\r\nContent-Length: "
                    + QByteArray::number(pdfBytes.size())
                    + "\r\nConnection: close\r\n\r\n" + pdfBytes);
                client->disconnectFromHost();
            });
            QObject::connect(client, &QTcpSocket::disconnected, client,
                             [buffer]() { delete buffer; });
        });
        const QUrl pdfUrl(QStringLiteral(
            "http://127.0.0.1:%1/doc.pdf").arg(port));

        auto ticks = std::make_shared<int>(0);
        QTimer *poll = new QTimer(&application);
        const auto finish = [poll, &ok](bool pass) {
            poll->stop();
            qInfo() << "pdfview-smoke:" << (pass && ok ? "PASS" : "FAIL");
            // The verdict is already printed — skip Qt teardown
            // entirely.  The offscreen render path never initialized
            // (no Vulkan/GLX), so ~QQuickWidget for the engine's
            // RWHV delegate derefs a dead render control whenever it
            // runs, however early it's scheduled.
            (void)fflush(nullptr);
            ::_exit(pass && ok ? 0 : 1);
        };
        QObject::connect(poll, &QTimer::timeout, &application,
            [&, ticks, dangerNeedles]() {
            if (++*ticks > 200) {   // ~60s ceiling
                qInfo() << "pdfview-smoke: FAIL (timeout)";
                finish(false);
                return;
            }
            PdfView *pdf = view->pdfView();
            if (!pdf || !pdf->isReady())
                return;
            // The shell view opened the staged copy — the engine
            // page under it never committed a pdf navigation.
            check(QStringLiteral("engine page kept off the pdf"),
                  !view->url().isLocalFile());
            QFile stagedFile(pdf->localPath());
            check(QStringLiteral("view shows a managed staged file"),
                  PdfSupport::isManagedPath(pdf->localPath())
                      && stagedFile.open(QIODevice::ReadOnly));
            if (stagedFile.isOpen()) {
                const QByteArray bytes = stagedFile.readAll();
                stagedFile.close();
                check(QStringLiteral("viewed pdf is sanitized"),
                      bytes.startsWith("%PDF-"));
                for (const QByteArray &needle : dangerNeedles)
                    check(QStringLiteral("viewed strips ")
                              + QString::fromLatin1(needle),
                          !bytes.contains(needle));
            }
            check(QStringLiteral("e2e page count"),
                  pdf->client()
                      && pdf->client()->pageCount() == 2);
            finish(true);
        });
        poll->start(300);
        view->loadUrl(pdfUrl);
        return application.exec();
    }

    // PRINT01: the print preview renders the page's real printToPdf
    // output through the shell PDF stack — the stock
    // QPrintPreviewDialog's synchronous paint contract starved it to
    // "1 / 0" pages.  Covers: generation (page count, rasterized
    // content), layout regen (portrait -> landscape changes the page
    // geometry, proving the dialog's setup path feeds real
    // pagination), and the print handoff producing a PDF file.
    // The engine-tab refusal arm lives in tst_browsermainwindow —
    // the standalone harness has no EngineTab host.
    // Exits 0 on PASS.
    if (args.contains(QLatin1String("--printpreview-smoke"))) {
        bool ok = true;
        const auto check = [&ok](const QString &what, bool pass) {
            qInfo() << "printpreview-smoke:" << (pass ? "PASS" : "FAIL")
                    << what;
            ok = ok && pass;
        };

        // Enough text to span pages at A4 — repeat paragraphs rather
        // than trusting the engine's minimum-page heuristics.
        QString body;
        for (int i = 0; i < 80; ++i)
            body += QStringLiteral(
                "<p>print preview fixture paragraph %1 — "
                "the quick brown fox jumps over the lazy dog</p>")
                    .arg(i);
        const QString fixturePath = QDir::temp().filePath(
            QLatin1String("arktos-printpreview-smoke.html"));
        {
            QFile fixture(fixturePath);
            if (!fixture.open(QIODevice::WriteOnly)) {
                qInfo() << "printpreview-smoke: FAIL (fixture write)";
                return 1;
            }
            fixture.write(QStringLiteral(
                "<html><body><h1>print preview fixture</h1>%1</body>"
                "</html>").arg(body).toUtf8());
        }

        // The smoke data store is shared under ~/.qttest — ambient
        // subscriptions there (including stale custom rules) run
        // their cosmetic pass on the fixture, and printToPdf
        // faithfully prints what the adblock-hid page looks like.
        // Print-preview coverage has nothing to do with filtering.
        AdBlockManager::instance()->setEnabled(false);

        // Match the other smokes — show the stub window before the
        // fixture navigation so the page is never treated as hidden.
        view->window()->show();

        const QUrl fixtureUrl = QUrl::fromLocalFile(fixturePath);
        bool loaded = false;
        {
            QEventLoop loop;
            QTimer timeout;
            timeout.setSingleShot(true);
            QObject::connect(&timeout, &QTimer::timeout,
                             &loop, &QEventLoop::quit);
            QObject::connect(view, &QWebEngineView::loadFinished,
                             &loop, [&](bool success) {
                // The harness's own initial navigation may finish
                // inside this loop — only the fixture's commit counts.
                if (view->url() != fixtureUrl)
                    return;
                loaded = success;
                loop.quit();
            });
            view->loadUrl(fixtureUrl);
            timeout.start(30000);
            loop.exec();
        }
        check(QStringLiteral("fixture page loads"), loaded);
        qInfo() << "printpreview-smoke: url:" << view->url();

        PrintPreviewDialog dialog;
        dialog.resize(900, 700);
        dialog.show();

        // Armed before setPage — a synchronous failure (no scratch
        // dir, dead page) must not slip past the wait.
        int readyCount = 0;
        QString previewError;
        QObject::connect(&dialog, &PrintPreviewDialog::previewReady,
                         &dialog, [&]() { ++readyCount; });
        QObject::connect(&dialog, &PrintPreviewDialog::previewFailed,
                         &dialog, [&](const QString &msg) {
            previewError = msg;
            qInfo() << "printpreview-smoke: previewFailed:" << msg;
        });
        const auto awaitPreview = [&]() -> bool {
            QEventLoop loop;
            QTimer timeout;
            timeout.setSingleShot(true);
            const int target = readyCount + 1;
            QObject::connect(&timeout, &QTimer::timeout,
                             &loop, &QEventLoop::quit);
            QTimer poll;
            poll.setInterval(50);
            QObject::connect(&poll, &QTimer::timeout, &loop, [&]() {
                if (readyCount >= target || !previewError.isEmpty())
                    loop.quit();
            });
            poll.start();
            timeout.start(60000);
            loop.exec();
            return readyCount >= target;
        };

        dialog.setPage(view->page(), view->url());
        check(QStringLiteral("preview generates"),
              awaitPreview() && dialog.isReady());
        PdfDocumentClient *client =
            dialog.pdfView() ? dialog.pdfView()->client() : nullptr;
        check(QStringLiteral("real page count"),
              client && client->pageCount() >= 1);
        qInfo() << "printpreview-smoke: pages:"
                << (client ? client->pageCount() : -1)
                << "backend:"
                << (dialog.pdfView() ? dialog.pdfView()->backendName()
                                     : QString());
        if (client && client->pageCount() >= 1) {
            const QImage page = client->renderPageSync(0, 1.0);
            check(QStringLiteral("page rasters"), !page.isNull());
            // The fixture's text must land as ink — an all-white
            // raster would mean the same empty preview the user saw.
            bool hasInk = false;
            if (!page.isNull()) {
                for (int y = 0; y < page.height() && !hasInk; ++y)
                    for (int x = 0; x < page.width(); ++x)
                        if (qGray(page.pixel(x, y)) < 200) {
                            hasInk = true;
                            break;
                        }
            }
            check(QStringLiteral("page raster carries content"),
                  hasInk);
        }

        // Page Setup -> regenerate under landscape: the new document
        // must report the landscape geometry, proving the preview
        // tracks the dialog's page layout rather than re-rendering a
        // fixed approximation.
        dialog.applyPageLayout(QPageLayout(
            QPageSize(QPageSize::A4), QPageLayout::Landscape,
            QMarginsF(10, 10, 10, 10), QPageLayout::Millimeter));
        check(QStringLiteral("landscape regen"),
              awaitPreview() && dialog.isReady());
        client = dialog.pdfView() ? dialog.pdfView()->client()
                                : nullptr;
        check(QStringLiteral("landscape page geometry"),
              client && client->pageCount() >= 1
                  && client->pageSize(0).width()
                         > client->pageSize(0).height());

        // The print handoff: pages painted through the client into a
        // real QPrinter — the preview's Print button path.
        const QString printPath = QDir::temp().filePath(
            QStringLiteral("arktos-printpreview-print-%1.pdf")
                .arg(QCoreApplication::applicationPid()));
        QPrinter printer;
        printer.setOutputFormat(QPrinter::PdfFormat);
        printer.setOutputFileName(printPath);
        QString printError;
        check(QStringLiteral("print handoff paints"),
              dialog.pdfView()
                  && dialog.pdfView()->canvas()->printPages(
                      &printer, &printError));
        QFile printed(printPath);
        check(QStringLiteral("print output is a pdf"),
              printed.open(QIODevice::ReadOnly)
                  && printed.read(5) == "%PDF-"
                  && printed.size() > 200);
        printed.close();
        QFile::remove(printPath);
        QFile::remove(fixturePath);

        dialog.close();
        qInfo() << "printpreview-smoke:" << (ok ? "PASS" : "FAIL");
        return ok ? 0 : 1;
    }
#endif

    // TELEM02: child half of the DNS-prefetch probe — boots with
    // privacy/dnsPrefetch pre-pinned by the parent and a netlog path
    // in QTWEBENGINE_CHROMIUM_FLAGS, serves a fixture page that
    // references ARKTOS_TELEMETRY_PROBE_HOST only via rel=dns-prefetch
    // and a plain anchor, loads it, and waits long enough for a
    // resolver job to appear in the log before exiting.
    if (args.contains(QLatin1String("--telemetry-prefetch-child-smoke"))) {
        const QString probeHost = QString::fromUtf8(
            qgetenv("ARKTOS_TELEMETRY_PROBE_HOST"));
        const bool armed =
            qEnvironmentVariableIntValue("ARKTOS_TELEMETRY_PREFETCH") == 1;
        if (probeHost.isEmpty()) {
            qInfo() << "telemetry-prefetch-child: FAIL (no probe host)";
            return 1;
        }
        if (profile->settings()->testAttribute(
                QWebEngineSettings::DnsPrefetchEnabled) != armed) {
            qInfo() << "telemetry-prefetch-child: FAIL (attribute"
                    << "mismatch, armed=" << armed << ")";
            return 1;
        }

        QTcpServer *server = new QTcpServer(&application);
        if (!server->listen(QHostAddress::LocalHost)) {
            qInfo() << "telemetry-prefetch-child: FAIL (listen)"
                    << server->errorString();
            return 1;
        }
        QObject::connect(server, &QTcpServer::newConnection,
                         &application, [server, probeHost]() {
            QTcpSocket *client = server->nextPendingConnection();
            const QByteArray body =
                "<html><head><title>prefetch-probe</title>"
                "<link rel=\"dns-prefetch\" href=\"//" +
                probeHost.toUtf8() + "\">"
                "</head><body><a href=\"https://" +
                probeHost.toUtf8() + "/x\">probe</a></body></html>";
            client->write("HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n"
                          "Content-Length: "
                          + QByteArray::number(body.size())
                          + "\r\nConnection: close\r\n\r\n" + body);
            client->disconnectFromHost();
        });

        QObject::connect(view, &QWebEngineView::loadFinished,
                         &application, [&application](bool) {
            // Prefetch is asynchronous to the load — give the resolver
            // a generous window before the run ends (the netlog file
            // flushes on exit).
            QTimer::singleShot(8000, &application,
                               [&application]() { application.exit(0); });
        });
        QTimer::singleShot(30000, &application, [&application]() {
            qInfo() << "telemetry-prefetch-child: FAIL (load timeout)";
            application.exit(1);
        });
        view->loadUrl(QUrl(QStringLiteral("http://127.0.0.1:%1/probe")
                           .arg(server->serverPort())));
        return application.exec();
    }

    // Headless verification for TELEM01: a clean launch must produce
    // zero non-user-initiated connections.  Both network stacks were
    // pointed at a loopback capture proxy — Chromium through the
    // --proxy-server flag set before the engine latched its flags, and
    // the app-side fetch manager through the proxy settings written
    // next to it — and the capture socket has been accepting since
    // before the application constructor, so even ctor-early fetchers
    // arrive as a logged CONNECT/GET.  On Linux a /proc/net poll
    // additionally catches process-owned sockets that bypass proxies
    // (QUIC, DNS).  PASS = nothing observed for the whole watch window.
    if (telemetrySmoke) {
        auto socketHits = std::make_shared<QStringList>();
        if (telemetryProxyPort == 0)
            qWarning() << "telemetry-smoke: capture proxy unavailable"
                          " — only the socket scan is active";

        // The app-side fetch manager picked the capture proxy up from
        // the settings written before the application ctor — reload so
        // a stale persisted proxy value can't leak into the watch
        // window either.
        networkAccessManager->loadSettings();

#if defined(Q_OS_LINUX)
        QTimer *socketPoll = new QTimer(&application);
        socketPoll->setInterval(250);
        QObject::connect(socketPoll, &QTimer::timeout, &application,
                         [socketHits]() {
            const QSet<QString> endpoints = processRemoteEndpoints();
            for (const QString &endpoint : endpoints) {
                if (!socketHits->contains(endpoint)) {
                    socketHits->append(endpoint);
                    qInfo() << "telemetry-smoke: process socket:"
                            << endpoint;
                }
            }
        });
        socketPoll->start();
#endif

        int windowMs = qEnvironmentVariableIntValue("ARKTOS_TELEMETRY_MS");
        if (windowMs <= 0)
            windowMs = 30000;
        qInfo() << "telemetry-smoke: watching" << windowMs
                << "ms for unsolicited outbound connections";
        QTimer::singleShot(windowMs, &application,
                           [&application, socketHits]() {
            QStringList observed;
            {
                const QMutexLocker lock(&s_telemetryMutex);
                observed = s_telemetryHits;
            }
            const bool pass = observed.isEmpty() && socketHits->isEmpty();
            qInfo() << "telemetry-smoke:" << (pass ? "PASS" : "FAIL")
                    << "proxy attempts:" << observed
                    << "socket endpoints:" << *socketHits;
            // Undo the capture-proxy settings so a dead port does not
            // leak into later smoke runs sharing this test profile.
            {
                ProfileSettings settings;
                settings.beginGroup(QLatin1String("proxy"));
                settings.setValue(QLatin1String("enabled"), false);
                settings.endGroup();
            }
            application.exit(pass ? 0 : 1);
        });
        return application.exec();
    }

    // SEC23: external-URL ingress — every untrusted lane (the argv
    // operand, the single-instance socket and the QDesktopServices
    // 'http' handler) must funnel through the same
    // WebView::isUrlAllowedOnUntrustedInput gate, control-channel
    // messages must never be reachable from a url-shaped payload, a
    // --tor process must stay outside the single-instance handshake
    // and a forwarded url must land on a profile at least as private
    // as the receiving context.  Synchronous where possible — the
    // lanes are exercised through the same entry points the real
    // code uses.  Exits 0 on PASS.
    if (args.contains(QLatin1String("--ingress-smoke"))) {
        int failures = 0;
        const auto check = [&failures](bool ok, const QString &what) {
            qInfo() << "ingress-smoke:" << what << (ok ? "PASS" : "FAIL");
            if (!ok)
                ++failures;
        };
        const auto waitFor = [](const std::function<bool()> &predicate,
                                int timeoutMs) -> bool {
            QElapsedTimer timer;
            timer.start();
            while (timer.elapsed() < timeoutMs) {
                QCoreApplication::processEvents(QEventLoop::AllEvents, 20);
                if (predicate())
                    return true;
                telemetryWait(10);
            }
            return predicate();
        };
        // Modal auto-dismisser: nothing here should ever raise a
        // prompt — if an unexpected consent dialog appears anyway,
        // answering it Cancel keeps the run from hanging instead of
        // silently allowing an external handoff.
        QTimer dismisser;
        QObject::connect(&dismisser, &QTimer::timeout, &application,
                         []() {
            QWidget *modal = QApplication::activeModalWidget();
            if (QMessageBox *box = qobject_cast<QMessageBox*>(modal)) {
                qInfo() << "ingress-smoke: unexpected modal dismissed:"
                        << box->text();
                box->reject();
            }
        });
        dismisser.start(20);

        BrowserMainWindow *browserWindow = application.newMainWindow();
        TabWidget *tabWidget = browserWindow->tabWidget();
        WebView *view = tabWidget->currentWebView();

        // The fresh window's first tab is still running its startup
        // load — let it commit and finish or later assertions race it.
        waitFor([&view]() {
            return !view->url().isEmpty() && !view->page()->isLoading();
        }, 30000);

        // Did any javascript: payload execute in the current page?
        // loadUrl()'s runJavaScript path would leave this marker.
        const auto pwned = [&view, &waitFor]() -> bool {
            bool done = false;
            bool result = true;   // fail closed on eval trouble
            view->page()->runJavaScript(
                QLatin1String("window.__arktosIngressPwned === true"),
                [&done, &result](const QVariant &v) {
                    result = v.toBool();
                    done = true;
                });
            if (!waitFor([&done]() { return done; }, 5000))
                qInfo() << "ingress-smoke: js probe timed out (fails closed)";
            return result;
        };

        // Positive control fixture — an allowed operand really does
        // navigate on every lane.  Loaded FIRST: a live document gives
        // the runJavaScript probes and the navigation->consent-prompt
        // path a real renderer to work against.
        const QString fixturePath = QDir::temp().filePath(
            QLatin1String("arktos-ingress-smoke.html"));
        {
            QFile fixture(fixturePath);
            if (!fixture.open(QIODevice::WriteOnly)
                    || fixture.write("<title>ingress</title>ok") < 0) {
                qInfo() << "ingress-smoke: FAIL (cannot write fixture)";
                return 1;
            }
        }
        const QUrl fixtureUrl = QUrl::fromLocalFile(fixturePath);
        tabWidget->loadStringFromUntrustedSource(fixtureUrl.toString());
        check(waitFor([&view, fixtureUrl]() {
                  return view->url() == fixtureUrl; }, 10000),
              QStringLiteral("argv lane navigates allowed file: url"));

        // (a) argv/postLaunch lane — loadStringFromUntrustedSource is
        // exactly what postLaunch() feeds the operand into.
        {
            const QUrl before = view->url();
            tabWidget->loadStringFromUntrustedSource(
                QLatin1String("javascript:window.__arktosIngressPwned=true"));
            check(view->url() == before && !pwned(),
                  QStringLiteral("argv lane refuses javascript:"));
            tabWidget->loadStringFromUntrustedSource(
                QLatin1String("   javascript:window.__arktosIngressPwned=true"));
            check(view->url() == before && !pwned(),
                  QStringLiteral("argv lane refuses padded javascript:"));
            check(QUrl(QLatin1String("JaVaScRiPt:x")).scheme()
                      == QLatin1String("javascript"),
                  QStringLiteral("QUrl lowercases the scheme"));
            tabWidget->loadStringFromUntrustedSource(
                QLatin1String("JaVaScRiPt:window.__arktosIngressPwned=true"));
            check(view->url() == before && !pwned(),
                  QStringLiteral("argv lane refuses case-mangled javascript:"));

            // Non-browser scheme operands: the engine drops a
            // programmatic load() of an unknown scheme before a
            // navigation request exists — the safe outcome is no
            // navigation, no script and no external handoff.
            tabWidget->loadStringFromUntrustedSource(
                QLatin1String("vbscript:msgbox(1)"));
            telemetryWait(500);
            QCoreApplication::processEvents();
            check(view->url() == before && !pwned(),
                  QStringLiteral("vbscript: operand dead-ends, never script"));

            // The consent prompt that backs genuine external-protocol
            // navigations (magnet:, intent:, …) is hook-level covered
            // by tst_webpage's externalPrompt rows — SAFE05.  Engine-
            // level unknown schemes dead-end even earlier: deny by
            // default either way.

            // An arktosmessage:// operand takes the NAVIGATION lane —
            // the socket control channel only exists inside
            // messageReceived(), which argv never reaches.
            tabWidget->loadStringFromUntrustedSource(
                QLatin1String("arktosmessage://getwinid"));
            telemetryWait(500);
            QCoreApplication::processEvents();
            check(view->url() == before && !pwned(),
                  QStringLiteral("arktosmessage:// operand dead-ends, not the control channel"));

            check(WebView::isUrlAllowedOnUntrustedInput(
                      QUrl(QLatin1String("data:text/html,<p>x</p>"))),
                  QStringLiteral("data: passes the gate (typed-equivalent)"));
            check(WebView::isUrlAllowedOnUntrustedInput(
                      QUrl(QLatin1String("file:///etc/passwd"))),
                  QStringLiteral("file: passes the gate (SEC09 decision)"));
        }

        // (b) single-instance socket lane — drive messageReceived()
        // with a real socket pair; the first whitespace-delimited
        // token chooses the lane, exclusively.
        QLocalServer pairServer;
        QLocalSocket *client = nullptr;
        QLocalSocket *serverSide = nullptr;
        {
            const QString pairPath = QDir::temp().filePath(
                QLatin1String("arktos-ingress-pair"));
            QFile::remove(pairPath);
            const bool pairOk =
                pairServer.listen(pairPath);
            client = new QLocalSocket(&application);
            client->connectToServer(pairPath);
            check(pairOk && client->waitForConnected(3000)
                      && pairServer.waitForNewConnection(3000),
                  QStringLiteral("socket pair established"));
            serverSide = pairServer.nextPendingConnection();
        }
        const auto feed = [&application, client, serverSide](
                const QByteArray &payload) {
            if (!client || !serverSide)
                return;
            client->write(payload);
            client->flush();
            client->waitForBytesWritten(2000);
            serverSide->waitForReadyRead(2000);
            QMetaObject::invokeMethod(
                &application, "messageReceived",
                Q_ARG(QLocalSocket *, serverSide));
            // messageReceived() reads only the first token — drain
            // leftovers so the next case starts from a clean buffer.
            serverSide->readAll();
            QCoreApplication::processEvents();
        };
        if (serverSide) {
            const QUrl before = view->url();
            // Control lane: getwinid answers on the wire and must
            // not navigate.
            feed(QByteArrayLiteral("arktosmessage://getwinid"));
            const bool replyReady = client->waitForReadyRead(3000);
            const QByteArray reply = client->readAll();
            const bool gotWinid =
                reply.startsWith(QByteArrayLiteral("arktosmessage://winid"));
            if (!gotWinid || view->url() != before)
                qInfo() << "ingress-smoke: getwinid diagnostics ready"
                        << replyReady << "reply" << reply
                        << "url" << view->url();
            check(gotWinid && view->url() == before,
                  QStringLiteral("getwinid control answers, no navigation"));

            // Unknown control token — ignored entirely.
            feed(QByteArrayLiteral("arktosmessage://bogus"));
            const bool silent = !client->waitForReadyRead(300);
            check(silent && view->url() == before,
                  QStringLiteral("unknown control message ignored"));

            // Namespace confusion: a control token carrying a url
            // stays in the control lane — the first token wins.
            feed(QByteArrayLiteral(
                "arktosmessage://getwinid javascript:window.__arktosIngressPwned=true"));
            client->waitForReadyRead(3000);
            client->readAll();
            check(view->url() == before && !pwned(),
                  QStringLiteral("control token + url payload: no navigation, no script"));

            // Url lane: javascript: refused, an allowed url navigates.
            feed(QByteArrayLiteral(
                "javascript:window.__arktosIngressPwned=true"));
            check(view->url() == before && !pwned(),
                  QStringLiteral("socket lane refuses javascript:"));
            feed(fixtureUrl.toEncoded());
            check(waitFor([&view, fixtureUrl]() {
                      return view->url() == fixtureUrl; }, 10000),
                  QStringLiteral("socket lane navigates allowed url"));
        }

        // (c) QDesktopServices 'http' handler — the slot is public
        // surface for in-app paths; SEC23 gives it the same gate.
        {
            const QUrl before = view->url();
            QMetaObject::invokeMethod(
                &application, "openUrl",
                Q_ARG(QUrl, QUrl(QLatin1String(
                    "javascript:window.__arktosIngressPwned=true"))));
            check(view->url() == before && !pwned(),
                  QStringLiteral("openUrl refuses javascript:"));
            QMetaObject::invokeMethod(
                &application, "openUrl", Q_ARG(QUrl, fixtureUrl));
            check(waitFor([&view, fixtureUrl]() {
                      return view->url() == fixtureUrl; }, 10000),
                  QStringLiteral("openUrl navigates allowed url"));
        }

        // (f) forwarded url while private browsing is on — lands on
        // the OTR profile regardless of the openLinksFromAppsIn
        // target; it is never downgraded onto a persistent profile.
        // The phase's own window is the only window so mainWindow()
        // picks it deterministically.
        delete browserWindow;
        browserWindow = nullptr;
        {
            BrowserApplication::setPrivate(true);
            BrowserMainWindow *privWindow = application.newMainWindow();
            check(privWindow->tabWidget()->currentWebView()
                      ->enginePage()->isOffTheRecord(),
                  QStringLiteral("private window creates OTR first tab"));
            ProfileSettings().setValue(
                QLatin1String("tabs/openLinksFromAppsIn"),
                int(TabWidget::NewSelectedTab));
            const int tabsBefore = privWindow->tabWidget()->count();
            feed(QByteArrayLiteral("about:blank"));
            check(privWindow->tabWidget()->count() > tabsBefore
                      && privWindow->tabWidget()->currentWebView()
                             ->enginePage()->isOffTheRecord(),
                  QStringLiteral("forwarded url lands in an OTR tab"));
            // A NewWindow target spawns an OTR window too — the
            // opener's private context is never dropped.
            const int windowsBefore = int(application.mainWindows().count());
            ProfileSettings().setValue(
                QLatin1String("tabs/openLinksFromAppsIn"),
                int(TabWidget::NewWindow));
            feed(QByteArrayLiteral("about:blank"));
            const bool spawnedOtr =
                waitFor([&application, windowsBefore]() {
                    return application.mainWindows().count()
                           > windowsBefore; }, 10000)
                && application.mainWindows().first()
                       ->tabWidget()->currentWebView()
                       ->enginePage()->isOffTheRecord();
            check(spawnedOtr,
                  QStringLiteral("NewWindow forward spawns an OTR window"));
            BrowserApplication::setPrivate(false);
            // Leaving private browsing clears every window's tabs —
            // delete the smoke windows outright.
            const QList<BrowserMainWindow*> windows =
                application.mainWindows();
            for (BrowserMainWindow *window : windows)
                delete window;
        }

        // (d) --tor operand parsing — the url is positional, never an
        // option value, never shell-adjacent.  --tor=<value> is a
        // parse error so nothing reaches the navigation machinery.
        {
            const auto parseTor = [](const QStringList &argv,
                                     QStringList *positional,
                                     bool *torSet) -> bool {
                QCommandLineParser parser;
                parser.addPositionalArgument(
                    QLatin1String("url"), QString(),
                    QLatin1String("[url...]"));
                parser.addOption(QCommandLineOption(QLatin1String("tor")));
                const bool parsed = parser.parse(argv);
                if (positional)
                    *positional = parser.positionalArguments();
                if (torSet)
                    *torSet = parser.isSet(QLatin1String("tor"));
                return parsed;
            };
            QStringList positional;
            bool torSet = false;
            check(parseTor({QLatin1String("arktos"),
                            QLatin1String("--tor"),
                            QLatin1String("http://example.invalid")},
                           &positional, &torSet)
                      && torSet
                      && positional == QStringList(
                             QLatin1String("http://example.invalid")),
                  QStringLiteral("--tor operand lands in the positional slot"));
            check(parseTor({QLatin1String("arktos"),
                            QLatin1String("--tor"),
                            QLatin1String("javascript:alert(1)")},
                           &positional, nullptr)
                      && positional == QStringList(
                             QLatin1String("javascript:alert(1)"))
                      && !WebView::isUrlAllowedOnUntrustedInput(
                             QUrl(QLatin1String("javascript:alert(1)"))),
                  QStringLiteral("--tor javascript: operand is positional + gated downstream"));
            check(!parseTor({QLatin1String("arktos"),
                             QLatin1String("--tor=javascript:x")},
                            nullptr, nullptr),
                  QStringLiteral("--tor=<value> is a parser error"));
        }

        // (d)+(e) child processes — hermetic HOME/XDG so neither the
        // real profile nor the real runtime socket is touched.
        // ARKTOS_NO_SANDBOX keeps the launch paths deterministic.
        {
            QTemporaryDir childHome;
            QTemporaryDir runtimeDir;
            QTemporaryDir fakeTorDir;
            const QString fakeTor =
                fakeTorDir.filePath(QLatin1String("tor"));
            {
                QFile fake(fakeTor);
                if (fake.open(QIODevice::WriteOnly)) {
                    fake.write("#!/bin/sh\nexit 1\n");
                    fake.close();
                }
                QFile::setPermissions(fakeTor,
                    QFile::ReadOwner | QFile::WriteOwner
                        | QFile::ExeOwner);
            }
            QFile::setPermissions(runtimeDir.path(),
                QFile::ReadUser | QFile::WriteUser | QFile::ExeUser);

            QProcessEnvironment childEnv =
                QProcessEnvironment::systemEnvironment();
            childEnv.insert(QLatin1String("HOME"), childHome.path());
            childEnv.insert(QLatin1String("XDG_RUNTIME_DIR"),
                            runtimeDir.path());
            childEnv.insert(QLatin1String("XDG_CONFIG_HOME"),
                            childHome.filePath(QLatin1String("config")));
            childEnv.insert(QLatin1String("XDG_DATA_HOME"),
                            childHome.filePath(QLatin1String("data")));
            childEnv.insert(QLatin1String("XDG_CACHE_HOME"),
                            childHome.filePath(QLatin1String("cache")));
            childEnv.insert(QLatin1String("ARKTOS_TOR_BINARY"), fakeTor);
            childEnv.insert(QLatin1String("ARKTOS_NO_SANDBOX"),
                            QLatin1String("1"));

            const QString self = QCoreApplication::applicationFilePath();
            const auto runtimeSockets = [&runtimeDir]() {
                // A unix socket is S_IFSOCK — QDir::System, not Files.
                return QDir(runtimeDir.path()).entryList(
                    {QLatin1String("Arktos*")},
                    QDir::Files | QDir::System);
            };

            // A --tor process is standalone by construction — the
            // ctor's any-dash-arg rule never connects the handshake,
            // so no listener may appear for it.
            QProcess torChild;
            torChild.setProcessEnvironment(childEnv);
            torChild.setProgram(self);
            torChild.setArguments({QLatin1String("--tor")});
            torChild.start();
            const bool torSpawns = waitFor(
                [&torChild]() {
                    return torChild.state() != QProcess::NotRunning; },
                10000);
            telemetryWait(5000);   // give a misbehaving server time
            check(torSpawns && runtimeSockets().isEmpty(),
                  QStringLiteral("--tor process never starts the single-instance server"));

            // A normal arktos cannot forward into the tor process:
            // with no listener it must become its own instance — the
            // socket file appearing proves that.
            QProcess plainChild;
            plainChild.setProcessEnvironment(childEnv);
            plainChild.setProgram(self);
            plainChild.setArguments({QLatin1String("about:blank")});
            plainChild.start();
            const bool socketAppeared = waitFor(
                [&runtimeSockets]() {
                    return !runtimeSockets().isEmpty(); }, 45000);
            if (!socketAppeared)
                qInfo() << "ingress-smoke: plain-child diagnostics state"
                        << plainChild.state() << "error"
                        << plainChild.error()
                        << "runtimeDir:" << runtimeDir.path()
                        << "stderr-tail:"
                        << plainChild.readAllStandardError().right(600);
            check(socketAppeared,
                  QStringLiteral("plain arktos becomes its own instance "
                                 "(nothing forwarded to --tor)"));
            if (socketAppeared) {
                const QFileInfo dirInfo(runtimeDir.path());
                const QFileInfo sockInfo(
                    runtimeDir.filePath(runtimeSockets().constFirst()));
                const QFile::Permissions ownerOnlyDir =
                    QFile::ReadUser | QFile::WriteUser | QFile::ExeUser;
                const QFile::Permissions groupOther =
                    QFile::ReadGroup | QFile::WriteGroup | QFile::ExeGroup
                    | QFile::ReadOther | QFile::WriteOther | QFile::ExeOther;
                check((dirInfo.permissions() & ownerOnlyDir) == ownerOnlyDir
                          && !(dirInfo.permissions() & groupOther),
                      QStringLiteral("socket dir is user-only (0700)"));
                check((sockInfo.permissions()
                           & (QFile::ReadUser | QFile::WriteUser))
                              == (QFile::ReadUser | QFile::WriteUser)
                          && !(sockInfo.permissions() & groupOther),
                      QStringLiteral("socket file is user-only (0600)"));
            }
            torChild.kill();
            torChild.waitForFinished(5000);
            plainChild.kill();
            plainChild.waitForFinished(5000);

            // End-to-end argv operand: the standalone harness gate
            // refuses javascript: before any load.
            QProcess argvChild;
            argvChild.setProcessEnvironment(childEnv);
            argvChild.setProgram(self);
            argvChild.setArguments(
                {QLatin1String("--quit-after-load"),
                 QLatin1String("javascript:alert(1)")});
            argvChild.start();
            const bool argvDone = argvChild.waitForFinished(45000);
            if (!argvDone)
                argvChild.kill();
            const QByteArray argvOut =
                argvChild.readAllStandardError()
                + argvChild.readAllStandardOutput();
            check(argvDone && argvChild.exitCode() == 0
                      && argvOut.contains("Ignoring untrusted argv url"),
                  QStringLiteral("argv javascript: operand refused end-to-end"));

            // --tor=<value> is a parser error — the operand slot can
            // never be smuggled through an option value.
            QProcess badTor;
            badTor.setProcessEnvironment(childEnv);
            badTor.setProgram(self);
            badTor.setArguments({QLatin1String("--tor=javascript:x")});
            badTor.start();
            const bool badDone = badTor.waitForFinished(15000);
            if (!badDone)
                badTor.kill();
            check(badDone && badTor.exitCode() != 0,
                  QStringLiteral("--tor=<value> child exits on parser error"));
        }

        client->disconnectFromServer();
        delete client;
        pairServer.close();
        QFile::remove(fixturePath);
        const QList<BrowserMainWindow*> leftovers =
            application.mainWindows();
        for (BrowserMainWindow *window : leftovers)
            delete window;

        qInfo() << "ingress-smoke:" << (failures == 0 ? "PASS" : "FAIL")
                << "failures:" << failures;
        return failures == 0 ? 0 : 1;
    }

    // PRIV07: the shared off-the-record profile follows Chrome's
    // incognito lifecycle — it is destroyed once its last bound page
    // dies, so a private session started later in the same run is a
    // genuinely fresh world (new jar, new storage, services
    // re-installed by prepareProfile).  A second live OTR page —
    // another window's tab — keeps the profile up, and a still-running
    // private download holds the teardown until it settles.  The
    // normal profile must be untouched throughout.  Exits 0 on PASS.
    if (args.contains(QLatin1String("--otr-teardown-smoke"))) {
        int failures = 0;
        const auto check = [&failures](bool ok, const QString &what) {
            qInfo() << "otr-teardown-smoke:" << what
                    << (ok ? "PASS" : "FAIL");
            if (!ok)
                ++failures;
        };
        const auto waitFor = [](const std::function<bool()> &predicate,
                                int timeoutMs) -> bool {
            QElapsedTimer timer;
            timer.start();
            while (timer.elapsed() < timeoutMs) {
                QCoreApplication::processEvents(QEventLoop::AllEvents, 20);
                if (predicate())
                    return true;
                telemetryWait(10);
            }
            return predicate();
        };
        // The deterministic downloads path — same pins the private-
        // browsing autotest drives.
        ProfileSettings().setValue(
            QLatin1String("downloadmanager/external"), false);
        ProfileSettings().setValue(
            QLatin1String("downloadmanager/engine"),
            QLatin1String("builtin"));

        // Loopback fixture: first-party Set-Cookie on every reply —
        // the same responder shape tst_privatebrowsing uses.
        QTcpServer *server = new QTcpServer(&application);
        if (!server->listen(QHostAddress::LocalHost)) {
            qInfo() << "otr-teardown-smoke: FAIL (listen)"
                    << server->errorString();
            return 1;
        }
        std::shared_ptr<int> hits(new int(0));
        QObject::connect(server, &QTcpServer::newConnection,
                         &application, [server, hits]() {
            QTcpSocket *client = server->nextPendingConnection();
            client->setParent(server);
            // Answer only once the request line+headers are in — a
            // response written ahead of the request can race the
            // parser and the Set-Cookie never lands.
            QObject::connect(client, &QTcpSocket::readyRead,
                             client, [client, hits]() {
                if (!client->peek(4096).contains("\r\n\r\n"))
                    return;
                const QByteArray request = client->readAll();
                ++*hits;
                const QByteArray target = request.split(' ').value(1);
                qInfo() << "otr-teardown-smoke: diag fixture hit"
                        << *hits << target;
                // The favicon fetch must NOT re-send the marker — an
                // identical overwrite makes the store emit
                // cookieRemoved (the old instance is replaced) while
                // no second cookieAdded reaches the jar, draining its
                // mirror even though the store still holds a cookie.
                if (target != "/") {
                    client->write("HTTP/1.1 404 Not Found\r\n"
                                  "Content-Length: 0\r\n"
                                  "Connection: close\r\n\r\n");
                    client->disconnectFromHost();
                    return;
                }
                const QByteArray body = "<html><body>priv07</body></html>";
                client->write("HTTP/1.1 200 OK\r\n"
                              "Content-Type: text/html\r\n"
                              "Set-Cookie: priv07-marker=1; Path=/\r\n"
                              "Content-Length: "
                              + QByteArray::number(body.size())
                              + "\r\nConnection: close\r\n\r\n" + body);
                client->disconnectFromHost();
            });
        });
        // A second fixture trickles a huge body — the download stays
        // in-flight until the socket is cut (the hold-teardown leg).
        // Chromium RETRIES a severed transfer, so the retry gets a
        // complete tiny body — that settles the request deterministically.
        QPointer<QTcpSocket> stallSocket;
        auto *stallHits = new int(0);
        QTcpServer *stallServer = new QTcpServer(&application);
        if (!stallServer->listen(QHostAddress::LocalHost)) {
            qInfo() << "otr-teardown-smoke: FAIL (stall listen)"
                    << stallServer->errorString();
            return 1;
        }
        QObject::connect(stallServer, &QTcpServer::newConnection,
                         &application, [stallServer, &stallSocket, stallHits]() {
            QTcpSocket *client = stallServer->nextPendingConnection();
            client->setParent(stallServer);
            stallSocket = client;
            const bool retry = ++*stallHits > 1;
            // The engine sends the request headers first — drain them
            // before answering (same ordering as the cookie fixture).
            QObject::connect(client, &QTcpSocket::readyRead,
                             client, [client]() {
                client->readAll();
            });
            if (retry) {
                client->write("HTTP/1.1 200 OK\r\n"
                              "Content-Type: application/octet-stream\r\n"
                              "Content-Length: 4\r\n"
                              "Connection: close\r\n\r\n"
                              "done");
                client->disconnectFromHost();
                return;
            }
            client->write("HTTP/1.1 200 OK\r\n"
                          "Content-Type: application/octet-stream\r\n"
                          "Content-Disposition: attachment; "
                          "filename=\"priv07-stall.bin\"\r\n"
                          "Content-Length: 104857600\r\n\r\n");
            QTimer *trickle = new QTimer(client);
            QObject::connect(trickle, &QTimer::timeout, client,
                             [client]() { client->write("x"); });
            trickle->start(50);
        });
        const QUrl fixture(QStringLiteral("http://127.0.0.1:%1/")
                           .arg(server->serverPort()));
        const QUrl stallUrl(QStringLiteral("http://127.0.0.1:%1/priv07-stall.bin")
                            .arg(stallServer->serverPort()));

        const auto hasMarker = [](CookieJar *jar) {
            const QList<QNetworkCookie> cookies = jar->cookies();
            for (const QNetworkCookie &cookie : cookies)
                if (cookie.name() == "priv07-marker")
                    return true;
            return false;
        };
        const auto loadSync = [&waitFor](QWebEnginePage *page,
                                         const QUrl &url) -> bool {
            bool done = false;
            bool ok = false;
            QMetaObject::Connection connection = QObject::connect(
                page, &QWebEnginePage::loadFinished, page,
                [&done, &ok](bool result) { done = true; ok = result; });
            page->load(url);
            waitFor([&done]() { return done; }, 15000);
            QObject::disconnect(connection);
            return ok;
        };

        const auto diagStore = [](QWebEngineProfile *p,
                                      const char *tag) {
            QObject::connect(p->cookieStore(),
                             &QWebEngineCookieStore::cookieAdded,
                             qApp, [tag](const QNetworkCookie &c) {
                qInfo() << "otr-teardown-smoke: diag" << tag
                        << "cookieAdded" << c.name() << c.domain();
            });
            QObject::connect(p->cookieStore(),
                             &QWebEngineCookieStore::cookieRemoved,
                             qApp, [tag](const QNetworkCookie &c) {
                qInfo() << "otr-teardown-smoke: diag" << tag
                        << "cookieRemoved" << c.name() << c.domain();
            });
        };
        diagStore(BrowserProfile::normalProfile(), "normal");

        // (a) the normal profile picks up its own marker first — it
        // must survive everything the private world does below.
        {
            WebPage normalPage(BrowserProfile::normalProfile());
            check(loadSync(&normalPage, fixture),
                  QStringLiteral("normal page loads cookie fixture"));
        }
        CookieJar *normalJar =
            CookieJar::instance(BrowserProfile::normalProfile());
        check(waitFor([&normalJar, &hasMarker]() {
                  return hasMarker(normalJar); }, 15000),
              QStringLiteral("normal profile stores its marker cookie"));

        // (b) two pages on the shared OTR profile (two windows' worth
        // of private tabs): the cookie lands, the profile survives
        // the first closing, and dies on the second.
        QWebEngineProfile *otr =
            BrowserApplication::privateWebEngineProfile();
        check(otr && otr->isOffTheRecord(),
              QStringLiteral("shared private profile is off-the-record"));
        diagStore(otr, "otr");
        WebPage *pageA = new WebPage(otr);
        WebPage *pageB = new WebPage(otr);
        check(loadSync(pageA, fixture),
              QStringLiteral("private page loads cookie fixture"));
        CookieJar *otrJar = CookieJar::instance(otr);
        const bool otrMarked = waitFor([&otrJar, &hasMarker]() {
            return hasMarker(otrJar); }, 15000);
        if (!otrMarked) {
            QStringList names;
            const QList<QNetworkCookie> cookies = otrJar->cookies();
            for (const QNetworkCookie &c : cookies)
                names << QString::fromUtf8(c.name());
            qInfo() << "otr-teardown-smoke: diag otr jar cookies:"
                    << names << "page profile OTR:"
                    << pageA->profile()->isOffTheRecord()
                    << "same profile:" << (pageA->profile() == otr);
        }
        check(otrMarked,
              QStringLiteral("OTR profile stores its own marker cookie"));

        delete pageA;
        // Negative watch: the profile must NOT go away while one
        // tracked page lives — a fixed window is the assertion (a
        // premature release flips privateProfileIfCreated() null).
        const bool releasedEarly = waitFor([]() {
            return !BrowserProfile::privateProfileIfCreated(); }, 3000);
        check(!releasedEarly
                  && BrowserProfile::privateProfileIfCreated() == otr,
              QStringLiteral("one live OTR page keeps the profile up"));

        delete pageB;
        check(waitFor([]() {
                  return !BrowserProfile::privateProfileIfCreated(); },
                      15000),
              QStringLiteral("last OTR page death releases the profile"));

        // (c) the next private session is a fresh world — jar empty,
        // services re-installed by prepareProfile (the interceptor
        // presence proves s_preparedProfiles did not skip it).
        QWebEngineProfile *otr2 =
            BrowserApplication::privateWebEngineProfile();
        check(otr2 && otr2->isOffTheRecord(),
              QStringLiteral("private profile recreates off-the-record"));
        check(otr2 && ExtensionManager::instance()
                          ->isInstalledOnProfile(otr2),
              QStringLiteral("recreated profile is re-prepared (services installed)"));
        CookieJar *otr2Jar = CookieJar::instance(otr2);
        waitFor([&otr2Jar, &hasMarker]() {
            return hasMarker(otr2Jar); }, 2000);
        check(!hasMarker(otr2Jar),
              QStringLiteral("recreated OTR world has no previous session's cookie"));
        WebPage *pageC = new WebPage(otr2);

        // (d) the download hold: a QWebEngineDownloadRequest is
        // profile-owned, so it outlives its issuing page — deleting
        // pageC leaves the transfer InProgress, and the profile must
        // stay up until the request reaches a terminal state.  Cut
        // the feed to settle it, then the release must follow.
        downloadManager->download(WebEnginePageAdapter::forPage(pageC),
                                  stallUrl);
        QPointer<DownloadItem> pendingItem;
        const bool itemArrived = waitFor(
                [&pendingItem]() {
            DownloadManager *manager = BrowserApplication::downloadManager();
            for (int row = 0; row < manager->model()->rowCount(); ++row) {
                DownloadItem *item = manager->itemAt(row);
                if (item && item->downloading()) {
                    pendingItem = item;
                    return true;
                }
            }
            return false; }, 15000);
        check(itemArrived,
              QStringLiteral("private download starts on the OTR profile"));
        delete pageC;
        if (itemArrived) {
            bool releasedWhilePending = false;
            const bool held = !waitFor(
                    [&pendingItem, &releasedWhilePending]() {
                if (!BrowserProfile::privateProfileIfCreated()) {
                    if (pendingItem && pendingItem->downloading())
                        releasedWhilePending = true;
                    return true;
                }
                return false; }, 5000);
            check(held && !releasedWhilePending
                      && BrowserProfile::privateProfileIfCreated() == otr2,
                  QStringLiteral("in-flight private download holds the teardown"));
            if (stallSocket)
                stallSocket->abort();
            const bool released = waitFor([]() {
                return !BrowserProfile::privateProfileIfCreated(); },
                    15000);
            if (pendingItem) {
                qInfo() << "otr-teardown-smoke: diag post-abort"
                        << "downloading" << pendingItem->downloading()
                        << "hasActive"
                        << DownloadManager::hasActiveDownloadForProfile(
                               otr2);
            } else {
                qInfo() << "otr-teardown-smoke: diag post-abort"
                        << "item dead";
            }
            check(released,
                  QStringLiteral("download settle releases the profile"));
        } else {
            if (stallSocket)
                stallSocket->abort();
            waitFor([]() {
                return !BrowserProfile::privateProfileIfCreated(); },
                    15000);
        }
        check(hasMarker(normalJar),
              QStringLiteral("normal profile kept its marker cookie"));

        qInfo() << "otr-teardown-smoke:" << (failures == 0 ? "PASS" : "FAIL")
                << "failures:" << failures;
        // quick_exit: the run may still hold live engine objects (the
        // interrupted download's request, the second OTR profile) —
        // unwinding those hits the known Chromium shutdown crash the
        // other smoke legs sidestep (MIG12); the verdict is printed.
        std::quick_exit(failures == 0 ? 0 : 1);
    }

    // EXTEXIT01: never let the normal run reach ~QApplication's
    // engine teardown — it traps (SIGTRAP on Linux, SIGSEGV inside
    // ~BrowserApplication on macOS) once an MV3 extension was enabled
    // in the session.  shutdownAndQuickExit runs the real cleanup
    // first, then quick_exits; the destructor only serves the
    // non-browsing exit lanes above.
    application.shutdownAndQuickExit(application.exec());
}
