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

int parallelDownloadSmoke(const QStringList &args, BrowserApplication &application, WebView *view, QWebEngineProfile *profile, DownloadManager *downloadManager)
{
    const bool parallelDownloadOffSmoke = args.contains(QLatin1String("--parallel-download-off-smoke"));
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
    return application.exec();
}


int tlsSmoke(const QStringList &args, BrowserApplication &application, QMainWindow &window, QWebEngineProfile *profile, NetworkAccessManager *networkAccessManager)
{
    const bool tlsSmoke = args.contains(QLatin1String("--tls-smoke"));
    const bool tlsOffSmoke = args.contains(QLatin1String("--tls-off-smoke"));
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
    return application.exec();
}


int webrtcSmoke(const QStringList &args, BrowserApplication &application, QMainWindow &window, QWebEngineProfile *profile)
{
    const bool webrtcSmoke = args.contains(QLatin1String("--webrtc-smoke"));
    const bool webrtcOffSmoke = args.contains(QLatin1String("--webrtc-off-smoke"));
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
    return application.exec();
}


int dnrBenchSmoke(const QStringList &args, BrowserApplication &application)
{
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
    return application.exec();
}


int pipSmokeSmoke(const QStringList &args, BrowserApplication &application, WebView *view, QMainWindow &window)
{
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
    return application.exec();
}


int browserSmokeSmoke(const QStringList &args, BrowserApplication &application, WebView *view, QMainWindow &window)
{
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
    return application.exec();
}


int paletteSmokeSmoke(const QStringList &args, BrowserApplication &application)
{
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

    // 8. Individual settings controls are palette items too: the
    //    WebRTC row opens Privacy, expands its collapsed hardening
    //    section and focuses the exact checkbox.
    palette->openPalette();
    palette->setQuery(QLatin1String("webrtc"));
    const int webrtcRow =
        findRow(QLatin1String("Preferences: Prevent WebRTC IP leaks"));
    check(webrtcRow >= 0,
          "'webrtc' query finds the control-level settings row");
    if (webrtcRow >= 0) {
        palette->executeRow(webrtcRow);
        pump();
    }
    check(settingsTab && tabWidget->currentWidget() == settingsTab
              && settingsTab->tabWidget->currentIndex()
                     == int(SettingsDialog::PrivacyPage),
          "settings control deep-link opens Privacy");
    check(settingsTab && !settingsTab->hardeningGroupBox->isHidden(),
          "settings control deep-link expands the collapsed section");
    check(settingsTab && settingsTab->webrtcProtection->hasFocus(),
          "settings control deep-link focuses the control");

    // 9. Keyboard: Down moves the selection, Return executes the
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

    // 10. The MRU recorded the executions.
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
    return application.exec();
}


int tabstripSmokeSmoke(const QStringList &args, BrowserApplication &application)
{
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
    return application.exec();
}


int sleepSmokeSmoke(const QStringList &args, BrowserApplication &application, WebView *view, QMainWindow &window)
{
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
    return application.exec();
}


int uaSmokeSmoke(const QStringList &args, BrowserApplication &application, WebView *view, QWebEngineProfile *profile)
{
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
    return application.exec();
}


int sorrySmokeSmoke(const QStringList &args, BrowserApplication &application, QMainWindow &window, NetworkAccessManager *networkAccessManager)
{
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
    return application.exec();
}


int sessionSaveSmoke(const QStringList &args, BrowserApplication &application, QMainWindow &window)
{
    const bool sessionSaveSmoke = args.contains(QLatin1String("--session-smoke"));
    const bool sessionRestoreSmoke = args.contains(QLatin1String("--restore-smoke"));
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
    return application.exec();
}


int sigtermSmoke(const QStringList &args, BrowserApplication &application, QMainWindow &window, const QCommandLineParser &parser)
{
    const bool sigtermChildSmoke = args.contains(QLatin1String("--sigterm-child-smoke"));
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
    return application.exec();
}


int sessionFloorSmokeSmoke(const QStringList &args, BrowserApplication &application, QMainWindow &window)
{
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
    return application.exec();
}


int crashSmokeSmoke(const QStringList &args, BrowserApplication &application)
{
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
    return application.exec();
}


int perfSmokeSmoke(const QStringList &args, BrowserApplication &application, WebView *view, QMainWindow &window, QWebEngineProfile *profile, const QElapsedTimer &perfTimer, qint64 appCtorMs)
{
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
    return application.exec();
}


int telemetryBrowseSmoke(const QStringList &args, BrowserApplication &application, WebView *view, QWebEngineProfile *profile, NetworkAccessManager *networkAccessManager, DownloadManager *downloadManager, quint16 telemetryProxyPort)
{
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
    return application.exec();
}


int telemetrySmoke(const QStringList &args, BrowserApplication &application, NetworkAccessManager *networkAccessManager, quint16 telemetryProxyPort)
{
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
    return application.exec();
}


int otrTeardownSmokeSmoke(const QStringList &args, BrowserApplication &application, QWebEngineProfile *profile, DownloadManager *downloadManager, const QCommandLineParser &parser)
{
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
    return application.exec();
}

