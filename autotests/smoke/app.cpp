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


int appSmoke(BrowserApplication &application, const QStringList &args)
{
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

    return application.exec();
}


int containerSmoke(BrowserApplication &application, QWebEngineProfile *profile, const QStringList &args)
{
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


int bookmarksSmoke(BrowserApplication &application, const QStringList &args)
{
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

    return application.exec();
}


int autofillSmoke(BrowserApplication &application, WebView *view, const QStringList &args)
{
    int autofillSmokeStage = 0;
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

    return application.exec();
}


int settingsSmoke(BrowserApplication &application, QWebEngineProfile *profile, CookieJar *cookieJar, const QStringList &args)
{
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

