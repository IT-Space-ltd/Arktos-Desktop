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


int privacySmoke(BrowserApplication &application, WebView *view, CookieJar *cookieJar, const QStringList &args)
{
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

    return application.exec();
}


int refererSmoke(BrowserApplication &application, WebView *view, QWebEngineProfile *profile, const QStringList &args)
{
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

    return application.exec();
}


int gpcSmoke(BrowserApplication &application, WebView *view, QWebEngineProfile *profile, const QStringList &args)
{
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

    return application.exec();
}


int httpsonlySmoke(BrowserApplication &application, WebView *view, QWebEngineProfile *profile, const QStringList &args, quint16 httpOnlyProxyPort)
{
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

    return application.exec();
}


int seclvlSmoke(BrowserApplication &application, WebView *view, QWebEngineProfile *profile, const QStringList &args)
{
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
    const auto hasFingerprintScript = [profile]() {
        const QList<QWebEngineScript> scripts = profile->scripts()->toList();
        for (const QWebEngineScript &script : scripts) {
            if (script.name() == QLatin1String("arktos:fingerprint"))
                return true;
        }
        return false;
    };
    // Tier composition is only visible against explicit manual
    // opt-outs — the isolated smoke store starts at the default-on
    // posture otherwise.  The keys are never rewritten by tier changes;
    // the effective posture is what these phases inspect.
    ProfileSettings manual;
    manual.setValue(QLatin1String("privacy/fingerprintMigrationV1"), true);
    manual.setValue(QLatin1String("privacy/fingerprintProtection"), false);
    manual.setValue(QLatin1String("privacy/webrtcIpProtection"), false);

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
                      applyLevel, hasFingerprintScript, lan, port]() {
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
            if (hasFingerprintScript()) {
                finish(false, QStringLiteral("standard: fingerprint floor raised"));
                return;
            }
            if (engineSettings->testAttribute(
                    QWebEngineSettings::WebRTCPublicInterfacesOnly)) {
                finish(false, QStringLiteral("standard: WebRTC floor raised"));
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
            if (!hasFingerprintScript()) {
                finish(false, QStringLiteral("safer: fingerprint not raised"));
                return;
            }
            if (engineSettings->testAttribute(
                    QWebEngineSettings::WebRTCPublicInterfacesOnly)) {
                finish(false, QStringLiteral("safer: WebRTC raised early"));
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
            if (!hasFingerprintScript()) {
                finish(false, QStringLiteral("safest: fingerprint not raised"));
                return;
            }
            if (!engineSettings->testAttribute(
                    QWebEngineSettings::WebRTCPublicInterfacesOnly)) {
                finish(false, QStringLiteral("safest: WebRTC not raised"));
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
            if (hasFingerprintScript()) {
                finish(false, QStringLiteral("restore: fingerprint still raised"));
                return;
            }
            if (engineSettings->testAttribute(
                    QWebEngineSettings::WebRTCPublicInterfacesOnly)) {
                finish(false, QStringLiteral("restore: WebRTC still raised"));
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

    return application.exec();
}


int dohSmoke(BrowserApplication &application, WebView *view, NetworkAccessManager *networkAccessManager, const QStringList &args)
{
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

    return application.exec();
}

