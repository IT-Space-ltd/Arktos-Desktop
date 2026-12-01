// arktos-smoketests — the smoke-harness binary.  Per the project
// directive no smoke test ships in the production browser binary;
// every --*-smoke mode migrates here (see MIGRATION-RUNBOOK.md).
//
// The bootstrap mirrors src/main.cpp's smoke spine: the store
// redirect precedes the application object, then the stub-window
// collaborator set main() used to construct.

#include "harness_smoke.h"

#include "boot/climodes.h"

#include "browserapplication.h"
#include "browserprofile.h"
#include "cookiejar.h"
#include "networkaccessmanager.h"
#include "downloadmanager.h"
#include "sandbox/sandboxmanager.h"
#include "schemeaccesshandler.h"
#include "adblockschemeaccesshandler.h"
#include "adblockresourcehandler.h"
#include "profilemenuactions.h"
#include "webview.h"
#include "smoke.h"
#include "profilesettings.h"

#include <QtCore/QCommandLineParser>
#include <QtCore/QDir>
#include <QtCore/QFile>
#include <QtCore/QSettings>
#include <QtCore/QStandardPaths>
#include <QtCore/QTemporaryDir>
#include <QtCore/QElapsedTimer>
#include <QtCore/QTimer>
#include <QtWebEngineWidgets/QWebEngineView>
#include <QtCore/QUrl>
#include <QtWidgets/QMainWindow>
#include <memory>
#include <cstdlib>

int main(int argc, char **argv)
{
    // Self-wrap parity with production: maybeReexec must run before
    // anything else so a forced/wrapped harness child re-executes
    // inside bwrap exactly as a browsing launch of the browser would —
    // boot::prelaunch makes this the same shared code path there.
    SandboxManager::maybeReexec(argc, argv);

    QElapsedTimer perfTimer;
    perfTimer.start();
    QStringList args;
    args.reserve(argc);
    for (int i = 0; i < argc; ++i)
        args.append(QString::fromLocal8Bit(argv[i]));

    // path-identity critical: the production binary sets these before
    // ANY store logic — argv[0] here is arktos-smoketests, and without
    // the explicit names pre-ctor paths would resolve to a different
    // root than post-ctor ones (the profile-wipe orchestrator's
    // marker/seed locations depend on one consistent root).
    QCoreApplication::setOrganizationName(QLatin1String("Arktos"));
    QCoreApplication::setOrganizationDomain(QLatin1String("arktos-browser.com"));
    QCoreApplication::setApplicationName(QLatin1String("Arktos"));

    std::unique_ptr<QTemporaryDir> smokeTempDir;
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
            QDir::temp().filePath(QStringLiteral("arktos-smoke-XXXXXX"))));
        if (smokeTempDir->isValid()) {
            storeRoot = smokeTempDir->path();
            qputenv("ARKTOS_SMOKE_STORE", QFile::encodeName(storeRoot));
            qputenv("XDG_CONFIG_HOME", QFile::encodeName(
                smokeTempDir->filePath(QStringLiteral("config"))));
            qputenv("XDG_DATA_HOME", QFile::encodeName(
                smokeTempDir->filePath(QStringLiteral("data"))));
            qputenv("XDG_CACHE_HOME", QFile::encodeName(
                smokeTempDir->filePath(QStringLiteral("cache"))));
        }
    }
    if (!storeRoot.isEmpty()) {
        const QString configDir = storeRoot + QLatin1String("/config");
        QSettings::setPath(QSettings::NativeFormat,
                           QSettings::UserScope, configDir);
        QSettings::setPath(QSettings::IniFormat,
                           QSettings::UserScope, configDir);
    }

    BrowserProfile::applyFingerprintEnvironment();
    BrowserProfile::applyChromiumFlags();

    // Pre-scan replication: the httpsonly mode needs main()'s loopback
    // capture proxy + settings seeding in place BEFORE the application
    // object — Chromium's --proxy-server latches with the engine flags.
    quint16 telemetryProxyPort = 0;
#if defined(Q_OS_UNIX)
    if (args.contains(QLatin1String("--telemetry-smoke"))
            || args.contains(QLatin1String("--telemetry-browse-smoke")))
        telemetryProxyPort = startTelemetryCapture();
