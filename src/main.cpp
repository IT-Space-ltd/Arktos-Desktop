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

#include "applock.h"
#include "boot/prelaunch.h"
#include "boot/cliparser.h"
#include "boot/climodes.h"
#include "browserapplication.h"
#include "browsermainwindow.h"
#include "browserprofile.h"
#include "cookiejar.h"
#include "downloadmanager.h"
#include "networkaccessmanager.h"
#include "opensearchmanager.h"
#include "settings.h"
#include "startupprofile.h"
#include "terminationsignalhandler.h"
#include "webpage.h"
#include "webview.h"

#ifdef ARKTOS_RUSTCORE
#include "rustcore.h"
#endif

#ifdef ARKTOS_RUSTDL
#endif
#include "profilevault.h"
// EngineTab is engine-layer, not rust-layer — --servo-smoke needs it
// in no-rust builds too (ENG12).
#include "enginetab.h"

#ifdef ARKTOS_SERVO
// ENG22: the panic-injection leg drives ServoView::spinOnce/isPoisoned
// directly — Engine::Page has no such surface.
#endif

#include <QtCore/QCommandLineParser>
#include <QtCore/QElapsedTimer>
#include <QtCore/QFileInfo>
#include <QtCore/QSettings>
#include <QtCore/QTextStream>
#include <QtCore/QTimer>
#include <QtCore/QUrl>
#include <QtGui/QGuiApplication>
#include <QtCore/QCoreApplication>
#include <QtWebEngineCore/QWebEngineProfile>
#include <QtWidgets/QApplication>
#include <QtWidgets/QMainWindow>

#include <csignal>

#if defined(Q_OS_UNIX)
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#endif

#if defined(Q_OS_WIN)
// windef.h predefines far/near (and small via rpcndr.h) as empty
// macros — they silently eat same-named identifiers in this TU.
#undef far
#undef near
#undef small
#endif


int main(int argc, char **argv)
{
    // BOOT-PRELAUNCH (src/boot/prelaunch.cpp): worker subprocess
    // dispatch, sandbox re-exec, resources/schemes, identity, store
    // migrations, pending-profile wipe, crash reporting, tor
    // pre-detection and the fingerprint/chromium environment pins —
    // everything before the application object exists.
    // Q_INIT_RESOURCE must run at global namespace scope — inside
    // a namespace the macro mangles the registration symbol.
    Q_INIT_RESOURCE(htmls);
    Q_INIT_RESOURCE(data);

    const int prelaunchRc = boot::prelaunch(argc, argv);
    if (prelaunchRc >= 0)
        return prelaunchRc;

    // Zero-cost wall clock for the startup timeline.
    QElapsedTimer perfTimer;
    perfTimer.start();

    BrowserApplication application(argc, argv);
    const qint64 appCtorMs = perfTimer.elapsed();
    StartupProfile::mark("BrowserApplication ctor");

    // A non-standalone run that could not take the single-instance
    // socket already forwarded its url to the running instance and is
    // done.  Standalone runs (any --option) never join the handshake.
    if (!application.isStandalone() && !application.isRunning())
        return 0;

    // App lock: the PIN gate precedes every window and any profile
    // content — a cancel exits the process before anything shows.
    if (!AppLock::gate())
        return 0;
    AppLock::armIdleTimer(&application);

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
    boot::buildParser(parser, application);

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

    // ENG04: print the active engine backend + its capability surface.
    // ENG05: every registered backend reports — an absent servo-embed
    // artifact shows up as "no servo line" rather than a dead entry.
    // Pure diagnostic — no profile, no window, exits 0.

    // ENG06: the engine matrix — scripted navigation/zoom/find
    // against every registered backend with observable-behavior
    // diffs (title/url/progress sequences), so backend parity is
    // asserted rather than assumed.

    // ENG12: the servo lifecycle guard — swap/reload/refusal matrix
    // over the real backend (skips when the artifact is absent).
    // quick_exit, not return: even past shutdownEngine() this lane's
    // static teardown still SIGSEGVs (rust-core facade + servo shim
    // teardown ordering) — the verdict is already printed.

    // PROF03: 'Delete Profile' end-to-end — three processes on one
    // isolated smoke store (the children inherit ARKTOS_SMOKE_STORE).
    // The orchestrator seeds settings + data/cache files, the arm
    // child schedules the wipe and exits (the marker's pid dies with
    // it, so the wipe child's liveness wait skips), and the wipe
    // child's boot sees the marker and wipes in main() before the
    // application object — and therefore any profile or WebContents —
    // exists.  Its assertions below then run on the fresh boot.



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

    // PERF03: --profile-startup runs the REAL startup path — real
    // data/settings dirs (no test mode), real BrowserMainWindow,
    // postLaunch's startup navigation and the deferred warmups — with
    // the StartupProfile timeline on stderr, then exits.  Unlike the
    // smokes it deliberately skips the stub WebView below so the
    // engine spins up exactly where it does in a normal launch.
    // Wall-clock "startup-to-window" is the delta to the
    // "first window shown" mark.
    // BOOT-CLIMODES (src/boot/climodes.cpp): the non-browsing
    // utility lanes — --sandbox-status, --write-sandbox-launcher,
    // --engine-list, --profile-startup.
    const int utilityRc = boot::tryUtilityModes(args, application);
    if (utilityRc >= 0)
        return utilityRc;

    // PVAULT04: the profile-vault e2e — seeds and lifecycle legs run
    // without the stub WebView (pure filesystem + ProfileVault).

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
    view->loadUrl(firstUrl);

    // Headless verification for MIG15: exercise the real application
    // path — BrowserApplication brings up the profile and services,
    // opens a BrowserMainWindow and a tab that loads a fixture page,
    // the title propagating to the window.  Exits 0 on PASS.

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

    window.show();


    // EXTEXIT01: never let the normal run reach ~QApplication's
    // engine teardown — it traps (SIGTRAP on Linux, SIGSEGV inside
    // ~BrowserApplication on macOS) once an MV3 extension was enabled
    // in the session.  shutdownAndQuickExit runs the real cleanup
    // first, then quick_exits; the destructor only serves the
    // non-browsing exit lanes above.
    application.shutdownAndQuickExit(application.exec());
}
