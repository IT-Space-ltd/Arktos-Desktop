#include "harness_smoke.h"
#include "smoke.h"
#include "acceptlanguagedialog.h"
#include "adblockmanager.h"
#include "adblocknetwork.h"
#include "adblockpage.h"
#include "adblockrequestinterceptor.h"
#include "adblockresourcehandler.h"
#include "adblockrule.h"
#include "adblockschemeaccesshandler.h"
#include "adblocksubscription.h"
#include "arktosicon.h"
#include "autofillmanager.h"
#include "bidiclient.h"
#include "bidipanel.h"
#include "bookmarknode.h"
#include "bookmarksmanager.h"
#include "bookmarksmodel.h"
#include "browserapplication.h"
#include "browsermainwindow.h"
#include "browserpaths.h"
#include "browserprofile.h"
#include "browsertheme.h"
#include "bwrapgenerator.h"
#include "clearprivatedata.h"
#include "commandpalette.h"
#include "containermanager.h"
#include "cookiejar.h"
#include "crashreporter.h"
#include "declarativenetrequest.h"
#include "downloadmanager.h"
#include "downloadworker.h"
#include "engineregistry.h"
#include "enginetab.h"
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
#include "navigationpolicy.h"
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
#include "privacyrequestinterceptor.h"
#include "profilemenuactions.h"
#include "profilesettings.h"
#include "profilevault.h"
#include "readermode.h"
#include "rustcore.h"
#include "rustcorebridge.h"
#include "sandboxmanager.h"
#include "sandboxpolicy.h"
#include "schemeaccesshandler.h"
#include "securestore.h"
#include "servobackend.h"
#include "settings.h"
#include "smoke.h"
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
#include "torsocks5.h"
#include "torstatusbanner.h"
#include "webenginebackend.h"
#include "webpage.h"
#include "webview.h"
#include "webviewsearch.h"
#include "xbelreader.h"
#include "xbelwriter.h"
#include <QtCore/QBuffer>
#include <QtCore/QCommandLineParser>
#include <QtCore/QCoreApplication>
#include <QtCore/QCryptographicHash>
#include <QtCore/QDataStream>
#include <QtCore/QDateTime>
#include <QtCore/QDebug>
#include <QtCore/QDir>
#include <QtCore/QElapsedTimer>
#include <QtCore/QEventLoop>
#include <QtCore/QFile>
#include <QtCore/QFileInfo>
#include <QtCore/QJsonArray>
#include <QtCore/QJsonDocument>
#include <QtCore/QJsonObject>
#include <QtCore/QMutex>
#include <QtCore/QPointer>
#include <QtCore/QProcess>
#include <QtCore/QProcessEnvironment>
#include <QtCore/QScopeGuard>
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
#include <QtGui/QAbstractTextDocumentLayout>
#include <QtGui/QAction>
#include <QtGui/QClipboard>
#include <QtGui/QGuiApplication>
#include <QtGui/QIcon>
#include <QtGui/QImage>
#include <QtGui/QKeyEvent>
#include <QtGui/QKeySequence>
#include <QtGui/QMouseEvent>
#include <QtGui/QPageLayout>
#include <QtGui/QPainter>
#include <QtGui/QPixmap>
#include <QtGui/QStandardItemModel>
#include <QtGui/QStyleHints>
#include <QtGui/QTextDocument>
#include <QtGui/QTextLayout>
#include <QtGui/QWheelEvent>
#include <QtNetwork/QHostAddress>
#include <QtNetwork/QLocalServer>
#include <QtNetwork/QLocalSocket>
#include <QtNetwork/QNetworkCookie>
#include <QtNetwork/QNetworkInterface>
#include <QtNetwork/QNetworkProxy>
#include <QtNetwork/QNetworkReply>
#include <QtNetwork/QNetworkRequest>
#include <QtNetwork/QTcpServer>
#include <QtNetwork/QTcpSocket>
#include <QtPrintSupport/QPrinter>
#include <QtWebChannel/QWebChannel>
#include <QtWebEngineCore/QWebEngineClientHints>
#include <QtWebEngineCore/QWebEngineCookieStore>
#include <QtWebEngineCore/QWebEngineDownloadRequest>
#include <QtWebEngineCore/QWebEngineExtensionInfo>
#include <QtWebEngineCore/QWebEngineExtensionManager>
#include <QtWebEngineCore/QWebEngineFindTextResult>
#include <QtWebEngineCore/QWebEngineFrame>
#include <QtWebEngineCore/QWebEngineLoadingInfo>
#include <QtWebEngineCore/QWebEngineProfile>
#include <QtWebEngineCore/QWebEngineScript>
#include <QtWebEngineCore/QWebEngineScriptCollection>
#include <QtWebEngineCore/QWebEngineSettings>
#include <QtWebEngineCore/QWebEngineUrlRequestInfo>
#include <QtWebEngineCore/QWebEngineUrlRequestInterceptor>
#include <QtWebEngineCore/qtwebenginecoreglobal.h>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QFrame>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenu>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QMessageBox>
#include <QtWidgets/QPlainTextEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QScrollBar>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QTableView>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QToolButton>
#include <QtWidgets/QTreeWidget>
#include <arpa/inet.h>
#include <atomic>
#include <cerrno>
#include <cmath>
#include <csignal>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <execinfo.h>
#include <fcntl.h>
#include <memory>
#include <netdb.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <poll.h>
#include <stdexcept>
#include <sys/socket.h>
#include <thread>
#include <unistd.h>

int torSmokeSmoke(const QStringList &args, BrowserApplication &application)
{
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
    return application.exec();
}


int torWindowSmokeSmoke(const QStringList &args, BrowserApplication &application, WebView *view, QMainWindow &window, QWebEngineProfile *profile, NetworkAccessManager *networkAccessManager)
{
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
    return application.exec();
}


int torNewtabSmokeSmoke(const QStringList &args, BrowserApplication &application, QMainWindow &window)
{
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
    return application.exec();
}


int torFirstsearchSmokeSmoke(const QStringList &args, BrowserApplication &application, QMainWindow &window)
{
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
    return application.exec();
}


int torCircuitClickSmokeSmoke(const QStringList &args, BrowserApplication &application)
{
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
    return application.exec();
}