#endif
    // pre-scan replication: settings seeding that production main()
    // applied before application construction — every pin lands in the
    // isolated per-run store before applyChromiumFlags/engine latches.
    if (args.contains(QLatin1String("--doh-smoke"))) {
        ProfileSettings settings;
        settings.beginGroup(QLatin1String("privacy"));
        settings.setValue(QLatin1String("secureDnsMode"), 3);
        settings.setValue(QLatin1String("secureDnsServer"),
                          QLatin1String("https://127.0.0.1:1/dns-query"));
        settings.endGroup();
    }
    if (args.contains(QLatin1String("--tls-smoke"))
            || args.contains(QLatin1String("--tls-off-smoke"))) {
        ProfileSettings settings;
        settings.beginGroup(QLatin1String("privacy"));
        settings.setValue(QLatin1String("tlsStrictCiphers"),
                          args.contains(QLatin1String("--tls-smoke")));
        settings.endGroup();
    }
    if (args.contains(QLatin1String("--webrtc-smoke"))
            || args.contains(QLatin1String("--webrtc-off-smoke"))) {
        ProfileSettings settings;
        settings.beginGroup(QLatin1String("privacy"));
        settings.setValue(QLatin1String("webrtcIpProtection"),
                          args.contains(QLatin1String("--webrtc-smoke")));
        settings.endGroup();
    }
    if (args.contains(QLatin1String("--xsleak-open"))) {
        ProfileSettings settings;
        settings.setValue(QLatin1String("websettings/blockPopupWindows"),
                          false);
        settings.setValue(QLatin1String("privacy/blockPings"), false);
    }
    if (args.contains(QLatin1String("--parallel-download-smoke"))
            || args.contains(QLatin1String("--parallel-download-off-smoke"))
            || args.contains(QLatin1String("--download-smoke"))) {
        ProfileSettings settings;
        settings.setValue(
            QLatin1String("downloadmanager/parallelSegments"),
            args.contains(QLatin1String("--parallel-download-smoke")));
        settings.setValue(
            QLatin1String("downloadmanager/engine"),
            QLatin1String("builtin"));
    }
    if (args.contains(QLatin1String("--sleep-smoke"))) {
        QByteArray flags = qgetenv("QTWEBENGINE_CHROMIUM_FLAGS");
        if (!flags.isEmpty())
            flags += ' ';
        flags += "--autoplay-policy=no-user-gesture-required"
                 " --site-per-process";
        qputenv("QTWEBENGINE_CHROMIUM_FLAGS", flags);
    }
    if (args.contains(QLatin1String("--pip-smoke"))) {
        QByteArray flags = qgetenv("QTWEBENGINE_CHROMIUM_FLAGS");
        if (!flags.isEmpty())
            flags += ' ';
        flags += "--autoplay-policy=no-user-gesture-required";
        qputenv("QTWEBENGINE_CHROMIUM_FLAGS", flags);
    }
    if (args.contains(QLatin1String("--telemetry-browse-smoke"))) {
        ProfileSettings settings;
        settings.beginGroup(QLatin1String("privacy"));
        settings.setValue(QLatin1String("dnsPrefetch"),
                          qEnvironmentVariableIntValue(
                              "ARKTOS_TELEMETRY_PREFETCH") == 1);
        settings.setValue(QLatin1String("secureDnsMode"), 0);
        settings.endGroup();
    }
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

    quint16 httpOnlyProxyPort = 0;
#if defined(Q_OS_UNIX)
    if (args.contains(QLatin1String("--httpsonly-smoke")))
        httpOnlyProxyPort = startHttpOnlyProxy();
