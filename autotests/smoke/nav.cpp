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


int searchGuessSmoke(BrowserApplication &application, const QStringList &args)
{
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


int clientcertSmoke(BrowserApplication &application, WebView *view, QMainWindow &window, QWebEngineProfile *profile, const QStringList &args)
{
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


int urlcleanSmoke(BrowserApplication &application, WebView *view, const QStringList &args)
{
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

    return application.exec();
}


int pingSmoke(BrowserApplication &application, WebView *view, const QStringList &args)
{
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

    return application.exec();
}


int resourceblockSmoke(BrowserApplication &application, WebView *view, const QStringList &args)
{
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

    return application.exec();
}

