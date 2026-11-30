// Smoke-harness module — migrated out of src/main.cpp (see
// MIGRATION-RUNBOOK.md).  Built as part of arktos-smoketests; never
// linked into the production browser binary.

#include "harness_smoke.h"
#include "smoke.h"
#include "harness_smoke.h"
#include "smoke.h"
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
#include <QtNetwork/QNetworkRequest>
#include <QtWebEngineCore/QWebEngineClientHints>
#include <QtWebEngineCore/QWebEngineCookieStore>
#include <QtWebEngineCore/QWebEngineDownloadRequest>
#include <QtWebEngineCore/QWebEngineExtensionInfo>
#include <QtWebEngineCore/QWebEngineExtensionManager>
#include <QtWebEngineCore/QWebEngineFindTextResult>
#include <QtWebEngineCore/QWebEngineFrame>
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
#include <QtWebEngineCore/QWebEngineProfile>
#include <QtNetwork/QTcpServer>
#include <QtNetwork/QTcpSocket>
#include <QtNetwork/QNetworkInterface>
#include <QtWebEngineCore/QWebEngineLoadingInfo>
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
#include "rustcore.h"
#include "rustcorebridge.h"
#include "downloadworker.h"
#include "profilevault.h"
#include "enginetab.h"
#include "servobackend.h"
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


int searchSmoke(BrowserApplication &application, WebView *view, QMainWindow &window, NetworkAccessManager *networkAccessManager, const QStringList &args)
{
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

    return application.exec();
}


int adblockSmoke(BrowserApplication &application, WebView *view, const QStringList &args)
{
    int adblockSmokeStage = 0;
    bool adblockSmokeRetried = false;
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

    return application.exec();
}


int adblockRustSmoke(BrowserApplication &application, const QStringList &args)
{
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

    return application.exec();
}


int findSmoke(BrowserApplication &application, WebView *view, QMainWindow &window, const QStringList &args)
{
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

    return application.exec();
}


int sourceSmoke(BrowserApplication &application, WebView *view, const QStringList &args)
{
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

    return application.exec();
}
int downloadSmoke(const QStringList &args, BrowserApplication &application, WebView *view, QWebEngineProfile *profile, DownloadManager *downloadManager)
{
const int downloadSmokeIndex = int(args.indexOf(QLatin1String("--download-smoke")));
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
    return application.exec();
}

int adblockListSmoke(const QStringList &args, BrowserApplication &application)
{
    int adblockSmokeStage = 0;
    bool adblockSmokeRetried = false;
const int listSmokeIndex = int(args.indexOf(QLatin1String("--adblock-list-smoke")));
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
    return application.exec();
}