#endif
    if (args.contains(QLatin1String("--httpsonly-smoke"))) {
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

    // production startup steps the harness must reproduce faithfully:
    // scheme registration is pre-application by engine constraint, and
    // the pending-wipe boot step is what the profile-wipe orchestrator
    // verifies in its child processes.
    SchemeAccessHandler::registerUrlSchemes();
    AdBlockSchemeAccessHandler::registerUrlScheme();
    AdBlockResourceHandler::registerUrlScheme();
    ProfileMenuActions::applyPendingProfileWipe();

    BrowserApplication application(argc, argv);
    const qint64 appCtorMs = perfTimer.elapsed();

    QCommandLineParser parser;
    parser.addHelpOption();
    parser.addPositionalArgument(QStringLiteral("url"),
        QStringLiteral("URL to load in the stub view."));
    parser.addOption(QCommandLineOption(
        QLatin1String("profile"),
        QStringLiteral("named profile id"),
        QStringLiteral("id")));
    // harness modes take the same option surface the browser binary
    // used to — unknown options are mode input, not errors
    parser.parse(QCoreApplication::arguments());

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
    if (!WebView::isUrlAllowedOnUntrustedInput(firstUrl)) {
        qWarning() << "Ignoring untrusted argv url:" << firstUrl;
        firstUrl = QUrl(QStringLiteral("about:blank"));
    }
    if (!args.contains(QLatin1String("--startpage-smoke")))
        view->loadUrl(firstUrl);

    // --quit-after-load: the sandbox smoke's wrapped-browse leg drives
    // the harness as a plain browsing child — same hook as production.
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
        window.show();
        return application.exec();
    }

    // utility lanes shared with production (sandbox-status et al.) —
    // the sandbox smoke's self-wrap assertion reads this report.
    {
        const int utilityRc = boot::tryUtilityModes(args, application);
        if (utilityRc >= 0)
            return utilityRc;
    }

    // ---- synchronous run-and-return modes ----
    if (args.contains(QLatin1String("--icons-smoke")))
        // Same teardown-flake escape as engine/servo below: the harness
        // constructs the full QtWebEngine stack even for this pure
        // QImage mode, and orderly process teardown segfaults
        // intermittently AFTER the PASS line (rc=139 on CI).  The mode
        // writes no state, so skipping destructors is safe.
        std::quick_exit(iconsSmoke());
    if (args.contains(QLatin1String("--profile-wipe-arm-smoke")))
        return profileWipeArmSmoke();
    if (args.contains(QLatin1String("--profile-wipe-child-smoke")))
        return profileWipeChildSmoke(application);
    if (args.contains(QLatin1String("--profile-wipe-smoke")))
        return profileWipeSmoke(application);
    if (args.contains(QLatin1String("--search-guess-smoke")))
        return searchGuessSmoke(application, args);
    if (args.contains(QLatin1String("--clientcert-smoke")))
        return clientcertSmoke(application, view, window, profile, args);
    if (args.contains(QLatin1String("--settings-smoke")))
        return settingsSmoke(application, profile, cookieJar, args);

    if (args.contains(QLatin1String("--app-smoke")))
        return appSmoke(application, args);

    if (args.contains(QLatin1String("--container-smoke")))
        return containerSmoke(application, profile, args);

    if (args.contains(QLatin1String("--privacy-smoke")))
        return privacySmoke(application, view, cookieJar, args);

    if (args.contains(QLatin1String("--urlclean-smoke")))
        return urlcleanSmoke(application, view, args);

    if (args.contains(QLatin1String("--referer-smoke")))
        return refererSmoke(application, view, profile, args);

    if (args.contains(QLatin1String("--ping-smoke")))
        return pingSmoke(application, view, args);

    if (args.contains(QLatin1String("--gpc-smoke")))
        return gpcSmoke(application, view, profile, args);

    if (args.contains(QLatin1String("--resourceblock-smoke")))
        return resourceblockSmoke(application, view, args);

    if (args.contains(QLatin1String("--httpsonly-smoke")))
        return httpsonlySmoke(application, view, profile, args, httpOnlyProxyPort);

    if (args.contains(QLatin1String("--seclvl-smoke")))
        return seclvlSmoke(application, view, profile, args);

    if (args.contains(QLatin1String("--doh-smoke")))
        return dohSmoke(application, view, networkAccessManager, args);

    if (args.contains(QLatin1String("--bookmarks-smoke")))
        return bookmarksSmoke(application, args);

    if (args.contains(QLatin1String("--search-smoke")))
        return searchSmoke(application, view, window, networkAccessManager, args);

    if (args.contains(QLatin1String("--adblock-smoke")))
        return adblockSmoke(application, view, args);

    if (args.contains(QLatin1String("--autofill-smoke")))
        return autofillSmoke(application, view, args);

    if (args.contains(QLatin1String("--adblock-rust-smoke")))
        return adblockRustSmoke(application, args);

    if (args.contains(QLatin1String("--find-smoke")))
        return findSmoke(application, view, window, args);

    if (args.contains(QLatin1String("--source-smoke")))
        return sourceSmoke(application, view, args);


    // ---- lib-resident harnesses (phase-1 extractions, transitional ----
    // placement in arktoslib — they move into this binary's own
    // objects when smoke.cpp dissolves per the runbook)
    if (args.contains(QLatin1String("--cookie-smoke"))) {
        cookieSmokeSetup(application, cookieJar);
        return application.exec();
    }
    if (args.contains(QLatin1String("--nam-smoke"))) {
        namSmokeSetup(application, networkAccessManager);
        return application.exec();
    }
    if (args.contains(QLatin1String("--history-smoke"))) {
        historySmokeSetup(application, view);
        return application.exec();
    }
    if (args.contains(QLatin1String("--vault-smoke"))
            || args.contains(QLatin1String("--vault-smoke-seed"))
            || args.contains(QLatin1String("--vault-smoke-dirty-seed")))
        return vaultSmoke(application, args);
    if (args.contains(QLatin1String("--sandbox-smoke")))
        return sandboxSmoke();
    if (args.contains(QLatin1String("--engine-smoke")))
        std::quick_exit(engineSmoke());
    if (args.contains(QLatin1String("--servo-smoke")))
        std::quick_exit(servoLifecycleSmoke());
    if (args.contains(QLatin1String("--startpage-smoke")))
        return startPageSmoke(application, view);
    if (args.contains(QLatin1String("--anon-smoke")))
        return anonSmoke(application, view);
    if (args.contains(QLatin1String("--badssl-smoke")))
        return badSslSmoke(application, view);
    if (args.contains(QLatin1String("--bidi-smoke")))
        return bidiSmoke(application, view);
    if (args.contains(QLatin1String("--bidi-network-smoke")))
        return bidiNetworkSmoke(application, view);
    if (args.contains(QLatin1String("--bidi-elements-smoke")))
        return bidiElementsSmoke(application, view);
    if (args.contains(QLatin1String("--bidi-sources-smoke")))
        return bidiSourcesSmoke(application, view);
    if (args.contains(QLatin1String("--bidi-perfmem-smoke")))
        return bidiPerfMemSmoke(application, view);
    if (args.contains(QLatin1String("--pingspotter-smoke")))
        return pingSpotterSmoke(application, view);
    if (args.contains(QLatin1String("--browseraudit-smoke"))
            || args.contains(QLatin1String("--browseraudit-bare")))
        return browserAuditSmoke(application, view,
                                 args.contains(QLatin1String("--browseraudit-bare")));
    if (args.contains(QLatin1String("--xsleak-smoke"))
            || args.contains(QLatin1String("--xsleak-open")))
        return xsLeakSmoke(application, view,
                           args.contains(QLatin1String("--xsleak-open")));

    // SAND01: the probe child runs inside the orchestrator's bwrap —
    // argv carries the fixture dir as --sandbox-probe=<dir>.
    for (const QString &arg : args) {
        if (arg.startsWith(QLatin1String("--sandbox-probe=")))
            return sandboxProbe(application, view,
                                arg.mid(QStringLiteral("--sandbox-probe=").size()));
    }

    // ---- mega-extracted modes ----
    if (args.contains(QLatin1String("--parallel-download-smoke")) || args.contains(QLatin1String("--parallel-download-off-smoke")))
        return parallelDownloadSmoke(args, application, view, profile, downloadManager);
    if (args.contains(QLatin1String("--tls-smoke")) || args.contains(QLatin1String("--tls-off-smoke")))
        return tlsSmoke(args, application, window, profile, networkAccessManager);
    if (args.contains(QLatin1String("--webrtc-smoke")) || args.contains(QLatin1String("--webrtc-off-smoke")))
        return webrtcSmoke(args, application, window, profile);
    if (args.contains(QLatin1String("--dnr-bench")))
        return dnrBenchSmoke(args, application);
    if (args.contains(QLatin1String("--pip-smoke")))
        return pipSmokeSmoke(args, application, view, window);
    if (args.contains(QLatin1String("--browser-smoke")))
        return browserSmokeSmoke(args, application, view, window);
    if (args.contains(QLatin1String("--palette-smoke")))
        return paletteSmokeSmoke(args, application);
    if (args.contains(QLatin1String("--tabstrip-smoke")))
        return tabstripSmokeSmoke(args, application);
    if (args.contains(QLatin1String("--sleep-smoke")))
        return sleepSmokeSmoke(args, application, view, window);
    if (args.contains(QLatin1String("--extension-smoke")))
        return extensionSmokeSmoke(args, application, profile);
    if (args.contains(QLatin1String("--extension-host-smoke")))
        return extensionHostSmokeSmoke(args, application, view, window, profile);
    if (args.contains(QLatin1String("--extension-storage-smoke")))
        return extensionStorageSmokeSmoke(args, application);
    if (args.contains(QLatin1String("--extension-storage-seed-smoke"))
            || args.contains(QLatin1String("--extension-storage-verify-smoke")))
        return extensionStorageSeedSmokeSmoke(args, application, window, profile);
    if (args.contains(QLatin1String("--extension-otr-smoke")))
        return extensionOtrSmokeSmoke(args, application, profile);
    if (args.contains(QLatin1String("--bitwarden-smoke")))
        return bitwardenSmokeSmoke(args, application, view, window, profile);
    if (args.contains(QLatin1String("--extension-health-smoke")))
        return extensionHealthSmokeSmoke(args, application);
    if (args.contains(QLatin1String("--mv3-health-smoke")))
        return mv3HealthSmokeSmoke(args, application, view, window, profile);
    if (args.contains(QLatin1String("--extension-update-smoke")))
        return extensionUpdateSmokeSmoke(args, application);
    if (args.contains(QLatin1String("--ua-smoke")))
        return uaSmokeSmoke(args, application, view, profile);
    if (args.contains(QLatin1String("--sorry-smoke")))
        return sorrySmokeSmoke(args, application, window, networkAccessManager);
    if (args.contains(QLatin1String("--session-smoke")) || args.contains(QLatin1String("--restore-smoke")))
        return sessionSaveSmoke(args, application, window);
    if (args.contains(QLatin1String("--sigterm-smoke")) || args.contains(QLatin1String("--sigterm-child-smoke")))
        return sigtermSmoke(args, application, window, parser);
    if (args.contains(QLatin1String("--session-floor-smoke")))
        return sessionFloorSmokeSmoke(args, application, window);
    if (args.contains(QLatin1String("--crash-smoke")))
        return crashSmokeSmoke(args, application);
    if (args.contains(QLatin1String("--perf-smoke")))
        return perfSmokeSmoke(args, application, view, window, profile, perfTimer, appCtorMs);
    if (args.contains(QLatin1String("--tor-smoke")))
        return torSmokeSmoke(args, application);
    if (args.contains(QLatin1String("--tor-window-smoke")))
        return torWindowSmokeSmoke(args, application, view, window, profile, networkAccessManager);
    if (args.contains(QLatin1String("--tor-newtab-smoke")))
        return torNewtabSmokeSmoke(args, application, window);
    if (args.contains(QLatin1String("--tor-firstsearch-smoke")))
        return torFirstsearchSmokeSmoke(args, application, window);
    if (args.contains(QLatin1String("--tor-circuit-click-smoke")))
        return torCircuitClickSmokeSmoke(args, application);
    if (args.contains(QLatin1String("--fingerprint-smoke")))
        return fingerprintSmokeSmoke(args, profile, application);
    if (args.contains(QLatin1String("--fingerprint-child-smoke")))
        return fingerprintChildSmokeSmoke(args, application, view, profile, networkAccessManager);
    if (args.contains(QLatin1String("--fingerprint-inject-smoke")))
        return fingerprintInjectSmokeSmoke(args, application, view, profile);
    if (args.contains(QLatin1String("--telemetry-browse-smoke")))
        return telemetryBrowseSmoke(args, application, view, profile, networkAccessManager, downloadManager, telemetryProxyPort);
    if (args.contains(QLatin1String("--pdf-smoke")))
        return pdfSmokeSmoke(args, application, view, profile, downloadManager);
    if (args.contains(QLatin1String("--pdfview-smoke")))
        return pdfviewSmokeSmoke(args, application, view);
    if (args.contains(QLatin1String("--printpreview-smoke")))
        return printpreviewSmokeSmoke(args, view, window, application);
    if (args.contains(QLatin1String("--telemetry-prefetch-child-smoke")))
        return telemetryPrefetchChildSmokeSmoke(args, application, view, profile);
    if (args.contains(QLatin1String("--telemetry-smoke")))
        return telemetrySmoke(args, application, networkAccessManager, telemetryProxyPort);
    if (args.contains(QLatin1String("--ingress-smoke")))
        return ingressSmokeSmoke(args, application, window);
    if (args.contains(QLatin1String("--otr-teardown-smoke")))
        return otrTeardownSmokeSmoke(args, application, profile, downloadManager, parser);

    if (args.contains(QLatin1String("--reader-smoke")))
        return readerSmokeSmoke(args, application, view, window);
    if (args.contains(QLatin1String("--reader-live")))
        return readerLiveSmoke(args, application, view, window, firstUrl);

    qInfo("arktos-smoketests: no supported smoke mode in arguments");
    return 2;
}
