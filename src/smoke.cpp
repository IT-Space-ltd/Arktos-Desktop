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

#include "smoke.h"

#if defined(ARKTOS_ADBLOCK_RUST)
#include <QtCore/QJsonArray>
#include <QtCore/QJsonObject>

// Normalizes a matcher decision for --adblock-rust-smoke:
// 0 allow, 1 block, 2 stub redirect (bundled resource name or data:
// URL), 3 rewritten request URL ($removeparam — the native matcher
// emits Allow + removeParams, the Rust engine emits Redirect to the
// stripped URL).
int adblockDecisionKind(const AdBlockDecision &decision)
{
    if (decision.action == AdBlockDecision::Redirect) {
        if (!decision.redirectUrl.isEmpty()
            && !decision.redirectUrl.startsWith(QLatin1String("data:")))
            return 3;
        return 2;
    }
    if (decision.action == AdBlockDecision::Allow
        && !decision.removeParams.isEmpty())
        return 3;
    return int(decision.action);
}
#endif


// TLS01: extracts the cipher-suite ids a TLS ClientHello offers, from
// a captured first record.  Used by --tls-smoke / --tls-off-smoke —
// the loopback listener never completes a handshake, the advertised
// list itself is the verdict.  Returns empty when the bytes are not
// (yet) a complete ClientHello record.
QList<quint16> tlsClientHelloCiphers(const QByteArray &record)
{
    if (record.size() < 5 || quint8(record.at(0)) != 0x16)
        return {};
    const quint16 recordLength =
        quint16(quint8(record.at(3)) << 8 | quint8(record.at(4)));
    if (record.size() < 5 + recordLength)
        return {};
    const QByteArray body = record.mid(5, recordLength);
    // handshake: type(1)=ClientHello, length(3), version(2),
    // random(32), session-id length(1)+id, cipher-list length(2)+list
    if (body.size() < 39 || quint8(body.at(0)) != 0x01)
        return {};
    int p = 4 + 2 + 32;
    const int sessionIdLength = quint8(body.at(p));
    p += 1 + sessionIdLength;
    if (p + 2 > body.size())
        return {};
    const int listLength =
        quint8(body.at(p)) << 8 | quint8(body.at(p + 1));
    p += 2;
    if (p + listLength > body.size())
        return {};
    QList<quint16> ciphers;
    for (int i = p; i + 2 <= p + listLength; i += 2)
        ciphers.append(
            quint16(quint8(body.at(i)) << 8 | quint8(body.at(i + 1))));
    return ciphers;
}

// TELEM01: telemetry state shared by the capture proxy and the smoke
// polling legs below.  These are plain Qt/std types — kept outside the
// platform guard so the non-Unix smoke legs still compile (they simply
// never observe a hit where the proxy machinery is absent).
QMutex s_telemetryMutex;
QStringList s_telemetryHits;
QStringList s_telemetryHosts;
// ip:port of every upstream the forwarding proxy dialed — the /proc
// socket scan sees these as process-owned remote sockets, so the
// browse smoke must not count them as proxy bypasses.
QSet<QString> s_telemetryUpstream;
std::atomic<bool> s_telemetryForward{false};

// Spins the event loop for ms — the smoke polling loop's QTest-free
// wait (src does not link testlib).
void telemetryWait(int ms)
{
    QEventLoop loop;
    QTimer::singleShot(ms, &loop, &QEventLoop::quit);
    loop.exec();
}

#if defined(Q_OS_UNIX)
// TELEM01: --telemetry-smoke's capture proxy is a raw loopback socket
// with a blocking accept loop on a detached thread — it must already
// be listening when the BrowserApplication constructor runs, because
// consent-gated adblock fetches and the engine's flag latch can both
// happen that early, and QTcpServer cannot exist before the
// application.  Every accepted connection's first request line is
// recorded (mutex-guarded); in idle mode it is answered 502 so the
// caller fails fast, in --telemetry-browse-smoke mode
// (s_telemetryForward) it is forwarded so real browsing works through
// the tap and every CONNECT/Host target lands in s_telemetryHosts for
// the after-session classification.

static void telemetryRecord(const QByteArray &head, const QString &target)
{
    const QMutexLocker lock(&s_telemetryMutex);
    s_telemetryHits.append(QString::fromLatin1(
        head.split('\n').first().trimmed()));
    if (!target.isEmpty() && !s_telemetryHosts.contains(target))
        s_telemetryHosts.append(target);
}

// Bidirectional byte pump between the accepted client fd and the
// upstream connection — dumb relay, half-close aware, idles out after
// a minute so dead peers cannot pile up detached threads.
static void telemetryRelay(int clientFd, int upstreamFd)
{
    char buffer[16384];
    pollfd fds[2] = { { clientFd, short(POLLIN), 0 },
                      { upstreamFd, short(POLLIN), 0 } };
    int open = 2;
    while (open == 2) {
        const int ready = ::poll(fds, 2, 60000);
        if (ready <= 0)
            break;
        for (int i = 0; i < 2 && open == 2; ++i) {
            const int from = fds[i].fd;
            const int to = fds[1 - i].fd;
            if (from < 0
                || !(fds[i].revents & (POLLIN | POLLERR | POLLHUP)))
                continue;
            const ssize_t got = ::recv(from, buffer, sizeof(buffer), 0);
            if (got <= 0) {
                // Half-close: the peer may still be replying, so only
                // signal EOF to the other direction and keep pumping.
                if (to >= 0)
                    ::shutdown(to, SHUT_WR);
                fds[i].fd = -1;
                --open;
                if (fds[1 - i].fd < 0)
                    break;
                continue;
            }
            if (to < 0) {
                // The other direction already closed — nothing left
                // to forward to.
                open = 0;
                break;
            }
            ssize_t sent = 0;
            while (sent < got) {
                const ssize_t n = ::send(to, buffer + sent,
                                         size_t(got - sent),
                                         MSG_NOSIGNAL);
                if (n <= 0) {
                    open = 0;
                    break;
                }
                sent += n;
            }
        }
    }
    ::close(clientFd);
    ::close(upstreamFd);
}

// Connects to host:port with a bounded timeout.  Returns the fd or -1.
static int telemetryConnect(const QString &host, quint16 port)
{
    addrinfo hints;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    addrinfo *results = nullptr;
    if (::getaddrinfo(host.toUtf8().constData(),
                      QByteArray::number(port).constData(),
                      &hints, &results) != 0 || !results)
        return -1;
    int fd = -1;
    for (addrinfo *it = results; it && fd == -1; it = it->ai_next) {
        const int candidate =
            ::socket(it->ai_family, it->ai_socktype, it->ai_protocol);
        if (candidate == -1)
            continue;
        const int flags = ::fcntl(candidate, F_GETFL, 0);
        ::fcntl(candidate, F_SETFL, flags | O_NONBLOCK);
        if (::connect(candidate, it->ai_addr, it->ai_addrlen) == 0) {
            fd = candidate;
        } else if (errno == EINPROGRESS) {
            pollfd pfd;
            pfd.fd = candidate;
            pfd.events = POLLOUT;
            pfd.revents = 0;
            int error = 0;
            socklen_t len = sizeof(error);
            if (::poll(&pfd, 1, 10000) > 0
                && ::getsockopt(candidate, SOL_SOCKET, SO_ERROR,
                                &error, &len) == 0
                && error == 0)
                fd = candidate;
        }
        if (fd == -1)
            ::close(candidate);
        else
            ::fcntl(fd, F_SETFL, flags);
    }
    ::freeaddrinfo(results);
    if (fd != -1) {
        sockaddr_storage peer;
        socklen_t peerLength = sizeof(peer);
        if (::getpeername(fd, reinterpret_cast<sockaddr *>(&peer),
                          &peerLength) == 0) {
            char ip[INET6_ADDRSTRLEN] = {};
            quint16 peerPort = 0;
            if (peer.ss_family == AF_INET) {
                const sockaddr_in *v4 =
                    reinterpret_cast<const sockaddr_in *>(&peer);
                ::inet_ntop(AF_INET, &v4->sin_addr, ip, sizeof(ip));
                peerPort = ntohs(v4->sin_port);
            } else if (peer.ss_family == AF_INET6) {
                const sockaddr_in6 *v6 =
                    reinterpret_cast<const sockaddr_in6 *>(&peer);
                ::inet_ntop(AF_INET6, &v6->sin6_addr, ip, sizeof(ip));
                peerPort = ntohs(v6->sin6_port);
            }
            if (peerPort != 0 && ip[0] != '\0') {
                const QMutexLocker lock(&s_telemetryMutex);
                s_telemetryUpstream.insert(
                    QString::fromLatin1(ip) + QLatin1Char(':')
                    + QString::number(peerPort));
            }
        }
    }
    return fd;
}

// Serves one captured connection: read the request head, record the
// request line + normalized host:port, then either refuse (idle mode —
// a 502 keeps TELEM01's fail-fast semantics) or forward (browse mode —
// CONNECT gets a 200 tunnel, plain http gets the verbatim head).
static void telemetryConnection(int fd)
{
    static const char replyBadGateway[] =
        "HTTP/1.1 502 Bad Gateway\r\nContent-Length: 0\r\n"
        "Connection: close\r\n\r\n";
    static const char replyTunnel[] =
        "HTTP/1.1 200 Connection Established\r\n\r\n";

    QByteArray head;
    head.reserve(4096);
    char buffer[8192];
    while (!head.contains("\r\n\r\n") && head.size() < 65536) {
        pollfd pfd;
        pfd.fd = fd;
        pfd.events = POLLIN;
        pfd.revents = 0;
        if (::poll(&pfd, 1, 10000) <= 0) {
            ::close(fd);
            return;
        }
        const ssize_t n = ::recv(fd, buffer, sizeof(buffer), 0);
        if (n <= 0) {
            ::close(fd);
            return;
        }
        head.append(buffer, int(n));
    }
    const int headEnd = int(head.indexOf("\r\n\r\n"));
    const QByteArray requestHead =
        head.left(headEnd == -1 ? head.size() : headEnd + 4);
    const QByteArray extra = head.mid(requestHead.size());

    // Normalize the target: CONNECT carries host:port on the request
    // line, plain-http requests carry it in the absolute URI or the
    // Host header.
    const QList<QByteArray> firstLine =
        requestHead.split('\n').first().simplified().split(' ');
    const bool isConnect = firstLine.count() >= 2
        && firstLine.at(0).toUpper() == "CONNECT";
    QString host;
    quint16 port = 80;
    if (isConnect) {
        const QByteArray target = firstLine.at(1);
        const int colon = int(target.lastIndexOf(':'));
        if (colon != -1) {
            host = QString::fromUtf8(target.left(colon));
            port = target.mid(colon + 1).toUShort();
        } else {
            host = QString::fromUtf8(target);
            port = 443;
        }
    } else if (firstLine.count() >= 2) {
        QByteArray authority = firstLine.at(1);
        if (authority.startsWith("http://"))
            authority = authority.mid(7);
        else if (authority.startsWith("https://"))
            authority = authority.mid(8);
        else
            authority.clear();   // origin-form: Host header below
        authority = authority.left(authority.indexOf('/'));
        if (authority.isEmpty()) {
            for (const QByteArray &line : requestHead.split('\n')) {
                if (line.startsWith("Host:")) {
                    authority = line.mid(5).trimmed();
                    break;
                }
            }
        }
        if (authority.endsWith(":443"))
            port = 443;
        const int colon = int(authority.lastIndexOf(':'));
        if (colon != -1) {
            host = QString::fromUtf8(authority.left(colon));
            port = authority.mid(colon + 1).toUShort();
        } else {
            host = QString::fromUtf8(authority);
        }
    }
    const QString target = host.isEmpty()
        ? QString()
        : host.toLower() + QLatin1Char(':') + QString::number(port);
    telemetryRecord(requestHead, target);

    if (!s_telemetryForward.load() || host.isEmpty()) {
        ::send(fd, replyBadGateway, sizeof(replyBadGateway) - 1,
               MSG_NOSIGNAL);
        ::close(fd);
        return;
    }

    const int upstream = telemetryConnect(host, port);
    if (upstream == -1) {
        ::send(fd, replyBadGateway, sizeof(replyBadGateway) - 1,
               MSG_NOSIGNAL);
        ::close(fd);
        return;
    }
    if (isConnect) {
        ::send(fd, replyTunnel, sizeof(replyTunnel) - 1, MSG_NOSIGNAL);
    } else {
        ::send(upstream, requestHead.constData(),
               size_t(requestHead.size()), MSG_NOSIGNAL);
    }
    if (!extra.isEmpty())
        ::send(upstream, extra.constData(), size_t(extra.size()),
               MSG_NOSIGNAL);
    telemetryRelay(fd, upstream);
}

static void telemetryAcceptLoop(int listenFd)
{
    for (;;) {
        const int fd = ::accept(listenFd, nullptr, nullptr);
        if (fd == -1) {
            if (errno == EINTR)
                continue;
            return;
        }
        std::thread(telemetryConnection, fd).detach();
    }
}

// Binds + listens on an ephemeral loopback port — the shared
// socket prologue behind the smoke fixtures' capture/proxy servers.
// Returns the fd and fills *portOut with the bound port, -1 on
// failure.
static int listenOnLoopback(quint16 *portOut)
{
    const int fd = ::socket(AF_INET, SOCK_STREAM, 0);
    if (fd == -1)
        return -1;
    int one = 1;
    ::setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &one, sizeof(one));
    sockaddr_in address;
    memset(&address, 0, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    if (::bind(fd, reinterpret_cast<sockaddr *>(&address),
               sizeof(address)) != 0
        || ::listen(fd, 32) != 0) {
        ::close(fd);
        return -1;
    }
    sockaddr_in bound;
    socklen_t length = sizeof(bound);
    if (::getsockname(fd, reinterpret_cast<sockaddr *>(&bound),
                      &length) != 0) {
        ::close(fd);
        return -1;
    }
    *portOut = ntohs(bound.sin_port);
    return fd;
}

// Opens the capture proxy: binds + listens on an ephemeral loopback
// port and starts the accept thread.  Returns the port, or 0 on
// failure.
quint16 startTelemetryCapture()
{
    quint16 port = 0;
    const int fd = listenOnLoopback(&port);
    if (fd == -1)
        return 0;
    std::thread(telemetryAcceptLoop, fd).detach();
    return port;
}

// SAFE01: --httpsonly-smoke's answering proxy.  Chromium points at it
// via --proxy-server, so http:// requests to the fake .test hosts
// arrive here in absolute-uri form and CONNECT tunnels arrive for the
// https: half — every target host is recorded (mutex-guarded) so the
// smoke can prove "the refused request never reached the network".
// GETs get a canned 200 (redir.test answers a 302 to postredir.test
// for the redirect-hop case); CONNECTs are accepted then dropped
// mid-handshake — a refused CONNECT surfaces as ERR_TUNNEL_CONNECTION_
// FAILED, which SAFE07 treats as proxy-attributed (not TLS evidence),
// so the fixture must fail the tunnel's TLS handshake itself to stand
// in for a host that genuinely cannot be reached over TLS.
QMutex s_httpOnlyMutex;
QSet<QString> s_httpOnlyGets;
QSet<QString> s_httpOnlyConnects;

static void httpOnlyProxyAcceptLoop(int listenFd)
{
    for (;;) {
        const int fd = ::accept(listenFd, nullptr, nullptr);
        if (fd == -1) {
            if (errno == EINTR)
                continue;
            return;
        }
        QByteArray request;
        char buffer[4096];
        for (;;) {
            pollfd pfd;
            pfd.fd = fd;
            pfd.events = POLLIN;
            const ssize_t n =
                (::poll(&pfd, 1, 3000) > 0)
                    ? ::recv(fd, buffer, sizeof(buffer), 0) : -1;
            if (n <= 0)
                break;
            request.append(buffer, int(n));
            if (request.contains("\r\n\r\n") || request.size() > 16384)
                break;
        }
        const QByteArray firstLine =
            request.left(request.indexOf('\n')).trimmed();
        const QList<QByteArray> parts = firstLine.split(' ');
        const QByteArray target =
            parts.size() > 1 ? parts.at(1).trimmed() : QByteArray();
        QByteArray reply;
        if (firstLine.startsWith("CONNECT ")) {
            const QByteArray host = target.left(target.indexOf(':'));
            {
                const QMutexLocker lock(&s_httpOnlyMutex);
                s_httpOnlyConnects.insert(QString::fromLatin1(host));
            }
            // Complete the tunnel, read/discard the TLS ClientHello,
            // then close — the client sees ERR_CONNECTION_CLOSED/RESET
            // during the handshake, the failure class that still
            // justifies a downgrade mark.
            ::send(fd, "HTTP/1.1 200 Connection Established\r\n\r\n",
                   39, MSG_NOSIGNAL);
            pollfd hello;
            hello.fd = fd;
            hello.events = POLLIN;
            if (::poll(&hello, 1, 1000) > 0)
                ::recv(fd, buffer, sizeof(buffer), 0);
            ::close(fd);
            continue;
        }
        {
            const QString host =
                QUrl(QString::fromUtf8(target)).host();
            {
                const QMutexLocker lock(&s_httpOnlyMutex);
                s_httpOnlyGets.insert(host);
            }
            if (host == QLatin1String("redir.test")) {
                reply = "HTTP/1.1 302 Found\r\n"
                        "Location: http://postredir.test/redir-land\r\n"
                        "Content-Length: 0\r\nConnection: close\r\n\r\n";
            } else {
                const QByteArray body =
                    QByteArrayLiteral("<html><body>httpsonly-served:")
                    + host.toUtf8() + QByteArrayLiteral("</body></html>");
                reply = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n"
                        "Content-Length: "
                    + QByteArray::number(body.size())
                    + "\r\nConnection: close\r\n\r\n" + body;
            }
        }
        ::send(fd, reply.constData(), size_t(reply.size()), MSG_NOSIGNAL);
        ::close(fd);
    }
}

quint16 startHttpOnlyProxy()
{
    quint16 port = 0;
    const int fd = listenOnLoopback(&port);
    if (fd == -1)
        return 0;
    std::thread(httpOnlyProxyAcceptLoop, fd).detach();
    return port;
}
#endif

// ---- shared --*-smoke fixture vocabulary (CA13) -------------------
//
// The smoke legs used to carry per-leg copies of these shapes — the
// first-write-wins PASS/FAIL reporter, the canned HTTP reply, the
// loopback QTcpServer prologue, and the 50 ms pollUntil skeleton.
// They are test-only plumbing; keep them in one place.

// The leg's single-shot reporter: first call wins, prints
// "<leg>: PASS|FAIL <why>" and exits with the matching status.
static std::function<void(bool, const QString &)>
smokeFinish(BrowserApplication &application, const char *leg,
            const std::shared_ptr<bool> &done)
{
    return [&application, done, leg](bool pass, const QString &why) {
        if (*done)
            return;
        *done = true;
        qInfo().noquote() << leg << (pass ? "PASS" : "FAIL") << why;
        application.exit(pass ? 0 : 1);
    };
}

// The canned one-shot HTTP reply every static fixture writes.
static void smokeRespond(QTcpSocket *client, const QByteArray &mime,
                         const QByteArray &body)
{
    client->write("HTTP/1.1 200 OK\r\nContent-Type: " + mime
                  + "\r\nContent-Length: "
                  + QByteArray::number(body.size())
                  + "\r\nConnection: close\r\n\r\n" + body);
    client->disconnectFromHost();
}

// The fixture-server prologue: a QTcpServer parented to the app,
// bound to an ephemeral loopback port — nullptr after reporting
// through `finish` on listen failure.
static QTcpServer *smokeServer(
    BrowserApplication &application,
    const std::function<void(bool, const QString &)> &finish)
{
    QTcpServer *server = new QTcpServer(&application);
    if (!server->listen(QHostAddress::LocalHost)) {
        finish(false, QStringLiteral("listen: %1")
                          .arg(server->errorString()));
        return nullptr;
    }
    return server;
}

// The pollUntil skeleton — check the condition every 50 ms; the
// first of (condition true, maxTicks elapsed) decides the verdict.
void smokePollUntil(const std::function<bool()> &condition,
                           const std::function<void(bool)> &finished,
                           int maxTicks)
{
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
}

#if defined(Q_OS_LINUX)
// TELEM01: the capture proxy only sees proxy-aware traffic — raw UDP
// (QUIC, DNS) and any accidental direct connect would slip past it.
// /proc/net holds the connection table; matching remote endpoints
// against the socket inodes held by this process tree attributes them
// to us without flagging unrelated box traffic.
QSet<QString> processRemoteEndpoints()
{
    QSet<qint64> pids;
    pids.insert(QCoreApplication::applicationPid());
    // Descendants (QtWebEngineProcess tree): /proc/<pid>/stat carries
    // ppid right after the last ')' — comm may contain spaces but no
    // closing paren.
    bool grew = true;
    while (grew) {
        grew = false;
        const QStringList procs = QDir(QLatin1String("/proc")).entryList(
            QDir::Dirs | QDir::NoDotAndDotDot);
        for (const QString &entry : procs) {
            bool isPid = false;
            const qint64 pid = entry.toLongLong(&isPid);
            if (!isPid || pids.contains(pid))
                continue;
            QFile statFile(QLatin1String("/proc/") + entry
                           + QLatin1String("/stat"));
            if (!statFile.open(QIODevice::ReadOnly))
                continue;
            const QByteArray stat = statFile.readAll();
            const int paren = int(stat.lastIndexOf(')'));
            if (paren == -1)
                continue;
            const QList<QByteArray> fields =
                stat.mid(paren + 1).simplified().split(' ');
            // fields[0] = state, fields[1] = ppid
            if (fields.count() > 1
                && pids.contains(fields.at(1).toLongLong())) {
                pids.insert(pid);
                grew = true;
            }
        }
    }

    QSet<QString> inodes;
    for (qint64 pid : pids) {
        const QDir fdDir(QStringLiteral("/proc/%1/fd").arg(pid));
        const QFileInfoList entries = fdDir.entryInfoList(
            QDir::AllEntries | QDir::NoDotAndDotDot | QDir::System);
        for (const QFileInfo &info : entries) {
            const QString target = info.symLinkTarget();
            if (target.startsWith(QLatin1String("socket:[")))
                inodes.insert(
                    target.mid(8, target.size() - 9));
        }
    }
    if (inodes.isEmpty())
        return QSet<QString>();

    QSet<QString> endpoints;
    static const char *const tables[] = { "tcp", "tcp6", "udp", "udp6" };
    for (const char *table : tables) {
        QFile file(QLatin1String("/proc/net/")
                   + QLatin1String(table));
        if (!file.open(QIODevice::ReadOnly))
            continue;
        const QList<QByteArray> lines = file.readAll().split('\n');
        for (int i = 1; i < lines.count(); ++i) {
            const QList<QByteArray> fields =
                lines.at(i).simplified().split(' ');
            // sl local_address rem_address st tx_queue... inode (index 9)
            if (fields.count() < 10
                || !inodes.contains(
                    QString::fromLatin1(fields.at(9))))
                continue;
            const QByteArray remote = fields.at(2);
            const int colon = int(remote.indexOf(':'));
            if (colon == -1)
                continue;
            bool ok = false;
            const quint16 port =
                remote.mid(colon + 1).toUShort(&ok, 16);
            if (!ok || port == 0)
                continue;
            // Each 8-hex-digit word is a 32-bit field printed
            // little-endian; reversing its bytes yields network order.
            const QByteArray hexAddr = remote.left(colon);
            QByteArray addr;
            for (int w = 0; w + 8 <= hexAddr.size(); w += 8) {
                for (int b = 6; b >= 0; b -= 2)
                    addr.append(
                        QByteArray::fromHex(hexAddr.mid(w + b, 2)).at(0));
            }
            QHostAddress host;
            if (addr.size() == 4) {
                host = QHostAddress(qFromBigEndian<quint32>(
                    reinterpret_cast<const uchar *>(addr.constData())));
            } else if (addr.size() == 16) {
                Q_IPV6ADDR ip6;
                memcpy(&ip6, addr.constData(), 16);
                host = QHostAddress(ip6);
            }
            if (host.isNull() || host.isLoopback())
                continue;
            endpoints.insert(host.toString() + QLatin1Char(':')
                             + QString::number(port));
        }
    }
    return endpoints;
}
#endif

// SEC15: --browseraudit-smoke drives the full browseraudit.com suite
// against the real browsing profile and writes every test's outcome
// to a JSON file for the .devin/SEC15-browseraudit.md baseline report.
// --browseraudit-bare swaps in a fresh unnamed off-the-record profile
// and a plain QWebEngineView — no CookieJar filter, request
// interceptor or WebPage navigation policy — so app-layer effects
// surface as divergences between the two captures.
//
// The injected capture wraps browserAuditTestFramework.start(): the
// suite's own runner (run.js) is fetched over the network only after
// the framework script has executed, so a 5ms in-page poller is
// guaranteed to install the wrapper first.  sendresults=false keeps
// the results local — nothing is posted back to the site.  The flag
// hits the live site and takes minutes, so it is deliberately absent
// from check-coverage's SMOKE_FLAGS.
static const char kBrowserAuditCaptureJs[] = R"JS(
(function () {
    var categoryPath = [];
    var poll = setInterval(function () {
        var framework = window.browserAuditTestFramework;
        if (!framework || framework.__arktosWrapped)
            return;
        var realStart = framework.start;
        framework.start = function (callbacks) {
            var onStartCategory = callbacks.startCategory;
            var onEndCategory = callbacks.endCategory;
            var onEndTest = callbacks.endTest;
            var onEndSuite = callbacks.endSuite;
            callbacks.startCategory = function () {
                categoryPath.push(this.id + "|" + String(this.title));
                if (onStartCategory)
                    return onStartCategory.apply(this, arguments);
            };
            callbacks.endCategory = function () {
                categoryPath.pop();
                if (onEndCategory)
                    return onEndCategory.apply(this, arguments);
            };
            callbacks.endTest = function (duration, result) {
                (window.__arktosResults = window.__arktosResults || [])
                    .push({
                        id: this.id,
                        title: String(this.title),
                        behaviour: String(this.behaviour),
                        outcome: String(result[0]),
                        reason: String(result[1] || ""),
                        duration: duration,
                        categories: categoryPath.slice()
                    });
                if (onEndTest)
                    return onEndTest.apply(this, arguments);
            };
            callbacks.endSuite = function (result) {
                window.__arktosSummary = result;
                window.__arktosDone = true;
                if (onEndSuite)
                    return onEndSuite.apply(this, arguments);
            };
            return realStart.call(this, callbacks);
        };
        framework.__arktosWrapped = true;
        clearInterval(poll);
    }, 5);
    // The suite scripts arrive via network fetch after
    // DOMContentLoaded; ten minutes is generous, and the C++ watchdog
    // ends the run regardless.
    setTimeout(function () { clearInterval(poll); }, 600000);
})();
)JS";

int browserAuditSmoke(BrowserApplication &application,
                             WebView *appView, bool bare)
{
    const QString mode = bare ? QStringLiteral("bare")
                              : QStringLiteral("app");
    const QString outPath = qEnvironmentVariable(
        "ARKTOS_AUDIT_OUT",
        QStringLiteral("/tmp/browseraudit-%1.json").arg(mode));

    QWebEngineView *view = appView;
    if (bare) {
        // An unnamed profile is off-the-record — no persisted cookies,
        // cache or storage — and prepareProfile() never sees it, so no
        // app services reach this page: the bare-engine baseline.
        QWebEngineProfile *profile = new QWebEngineProfile(&application);
        QWebEngineView *bareView = nullptr;

        // SEC15 bisection aid: ARKTOS_AUDIT_WIRE=<csv> applies selected
        // pieces of prepareProfile()/WebPage wiring onto the OTR profile
        // so a divergent result can be attributed to one component.
        // Values: settings cookies interceptor extensions webpage webview
        // Modifier: noinject (with webview) disables the page's armed
        // DocumentReady scripts so scheduleRulesOnPage()/scheduleOnPage()
        // never inject.  Modifier: contained (without webview) puts the
        // plain view inside a shown QMainWindow like the webview wire
        // does, to separate widget-hierarchy effects from WebView
        // wiring.  Modifier: bar (without webview) adds a hidden child
        // widget like WebView's ScriptBlockInfoBar, to test whether a
        // child widget alone affects paint-gated resource loads.
        const QStringList wire = qEnvironmentVariable("ARKTOS_AUDIT_WIRE")
            .split(QLatin1Char(','), Qt::SkipEmptyParts);
        if (wire.contains(QLatin1String("settings")))
            BrowserProfile::applySettings(profile);
        if (wire.contains(QLatin1String("cookies")))
            CookieJar::instance(profile);
        if (wire.contains(QLatin1String("interceptor")))
            profile->setUrlRequestInterceptor(new PrivacyRequestInterceptor(
                AdBlockManager::instance()->network(), profile));
        if (wire.contains(QLatin1String("extensions")))
            ExtensionManager::instance()->installOnProfile(profile);
        // webview adds the WebView/WebPage-level per-document scripts
        // (adblock cosmetic injection + autofill attach) that a plain
        // QWebEngineView+QWebEnginePage pairing never runs — SEC16
        // moved them off loadFinished into DocumentReady user scripts.
        if (wire.contains(QLatin1String("webview"))) {
            auto *container = new QMainWindow;
            WebView *webView = new WebView(profile, container);
            container->setCentralWidget(webView);
            container->resize(1024, 768);
            container->show();
            if (wire.contains(QLatin1String("noinject")))
                webView->webPage()->setInjectedScriptsEnabled(false);
            view = webView;
        } else {
            bareView = new QWebEngineView;
            if (wire.contains(QLatin1String("webpage")))
                bareView->setPage(new WebPage(profile, bareView));
            else {
                // PRIV07 bookkeeping — this leg runs on its own
                // throwaway OTR profile, not the shared private one,
                // so the tracker is a no-op; the contract still holds.
                QWebEnginePage *wirePage = new QWebEnginePage(profile, bareView);
                BrowserProfile::trackPrivateProfilePage(wirePage);
                bareView->setPage(wirePage);
            }
            // noinject disarms the page's own DocumentReady scripts so
            // the autofill/cosmetic wires below can re-arm a single
            // script in isolation.
            if (wire.contains(QLatin1String("noinject"))) {
                WebPage *wp = qobject_cast<WebPage*>(bareView->page());
                if (wp)
                    wp->setInjectedScriptsEnabled(false);
            }
            if (wire.contains(QLatin1String("autofill"))) {
                // Run the autofill half alone on the plain view —
                // arms the qwebchannel.js+autofill.js bundle at each
                // commit like WebPage::schedulePageScripts does.
                WebPage *wp = qobject_cast<WebPage*>(bareView->page());
                if (wp)
                    QObject::connect(wp,
                        &QWebEnginePage::urlChanged, bareView,
                        [wp](const QUrl &url) {
                            AutoFillManager::instance()
                                ->scheduleOnPage(
                                    WebEnginePageAdapter::forPage(wp), url);
                        });
            }
            if (wire.contains(QLatin1String("cosmetic"))) {
                // Run the adblock half alone on the plain view —
                // arms the cosmetic payload per commit like
                // WebPage::schedulePageScripts does.
                WebPage *wp = qobject_cast<WebPage*>(bareView->page());
                if (wp)
                    QObject::connect(wp,
                        &QWebEnginePage::urlChanged, bareView,
                        [wp](const QUrl &url) {
                            AdBlockManager::instance()->page()
                                ->scheduleRulesOnPage(
                                    WebEnginePageAdapter::forPage(wp), url);
                        });
            }
            if (wire.contains(QLatin1String("bar"))) {
                // Stand-in for the ScriptBlockInfoBar child that
                // WebView::init always creates — an extra child widget
                // over the render surface, even hidden.
                auto *standin = new QFrame(bareView);
                standin->setObjectName(
                    QLatin1String("scriptBlockInfoBar"));
                standin->hide();
            }
            // An unshown page is treated as hidden and Chromium
            // throttles its timers, which would stall the suite.
            if (wire.contains(QLatin1String("contained"))) {
                auto *container = new QMainWindow;
                container->setCentralWidget(bareView);
                container->resize(1024, 768);
                container->show();
            } else {
                bareView->resize(1024, 768);
                bareView->show();
            }
            view = bareView;
        }
    } else {
        // The smoke dispatch returns before main()'s window.show() —
        // show the stub window so the page is not treated as hidden.
        view->window()->show();
    }

    Engine::Page *enginePage =
        WebEnginePageAdapter::forPage(view->page());
    enginePage->insertScript(Engine::Script{
        QStringLiteral("arktos-browseraudit-capture"),
        QString::fromUtf8(kBrowserAuditCaptureJs),
        Engine::InjectionPoint::DocumentCreation,
        0 /* main world */, false });

    const QUrl suiteUrl(qEnvironmentVariable("ARKTOS_AUDIT_URL",
        QStringLiteral("https://browseraudit.com/test"
                       "?categories=*&sendresults=false")));
    qInfo() << "browseraudit-smoke: mode" << mode << "loading"
            << suiteUrl << "->" << outPath;
    view->load(suiteUrl);

    auto *progress = new int(-1);
    auto *finished = new bool(false);
    QTimer *poller = new QTimer(&application);
    poller->setInterval(2000);
    QObject::connect(poller, &QTimer::timeout, &application,
                     // NOTE: the explicit &application looks unused here
                     // but is load-bearing — the nested lambdas below
                     // capture it by reference off this frame; without
                     // it their [=] falls back to copying a QObject.
                     [=, &application]() {
        if (*finished)
            return;
        enginePage->runJavaScript(
            QStringLiteral("JSON.stringify({"
                           "done: window.__arktosDone === true,"
                           " n: (window.__arktosResults || []).length,"
                           " fw: typeof browserAuditTestFramework,"
                           " wrapped: !!(window.browserAuditTestFramework"
                           "            && browserAuditTestFramework"
                           "                  .__arktosWrapped),"
                           " ui: typeof browserAuditUI,"
                           " rs: document.readyState})"),
            [=, &application](const QVariant &status) {
                const QJsonObject state = QJsonDocument::fromJson(
                    status.toString().toUtf8()).object();
                const int count =
                    state.value(QLatin1String("n")).toInt(-1);
                if (!state.value(QLatin1String("done")).toBool()) {
                    static int heartbeat = 0;
                    if (count != *progress || ++heartbeat % 15 == 0) {
                        *progress = count;
                        qInfo() << "browseraudit-smoke: progress" << count
                                << "of 431 tests -" << status.toString();
                    }
                    return;
                }
                *finished = true;
                enginePage->runJavaScript(
                    QStringLiteral("JSON.stringify({"
                                   "userAgent: navigator.userAgent,"
                                   "summary: window.__arktosSummary || null,"
                                   "results: window.__arktosResults || []})"),
                    [=, &application](const QVariant &payload) {
                        const QByteArray json =
                            payload.toString().toUtf8();
                        QJsonParseError parseError;
                        const QJsonDocument doc =
                            QJsonDocument::fromJson(json, &parseError);
                        if (parseError.error != QJsonParseError::NoError) {
                            qInfo() << "browseraudit-smoke: FAIL"
                                    << "(capture parse:"
                                    << parseError.errorString()
                                    << ")";
                            application.exit(3);
                            return;
                        }
                        QJsonObject envelope = doc.object();
                        envelope.insert(QStringLiteral("profile"), mode);
                        envelope.insert(
                            QStringLiteral("chromiumVersion"),
                            QLatin1String(qWebEngineChromiumVersion()));
                        QFile out(outPath);
                        if (!out.open(QIODevice::WriteOnly)) {
                            qInfo() << "browseraudit-smoke: FAIL (cannot"
                                       " write" << outPath << ")";
                            application.exit(3);
                            return;
                        }
                        out.write(QJsonDocument(envelope).toJson());
                        const QJsonArray results =
                            envelope.value(QLatin1String("results"))
                                .toArray();
                        int pass = 0, warning = 0, critical = 0,
                            skip = 0;
                        for (const QJsonValue &value : results) {
                            const QString outcome = value.toObject()
                                .value(QLatin1String("outcome"))
                                .toString();
                            if (outcome == QLatin1String("pass"))
                                ++pass;
                            else if (outcome == QLatin1String("warning"))
                                ++warning;
                            else if (outcome == QLatin1String("critical"))
                                ++critical;
                            else
                                ++skip;
                        }
                        qInfo() << "browseraudit-smoke: DONE" << mode
                                << "-" << results.count() << "tests:"
                                << pass << "pass" << warning
                                << "warning" << critical << "critical"
                                << skip << "skip ->" << outPath;
                        application.exit(0);
                    });
            });
    });
    poller->start();

    int timeoutMs = qEnvironmentVariableIntValue("ARKTOS_AUDIT_TIMEOUT_MS");
    if (timeoutMs <= 0)
        timeoutMs = 30 * 60 * 1000;
    QTimer::singleShot(timeoutMs, &application, [&application]() {
        qInfo() << "browseraudit-smoke: FAIL (timeout)";
        application.exit(2);
    });

    return application.exec();
}

// ANON01: --anon-smoke loads the ipduh.com privacy test
// (https://ipduh.com/anonymity-check/ redirects to /privacy-test/) on
// the real browsing profile, waits for the page's own async probes to
// settle — the DNS-resolver identification (azax'/ms/ds/' polls), the
// response-header anomaly scan, the JS system-info table (doa24), font
// enumeration and the storage/cookie readbacks — then dumps the
// rendered report sections plus a set of direct JS probes (navigator,
// timezone, an RTCPeerConnection ICE-gather to verify LEAK01's armed
// WebRTC policy) to a JSON file for .devin/ANON01-report.md.  The flag
// hits a live site so it stays out of check-coverage's SMOKE_FLAGS,
// same as --browseraudit-smoke.
static const char kAnonIceProbeJs[] = R"JS(
(function () {
    window.__arktosIce = { done: false, candidates: [], error: null };
    window.addEventListener('load', function () {
        try {
            if (typeof RTCPeerConnection !== 'function') {
                window.__arktosIce.error = 'RTCPeerConnection unavailable';
                window.__arktosIce.done = true;
                return;
            }
            var pc = new RTCPeerConnection({ iceServers: [] });
            pc.onicecandidate = function (event) {
                if (event.candidate)
                    window.__arktosIce.candidates.push(
                        String(event.candidate.candidate));
            };
            pc.createDataChannel('x');
            pc.createOffer().then(function (offer) {
                return pc.setLocalDescription(offer);
            });
            setTimeout(function () {
                window.__arktosIce.done = true;
                try { pc.close(); } catch (e) {}
            }, 4000);
        } catch (e) {
            window.__arktosIce.error = String(e);
            window.__arktosIce.done = true;
        }
    });
})();
)JS";

static const char kAnonExtractJs[] = R"JS(
(function () {
    function text(id) {
        var el = document.getElementById(id);
        return el ? el.innerText : null;
    }
    var ids = ['loc_chk', 'doa24', 'srvdiv1', 'srvdiv2', 'srvdiv3',
               'hdrs_ph', 'js_http_headers', 'htm_response',
               'anmls_plchldr', 'local_storage', 'session_storage',
               'cookie_test', 'det_fonts', 'js_show_cookies', 'duhbot'];
    var sections = {};
    for (var i = 0; i < ids.length; ++i)
        sections[ids[i]] = text(ids[i]);
    var body = document.body ? document.body.innerText : '';
    return JSON.stringify({
        url: location.href,
        title: document.title,
        readyState: document.readyState,
        sections: sections,
        body: body.length > 200000 ? body.slice(0, 200000) : body,
        probes: {
            userAgent: navigator.userAgent,
            platform: navigator.platform,
            languages: navigator.languages,
            language: navigator.language,
            hardwareConcurrency: navigator.hardwareConcurrency,
            deviceMemory: navigator.deviceMemory,
            timezone: Intl.DateTimeFormat().resolvedOptions()
                         .timeZone,
            timezoneOffset: new Date().getTimezoneOffset(),
            webdriver: navigator.webdriver,
            cookiesEnabled: navigator.cookieEnabled,
            doNotTrack: navigator.doNotTrack,
            plugins: navigator.plugins.length,
            mimeTypes: navigator.mimeTypes.length,
            historyLength: history.length,
            screen: { w: screen.width, h: screen.height,
                      dpr: window.devicePixelRatio },
            ice: window.__arktosIce || null
        }
    });
})()
)JS";

static const char kAnonSettleJs[] = R"JS(
JSON.stringify({
    ice: !!(window.__arktosIce && window.__arktosIce.done),
    dns: ['srvdiv1', 'srvdiv2', 'srvdiv3'].filter(function (id) {
        var el = document.getElementById(id);
        return el && el.innerText.trim().length > 0;
    }).length,
    doa: !!(document.getElementById('doa24')
            && document.getElementById('doa24').innerText
                       .trim().length > 0),
    fonts: !!(document.getElementById('det_fonts')
              && document.getElementById('det_fonts').innerText
                         .trim().length > 0),
    hdrs: !!(document.getElementById('js_http_headers')
             && document.getElementById('js_http_headers').innerText
                        .trim().length > 0),
    rs: document.readyState
})
)JS";

int anonSmoke(BrowserApplication &application, WebView *view)
{
    const QString outPath = qEnvironmentVariable(
        "ARKTOS_ANON_OUT",
        QStringLiteral("/tmp/anon-check.json"));

    view->window()->resize(1024, 768);
    view->window()->show();

    view->enginePage()->insertScript(Engine::Script{
        QStringLiteral("arktos-anon-ice-probe"),
        QString::fromUtf8(kAnonIceProbeJs),
        Engine::InjectionPoint::DocumentCreation,
        0 /* main world */, false });

    const QUrl target(qEnvironmentVariable("ARKTOS_ANON_URL",
        QStringLiteral("https://ipduh.com/privacy-test/")));
    qInfo() << "anon-smoke: loading" << target << "->" << outPath;

    auto *loaded = new bool(false);
    QObject::connect(view, &QWebEngineView::loadFinished,
                     &application, [loaded](bool ok) {
        *loaded = ok;
    });
    view->load(target);

    // Settle poll: the DNS-resolver readouts, header anomaly scan and
    // font/storage probes all fill in asynchronously after load —
    // extract once they look populated, or when the generous deadline
    // passes (a stalled probe must not lose the rest of the report).
    const QElapsedTimer deadline = [] {
        QElapsedTimer timer;
        timer.start();
        return timer;
    }();
    int settleMs = qEnvironmentVariableIntValue("ARKTOS_ANON_SETTLE_MS");
    if (settleMs <= 0)
        settleMs = 60 * 1000;

    auto *poller = new QTimer(&application);
    poller->setInterval(1500);
    QObject::connect(poller, &QTimer::timeout, &application,
                     // NOTE: the explicit &application looks unused here
                     // but is load-bearing — the nested lambdas below
                     // capture it by reference off this frame; without
                     // it their [=] falls back to copying a QObject.
                     [=, &application]() {
        if (!*loaded || deadline.elapsed() > settleMs)
            return;
        view->enginePage()->runJavaScript(
            QString::fromUtf8(kAnonSettleJs),
            [=, &application](const QVariant &status) {
                const QJsonObject state = QJsonDocument::fromJson(
                    status.toString().toUtf8()).object();
                const int dns = state.value(QLatin1String("dns"))
                                    .toInt();
                const bool settled =
                    state.value(QLatin1String("ice")).toBool()
                    && state.value(QLatin1String("doa")).toBool()
                    && state.value(QLatin1String("hdrs")).toBool()
                    && dns > 0;
                const bool giveUp = deadline.elapsed() > 30000;
                if (!settled && !giveUp) {
                    qInfo() << "anon-smoke: waiting" << status.toString();
                    return;
                }
                poller->stop();
                view->enginePage()->runJavaScript(
                    QString::fromUtf8(kAnonExtractJs),
                    [=, &application](const QVariant &payload) {
                        const QByteArray json =
                            payload.toString().toUtf8();
                        QJsonParseError parseError;
                        QJsonObject envelope = QJsonDocument::fromJson(
                            json, &parseError).object();
                        if (parseError.error
                                != QJsonParseError::NoError) {
                            qInfo() << "anon-smoke: FAIL (extract parse:"
                                    << parseError.errorString() << ")";
                            application.exit(3);
                            return;
                        }
                        // Record the effective privacy posture so the
                        // report ties each flagged item to the setting
                        // that covers it.
                        const ProfileSettings settings;
                        QJsonObject posture;
                        static const char *const keys[] = {
                            "privacy/webrtcIpProtection",
                            "privacy/secureDnsMode",
                            "privacy/secureDnsServer",
                            "privacy/httpsFirst",
                            "privacy/trimReferer",
                            "privacy/refererPolicy",
                            "privacy/blockThirdPartyCookies",
                            "privacy/reportUtcTimezone",
                            "privacy/normalizeAcceptLanguage",
                            "privacy/tlsStrictCiphers",
                            "privacy/securityLevel",
                        };
                        for (const char *key : keys)
                            posture.insert(QLatin1String(key),
                                settings.value(QLatin1String(key))
                                    .toJsonValue());
                        envelope.insert(QStringLiteral("settings"),
                                        posture);
                        envelope.insert(
                            QStringLiteral("chromiumVersion"),
                            QLatin1String(
                                qWebEngineChromiumVersion()));
                        QFile out(outPath);
                        if (!out.open(QIODevice::WriteOnly)) {
                            qInfo() << "anon-smoke: FAIL (cannot write"
                                    << outPath << ")";
                            application.exit(3);
                            return;
                        }
                        out.write(QJsonDocument(envelope).toJson());
                        qInfo() << "anon-smoke: DONE dns=" << dns
                                << "settled=" << settled
                                << "->" << outPath;
                        application.exit(0);
                    });
            });
    });
    poller->start();

    int timeoutMs = qEnvironmentVariableIntValue("ARKTOS_ANON_TIMEOUT_MS");
    if (timeoutMs <= 0)
        timeoutMs = 3 * 60 * 1000;
    QTimer::singleShot(timeoutMs, &application, [&application]() {
        qInfo() << "anon-smoke: FAIL (timeout)";
        application.exit(2);
    });

    return application.exec();
}

// BADSSL02: --badssl-smoke drives the badssl.com front-page test
// matrix against the real browsing profile (CookieJar filter,
// PrivacyRequestInterceptor, WebPage navigation policy, cert-error
// and HTTPS-Only interstitials — the full app wiring) and records a
// per-case outcome for .devin/BADSSL01-report.md.  This is a
// measurement harness only: it loads each case url, observes which
// of the app's block/interstitial paths fired or whether the page
// committed, and writes JSON.  The case table is transcribed from
// https://badssl.com/ (fetched 2026-10-09) — each link's class
// attribute is the site's own expectation: "bad" should not load,
// "dubious" is allowed-but-should-warn, "good" must load.
//
// Per-case observation points:
//   - WebPage::certificateErrorInterstitial  -> SEC06 interstitial
//   - WebPage::httpOnlyInterstitial          -> SAFE01 warning
//   - loadingChanged(LoadFailedStatus)       -> engine block/failure
//   - urlChanged                             -> redirect/upgrade chain
//   - loadFinished + a short settle debounce -> then a DOM probe
//     (title, footer text, image naturalWidths, body background) so
//     mixed-content pages self-report whether insecure subresources
//     actually ran/loaded.
//
// Environment:
//   ARKTOS_BADSSL_OUT        output path (default /tmp/badssl.json)
//   ARKTOS_BADSSL_ONLY       substring filter on the case name —
//                           BADSSL03 re-runs a single fixed case with
//                           e.g. ARKTOS_BADSSL_ONLY=revoked
//   ARKTOS_BADSSL_TIMEOUT_MS per-case budget (default 30000)
struct BadSslCase {
    const char *group;
    const char *name;
    const char *url;
    const char *expect;
};

static const BadSslCase kBadSslCases[] = {
    // certificate
    { "certificate", "expired",          "https://expired.badssl.com/",          "bad" },
    { "certificate", "wrong.host",       "https://wrong.host.badssl.com/",       "bad" },
    { "certificate", "self-signed",      "https://self-signed.badssl.com/",      "bad" },
    { "certificate", "untrusted-root",   "https://untrusted-root.badssl.com/",   "bad" },
    { "certificate", "revoked",          "https://revoked.badssl.com/",          "bad" },
    { "certificate", "pinning-test",     "https://pinning-test.badssl.com/",     "bad" },
    { "certificate", "no-common-name",   "https://no-common-name.badssl.com/",   "dubious" },
    { "certificate", "no-subject",       "https://no-subject.badssl.com/",       "dubious" },
    { "certificate", "incomplete-chain", "https://incomplete-chain.badssl.com/", "dubious" },
    { "certificate", "sha256",           "https://sha256.badssl.com/",           "good" },
    { "certificate", "sha384",           "https://sha384.badssl.com/",           "good" },
    { "certificate", "sha512",           "https://sha512.badssl.com/",           "good" },
    { "certificate", "1000-sans",        "https://1000-sans.badssl.com/",        "good" },
    { "certificate", "10000-sans",       "https://10000-sans.badssl.com/",       "good" },
    { "certificate", "ecc256",           "https://ecc256.badssl.com/",           "good" },
    { "certificate", "ecc384",           "https://ecc384.badssl.com/",           "good" },
    { "certificate", "rsa2048",          "https://rsa2048.badssl.com/",          "good" },
    { "certificate", "rsa4096",          "https://rsa4096.badssl.com/",          "good" },
    { "certificate", "rsa8192",          "https://rsa8192.badssl.com/",          "dubious" },
    { "certificate", "extended-validation", "https://extended-validation.badssl.com/", "good" },
    // client-certificate
    { "client-certificate", "client",              "https://client.badssl.com/",              "good" },
    { "client-certificate", "client-cert-missing", "https://client-cert-missing.badssl.com/", "bad" },
    // mixed-content
    { "mixed-content", "mixed-script",  "https://mixed-script.badssl.com/",  "bad" },
    { "mixed-content", "very",          "https://very.badssl.com/",          "bad" },
    { "mixed-content", "mixed",         "https://mixed.badssl.com/",         "dubious" },
    { "mixed-content", "mixed-favicon", "https://mixed-favicon.badssl.com/", "dubious" },
    { "mixed-content", "mixed-form",    "https://mixed-form.badssl.com/",    "dubious" },
    // http
    { "http", "http",               "http://http.badssl.com/",               "bad" },
    { "http", "http-textarea",      "http://http-textarea.badssl.com/",      "bad" },
    { "http", "http-password",      "http://http-password.badssl.com/",      "bad" },
    { "http", "http-login",         "http://http-login.badssl.com/",         "bad" },
    { "http", "http-dynamic-login", "http://http-dynamic-login.badssl.com/", "bad" },
    { "http", "http-credit-card",   "http://http-credit-card.badssl.com/",   "bad" },
    // cipher-suite
    { "cipher-suite", "cbc",                  "https://cbc.badssl.com/",                  "dubious" },
    { "cipher-suite", "rc4-md5",              "https://rc4-md5.badssl.com/",              "bad" },
    { "cipher-suite", "rc4",                  "https://rc4.badssl.com/",                  "bad" },
    { "cipher-suite", "3des",                 "https://3des.badssl.com/",                 "bad" },
    { "cipher-suite", "null",                 "https://null.badssl.com/",                 "bad" },
    { "cipher-suite", "mozilla-old",          "https://mozilla-old.badssl.com/",          "bad" },
    { "cipher-suite", "mozilla-intermediate", "https://mozilla-intermediate.badssl.com/", "dubious" },
    { "cipher-suite", "mozilla-modern",       "https://mozilla-modern.badssl.com/",       "good" },
    // key-exchange
    { "key-exchange", "dh480",            "https://dh480.badssl.com/",            "bad" },
    { "key-exchange", "dh512",            "https://dh512.badssl.com/",            "bad" },
    { "key-exchange", "dh1024",           "https://dh1024.badssl.com/",           "bad" },
    { "key-exchange", "dh2048",           "https://dh2048.badssl.com/",           "dubious" },
    { "key-exchange", "dh-small-subgroup", "https://dh-small-subgroup.badssl.com/", "bad" },
    { "key-exchange", "dh-composite",     "https://dh-composite.badssl.com/",     "bad" },
    { "key-exchange", "static-rsa",       "https://static-rsa.badssl.com/",       "dubious" },
    // protocol
    { "protocol", "tls-v1-0", "https://tls-v1-0.badssl.com:1010/", "dubious" },
    { "protocol", "tls-v1-1", "https://tls-v1-1.badssl.com:1011/", "dubious" },
    { "protocol", "tls-v1-2", "https://tls-v1-2.badssl.com:1012/", "good" },
    // certificate-transparency
    { "certificate-transparency", "no-sct", "https://no-sct.badssl.com/", "bad" },
    // upgrade
    { "upgrade", "hsts",                      "https://hsts.badssl.com/",                      "good" },
    { "upgrade", "upgrade",                   "https://upgrade.badssl.com/",                   "good" },
    { "upgrade", "preloaded-hsts",            "https://preloaded-hsts.badssl.com/",            "good" },
    { "upgrade", "subdomain.preloaded-hsts",  "https://subdomain.preloaded-hsts.badssl.com/",  "bad" },
    { "upgrade", "https-everywhere",          "https://https-everywhere.badssl.com/",          "good" },
    // ui
    { "ui", "spoofed-favicon", "https://spoofed-favicon.badssl.com/", "dubious" },
    { "ui", "lock-title",      "https://lock-title.badssl.com/",      "dubious" },
    { "ui", "long-extended-subdomain-name", "https://long-extended-subdomain-name-containing-many-letters-and-dashes.badssl.com/", "good" },
    { "ui", "longextendedsubdomain",        "https://longextendedsubdomainnamewithoutdashesinordertotestwordwrapping.badssl.com/", "good" },
    // known-bad
    { "known-bad", "superfish",           "https://superfish.badssl.com/",           "bad" },
    { "known-bad", "edellroot",           "https://edellroot.badssl.com/",           "bad" },
    { "known-bad", "dsdtestprovider",     "https://dsdtestprovider.badssl.com/",     "bad" },
    { "known-bad", "preact-cli",          "https://preact-cli.badssl.com/",          "bad" },
    { "known-bad", "webpack-dev-server",  "https://webpack-dev-server.badssl.com/",  "bad" },
    // chrome
    { "chrome", "captive-portal", "https://captive-portal.badssl.com/", "bad" },
    { "chrome", "mitm-software",  "https://mitm-software.badssl.com/",  "bad" },
    // defunct
    { "defunct", "sha1-2016",             "https://sha1-2016.badssl.com/",             "dubious" },
    { "defunct", "sha1-2017",             "https://sha1-2017.badssl.com/",             "bad" },
    { "defunct", "sha1-intermediate",     "https://sha1-intermediate.badssl.com/",     "bad" },
    { "defunct", "invalid-expected-sct",  "https://invalid-expected-sct.badssl.com/",  "bad" },
};

// DOM probe run after a case settles.  The footer/background fields
// are badssl-specific self-reports (nonsecure.js rewrites #footer and
// paints the body red when active mixed content actually executed);
// imgWidths detect whether passive mixed images were fetched.
static const char kBadSslProbeJs[] = R"JS(
(function () {
    var d = document;
    var footer = '';
    try {
        var f = d.getElementById('footer');
        footer = f ? String(f.innerText) : '';
    } catch (e) { }
    var bg = '';
    try { bg = String(getComputedStyle(d.body).backgroundColor); }
    catch (e) { }
    var imgs = [];
    try {
        imgs = Array.prototype.map.call(d.images,
            function (i) { return i.naturalWidth; });
    } catch (e) { }
    return JSON.stringify({
        title: String(d.title || ''),
        href: String(location.href),
        footer: footer.slice(0, 300),
        bodyBg: bg,
        imgWidths: imgs,
        readyState: String(d.readyState)
    });
})()
)JS";

int badSslSmoke(BrowserApplication &application, WebView *view)
{
    const QString outPath = qEnvironmentVariable("ARKTOS_BADSSL_OUT",
        QStringLiteral("/tmp/badssl.json"));
    const QString only = qEnvironmentVariable("ARKTOS_BADSSL_ONLY");
    int caseTimeoutMs =
        qEnvironmentVariableIntValue("ARKTOS_BADSSL_TIMEOUT_MS");
    if (caseTimeoutMs <= 0)
        caseTimeoutMs = 30000;

    // BADSSL03: the client-certificate case only goes green with a
    // cert in the profile's store — ARKTOS_CLIENTCERT_FILE (+optional
    // ARKTOS_CLIENTCERT_PASSPHRASE) installs one for the run and arms
    // non-interactive selection.  Unset, the case is recorded on the
    // cert-less path (HTTP 400 — cert-less Chrome parity).
    const QString clientCertFile =
        qEnvironmentVariable("ARKTOS_CLIENTCERT_FILE");
    if (!clientCertFile.isEmpty()) {
        if (BrowserProfile::addClientCertificateFile(
                view->webPage()->profile(), clientCertFile,
                qgetenv("ARKTOS_CLIENTCERT_PASSPHRASE")))
            qputenv("ARKTOS_CLIENTCERT_AUTOSELECT", "1");
        else
            qInfo() << "badssl-smoke: WARN client cert"
                    << clientCertFile << "did not install";
    }

    // The smoke dispatch returns before main()'s window.show() —
    // show the stub window so the page is not treated as hidden.
    view->window()->show();
    WebPage *page = view->webPage();

    struct CaseState {
        QJsonArray navChain;     // committed urls, in order
        QJsonArray failures;     // loadingChanged LoadFailed records
        QUrl certInterstitial;   // target url the SEC06 page names
        QUrl httpWarning;        // target url the SAFE01 page names
        int popupsBlocked = 0;
        bool sawFinish = false;
        bool finishOk = false;
    };
    struct Runner {
        WebView *view;
        WebPage *page;
        BrowserApplication *app;
        QList<BadSslCase> cases;
        int index = 0;
        CaseState cur;
        QElapsedTimer caseTimer;
        QTimer settleTimer;
        QTimer caseTimer2;
        QJsonArray results;
        QString outPath;
        bool finishing = false;
    };
    Runner *r = new Runner;
    r->view = view;
    r->page = page;
    r->app = &application;
    r->outPath = outPath;
    for (const BadSslCase &c : kBadSslCases) {
        if (!only.isEmpty()
            && !QString::fromLatin1(c.name).contains(
                only, Qt::CaseInsensitive))
            continue;
        r->cases.append(c);
    }
    if (r->cases.isEmpty()) {
        qInfo() << "badssl-smoke: FAIL (no cases match"
                << (only.isEmpty() ? QStringLiteral("<empty table>")
                                   : only) << ")";
        delete r;
        return 1;
    }
    r->settleTimer.setSingleShot(true);
    r->settleTimer.setInterval(900);
    r->caseTimer2.setSingleShot(true);
    r->caseTimer2.setInterval(caseTimeoutMs);

    QObject::connect(page, &QWebEnginePage::urlChanged, r->app,
                     [r](const QUrl &url) {
        r->cur.navChain.append(QString::fromUtf8(url.toEncoded()));
    });
    QObject::connect(page, &QWebEnginePage::loadingChanged, r->app,
                     [r](const QWebEngineLoadingInfo &info) {
        if (info.status() != QWebEngineLoadingInfo::LoadFailedStatus)
            return;
        QJsonObject failure;
        failure.insert(QStringLiteral("url"),
                       QString::fromUtf8(info.url().toEncoded()));
        failure.insert(QStringLiteral("domain"), int(info.errorDomain()));
        failure.insert(QStringLiteral("code"), info.errorCode());
        failure.insert(QStringLiteral("error"), info.errorString());
        r->cur.failures.append(failure);
    });
    QObject::connect(page, &WebPage::certificateErrorInterstitial,
                     r->app, [r](const QUrl &url) {
        r->cur.certInterstitial = url;
    });
    QObject::connect(page, &WebPage::httpOnlyInterstitial,
                     r->app, [r](const QUrl &url) {
        r->cur.httpWarning = url;
    });
    QObject::connect(page, &WebPage::popupBlocked,
                     r->app, [r]() { ++r->cur.popupsBlocked; });
    // Every loadFinished — including the interstitial/error-page
    // commits that follow a failed navigation — restarts the settle
    // debounce; a case is complete only once signals go quiet.
    QObject::connect(view, &QWebEngineView::loadFinished, r->app,
                     [r](bool ok) {
        r->cur.sawFinish = true;
        r->cur.finishOk = ok;
        r->settleTimer.start();
    });

    auto writeAndExit = [r](int rc) {
        QJsonObject envelope;
        envelope.insert(QStringLiteral("chromiumVersion"),
                        QLatin1String(qWebEngineChromiumVersion()));
        envelope.insert(QStringLiteral("generated"),
                        QDateTime::currentDateTimeUtc()
                            .toString(Qt::ISODate));
        envelope.insert(QStringLiteral("profile"),
                        QStringLiteral("app"));
        envelope.insert(QStringLiteral("cases"), r->results);
        int loaded = 0, blocked = 0, other = 0;
        for (const QJsonValue &value : r->results) {
            const QString outcome = value.toObject()
                .value(QLatin1String("outcome")).toString();
            if (outcome == QLatin1String("loaded"))
                ++loaded;
            else if (outcome.startsWith(QLatin1String("blocked")))
                ++blocked;
            else
                ++other;
        }
        QJsonObject summary;
        summary.insert(QStringLiteral("total"), r->results.count());
        summary.insert(QStringLiteral("loaded"), loaded);
        summary.insert(QStringLiteral("blocked"), blocked);
        summary.insert(QStringLiteral("other"), other);
        envelope.insert(QStringLiteral("summary"), summary);
        QFile out(r->outPath);
        if (!out.open(QIODevice::WriteOnly)) {
            qInfo() << "badssl-smoke: FAIL (cannot write"
                    << r->outPath << ")";
            r->app->exit(3);
            return;
        }
        out.write(QJsonDocument(envelope).toJson(
            QJsonDocument::Indented));
        qInfo() << "badssl-smoke: DONE" << r->results.count()
                << "cases -" << loaded << "loaded" << blocked
                << "blocked" << other << "other ->" << r->outPath;
        r->app->exit(rc);
    };

    auto advance = std::make_shared<std::function<void()>>();
    auto finish = std::make_shared<std::function<void(bool)>>();

    *finish = [r, advance](bool timedOut) {
        if (r->finishing)
            return;
        r->finishing = true;
        r->caseTimer2.stop();
        r->settleTimer.stop();
        const BadSslCase &c = r->cases.at(r->index);
        if (timedOut)
            r->view->stop();
        // Probe the settled DOM — on interstitial/error pages this
        // captures the chrome page's own title; on real pages the
        // badssl self-report markers.
        r->view->enginePage()->runJavaScript(QString::fromUtf8(kBadSslProbeJs),
            [r, advance, timedOut, c](
                const QVariant &payload) {
            QJsonObject rec;
            rec.insert(QStringLiteral("group"),
                       QLatin1String(c.group));
            rec.insert(QStringLiteral("name"), QLatin1String(c.name));
            rec.insert(QStringLiteral("url"), QLatin1String(c.url));
            rec.insert(QStringLiteral("expect"),
                       QLatin1String(c.expect));
            rec.insert(QStringLiteral("durationMs"),
                       qint64(r->caseTimer.elapsed()));
            rec.insert(QStringLiteral("navChain"), r->cur.navChain);
            rec.insert(QStringLiteral("failures"), r->cur.failures);
            if (!r->cur.certInterstitial.isEmpty())
                rec.insert(QStringLiteral("certInterstitialFor"),
                           QString::fromUtf8(
                               r->cur.certInterstitial.toEncoded()));
            if (!r->cur.httpWarning.isEmpty())
                rec.insert(QStringLiteral("httpWarningFor"),
                           QString::fromUtf8(
                               r->cur.httpWarning.toEncoded()));
            if (r->cur.popupsBlocked)
                rec.insert(QStringLiteral("popupsBlocked"),
                           r->cur.popupsBlocked);

            const QJsonObject probe = QJsonDocument::fromJson(
                payload.toString().toUtf8()).object();
            const QString title = probe.value(QLatin1String("title"))
                .toString();
            const QString href = probe.value(QLatin1String("href"))
                .toString();
            rec.insert(QStringLiteral("probe"), probe);
            rec.insert(QStringLiteral("finalUrl"), href);

            QString outcome;
            if (!r->cur.certInterstitial.isEmpty()
                || href.startsWith(QLatin1String("arktos-cert-error:")))
                outcome = QStringLiteral("blocked:cert-interstitial");
            else if (!r->cur.httpWarning.isEmpty()
                || href.startsWith(QLatin1String("arktos-http-warning:")))
                outcome = QStringLiteral("blocked:http-warning");
            else if (timedOut)
                outcome = QStringLiteral("timeout");
            else if (title.startsWith(QLatin1String("Error loading")))
                outcome = QStringLiteral("blocked:error-page");
            else if (r->cur.sawFinish && r->cur.finishOk)
                outcome = QStringLiteral("loaded");
            else if (!r->cur.failures.isEmpty())
                outcome = QStringLiteral("blocked:load-failed");
            else
                outcome = QStringLiteral("no-terminal-signal");
            rec.insert(QStringLiteral("outcome"), outcome);

            QString verdict;
            const QString expect = QLatin1String(c.expect);
            if (expect == QLatin1String("bad"))
                verdict = (outcome == QLatin1String("loaded"))
                    ? QStringLiteral("MISS")
                    : QStringLiteral("ok-blocked");
            else if (expect == QLatin1String("good"))
                verdict = (outcome == QLatin1String("loaded"))
                    ? QStringLiteral("ok-loaded")
                    : QStringLiteral("REGRESSION");
            else
                verdict = QStringLiteral("info-") + outcome;
            rec.insert(QStringLiteral("verdict"), verdict);

            r->results.append(rec);
            qInfo() << "badssl-smoke:" << r->results.count() << "/"
                    << r->cases.count() << c.name << "->" << outcome
                    << verdict;
            ++r->index;
            (*advance)();
        });
    };

    *advance = [r, finish, writeAndExit]() {
        if (r->index >= r->cases.count()) {
            writeAndExit(0);
            return;
        }
        const BadSslCase &c = r->cases.at(r->index);
        r->cur = CaseState();
        r->finishing = false;
        r->caseTimer.start();
        r->caseTimer2.start();
        r->view->loadUrl(QUrl(QLatin1String(c.url)));
    };

    QObject::connect(&r->settleTimer, &QTimer::timeout, r->app,
                     [finish]() { (*finish)(false); });
    QObject::connect(&r->caseTimer2, &QTimer::timeout, r->app,
                     [finish]() { (*finish)(true); });

    // Global watchdog — write whatever has been measured so a hung
    // endpoint cannot lose the whole baseline.
    QTimer::singleShot(25 * 60 * 1000, &application,
                       [r, writeAndExit]() {
        qInfo() << "badssl-smoke: global timeout at case"
                << r->index << "of" << r->cases.count();
        writeAndExit(2);
    });

    (*advance)();
    return application.exec();
}

// XSLEAK04: --xsleak-smoke re-runs the xsinator.com battery on the
// browsing profile with shipping defaults — the same discipline the
// user-measured baseline used — and dumps every test's {res0, res1}
// pair plus the suite's own verdict class to a JSON file for the
// diff in .devin/XSLEAK01-report.md.  --xsleak-open is the
// attribution run: websettings/blockPopupWindows and
// privacy/blockPings are pinned OFF before the profile exists so the
// popup- and report-mediated vectors (COOP, CSPDirective and the six
// test_needsWindow cases that depend on window.WW) produce real
// verdicts instead of dead-end timeouts.
//
// The suite is self-driving: runAllTestsBtn.onclick() is an async
// function that awaits every test and resolves when the run finishes.
// The injected capture waits for the module script to have populated
// the leak table, neutralizes exportToServer (same local-results
// discipline as browseraudit-smoke's sendresults=false), invokes the
// handler and publishes the serialized results — the same
// window.exportResult() object the suite's own export button writes.
static const char kXsLeakCaptureJs[] = R"JS(
(function () {
    var started = false;
    var poll = setInterval(function () {
        if (started)
            return;
        var table = document.getElementById('leakTable');
        var button = document.getElementById('runAllTestsBtn');
        if (document.readyState !== 'complete'
                || !table || !table.rows.length
                || !button || typeof button.onclick !== 'function'
                || typeof window.exportResult !== 'function')
            return;
        started = true;
        clearInterval(poll);
        window.exportToServer = function () { return Promise.resolve(); };
        Promise.resolve(button.onclick())
            .then(function () {
                window.__arktosResults = xsLeakDump();
                window.__arktosDone = true;
            }, function (err) {
                window.__arktosError = String(err);
                window.__arktosResults = xsLeakDump();
                window.__arktosDone = true;
            });
    }, 50);
    // A full timeout sweep of the battery is the worst case; the C++
    // watchdog ends the run regardless.
    setTimeout(function () { clearInterval(poll); }, 1200000);

    // Rows carry the suite's own verdict as a table-* class; export
    // it next to the raw res0/res1 so the report can diff without
    // re-deriving the verdict rules.
    window.xsLeakDump = function () {
        var table = document.getElementById('leakTable');
        var rows = [];
        if (table) {
            for (var i = 0; i < table.rows.length; ++i) {
                var cells = table.rows[i].cells;
                rows.push({
                    name: cells.length > 1 ? cells[1].innerText : '',
                    verdict: table.rows[i].className
                });
            }
        }
        return {
            exported: typeof window.exportResult === 'function'
                ? window.exportResult('Arktos', 'Linux', '') : null,
            rows: rows,
            error: window.__arktosError || null
        };
    };
})();
)JS";

// Readable any time — used for progress and for the partial dump a
// watchdog timeout still produces (exportResult reads the live test
// objects, so unrun tests show their current state).
static const char kXsLeakStatusJs[] = R"JS(
JSON.stringify({
    done: window.__arktosDone === true,
    finished: Array.prototype.filter.call(
        document.querySelectorAll('#leakTable tr'),
        function (r) {
            return /table-(success|danger|warning)/.test(r.className);
        }).length,
    total: document.getElementById('leakTable')
        ? document.getElementById('leakTable').rows.length : 0,
    dump: (window.__arktosDone === true
           || window.__arktosTimedOut === true)
        && typeof window.xsLeakDump === 'function'
        ? window.xsLeakDump() : null,
    rs: document.readyState
})
)JS";

int xsLeakSmoke(BrowserApplication &application, WebView *view,
                       bool permissive)
{
    const QString mode = permissive ? QStringLiteral("open")
                                    : QStringLiteral("defaults");
    const QString outPath = qEnvironmentVariable(
        "ARKTOS_XSLEAK_OUT",
        QStringLiteral("/tmp/xsleak-%1.json").arg(mode));

    // The suite drives itself through promises and popup windows —
    // a hidden WebContents gets throttled timers and every test would
    // stall at its timeout.
    view->window()->resize(1024, 768);
    view->window()->show();

    view->enginePage()->insertScript(Engine::Script{
        QStringLiteral("arktos-xsleak-capture"),
        QString::fromUtf8(kXsLeakCaptureJs),
        Engine::InjectionPoint::DocumentCreation,
        0 /* main world */, false });

    // The permissive run's pinned keys die with the per-run settings
    // store — nothing to restore on the way out.
    auto done = std::make_shared<bool>(false);
    const auto finish = [&application, done]
                        (int rc, const QString &line) {
        if (*done)
            return;
        *done = true;
        qInfo().noquote() << "xsleak-smoke:" << line;
        application.exit(rc);
    };

    // Guard snapshot at scheduling time — building the QPointer inside
    // a callback that ran after the view died would itself dereference
    // freed memory (TAB03).
    const QPointer<WebView> liveView(view);
    const auto dumpResults = [liveView, outPath, mode,
                              finish](bool complete) {
        if (!liveView) {
            finish(3, QStringLiteral("FAIL (view gone before dump)"));
            return;
        }
        liveView->enginePage()->runJavaScript(
            QStringLiteral(
                "JSON.stringify(window.xsLeakDump && "
                "window.xsLeakDump())"),
            [=](const QVariant &payload) {
                const QByteArray json = payload.toString().toUtf8();
                QJsonParseError parseError;
                QJsonObject envelope = QJsonDocument::fromJson(
                    json, &parseError).object();
                if (parseError.error != QJsonParseError::NoError) {
                    finish(3, QStringLiteral(
                        "FAIL (dump parse: %1)")
                        .arg(parseError.errorString()));
                    return;
                }
                envelope.insert(QStringLiteral("profile"), mode);
                envelope.insert(QStringLiteral("complete"), complete);
                envelope.insert(
                    QStringLiteral("chromiumVersion"),
                    QLatin1String(qWebEngineChromiumVersion()));
                QFile out(outPath);
                if (!out.open(QIODevice::WriteOnly)) {
                    finish(3, QStringLiteral(
                        "FAIL (cannot write %1)").arg(outPath));
                    return;
                }
                out.write(QJsonDocument(envelope).toJson());
                const QJsonArray testcases = envelope
                    .value(QLatin1String("exported")).toObject()
                    .value(QLatin1String("testcases")).toArray();
                int leaking = 0, clean = 0, timedOut = 0,
                    other = 0;
                const QJsonArray rows = envelope
                    .value(QLatin1String("rows")).toArray();
                for (const QJsonValue &row : rows) {
                    const QString verdict = row.toObject()
                        .value(QLatin1String("verdict")).toString();
                    if (verdict == QLatin1String("table-danger"))
                        ++leaking;
                    else if (verdict == QLatin1String("table-success"))
                        ++clean;
                    else if (verdict == QLatin1String("table-secondary"))
                        ++timedOut;
                    else
                        ++other;
                }
                finish(complete ? 0 : 2, QStringLiteral(
                    "%1 %2 - %3 tests: %4 leaking, %5 clean,"
                    " %6 timed-out, %7 unfinished/other -> %8")
                    .arg(complete ? QStringLiteral("DONE")
                                  : QStringLiteral("PARTIAL"))
                    .arg(mode).arg(testcases.count())
                    .arg(leaking).arg(clean).arg(timedOut).arg(other)
                    .arg(outPath));
            });
    };

    const QUrl suiteUrl(qEnvironmentVariable("ARKTOS_XSLEAK_URL",
        QStringLiteral("https://xsinator.com/")));
    qInfo() << "xsleak-smoke: mode" << mode << "loading" << suiteUrl
            << "->" << outPath;
    view->load(suiteUrl);

    auto *finished = new bool(false);
    auto *progress = new int(-1);
    QTimer *poller = new QTimer(&application);
    poller->setInterval(4000);
    QObject::connect(poller, &QTimer::timeout, &application,
                     // NOTE: the explicit &application looks unused here
                     // but is load-bearing — the nested lambdas below
                     // capture it by reference off this frame; without
                     // it their [=] falls back to copying a QObject.
                     [=, &application]() {
        if (*finished)
            return;
        view->enginePage()->runJavaScript(
            QString::fromUtf8(kXsLeakStatusJs),
            [=](const QVariant &status) {
                const QJsonObject state = QJsonDocument::fromJson(
                    status.toString().toUtf8()).object();
                if (!state.value(QLatin1String("done")).toBool()) {
                    const int count =
                        state.value(QLatin1String("finished"))
                            .toInt(-1);
                    if (count != *progress) {
                        *progress = count;
                        qInfo() << "xsleak-smoke: progress" << count
                                << "of"
                                << state.value(QLatin1String("total"))
                                       .toInt()
                                << "-"
                                << status.toString().left(200);
                    }
                    return;
                }
                *finished = true;
                poller->stop();
                dumpResults(true);
            });
    });
    poller->start();

    int timeoutMs =
        qEnvironmentVariableIntValue("ARKTOS_XSLEAK_TIMEOUT_MS");
    if (timeoutMs <= 0)
        timeoutMs = 20 * 60 * 1000;
    QTimer::singleShot(timeoutMs, &application,
                       [liveView, dumpResults]() {
        // Still dump whatever the suite produced — a partial result
        // table distinguishes a stalled run from a dead page.
        if (!liveView) {
            dumpResults(false);
            return;
        }
        liveView->enginePage()->runJavaScript(
            QStringLiteral("window.__arktosTimedOut = true"),
            [dumpResults](const QVariant &) { dumpResults(false); });
    });

    return application.exec();
}

// PING02: --pingspotter-smoke re-runs the live ping-spotter
// (https://armin.dev/apps/ping-spotter/ redirects to
// https://apps.armin.dev/ping-spotter/) on the real browsing profile.
// The SPA's "Start test" button fires all three vectors — a <a ping>
// click, navigator.sendBeacon, and a /csp-frame iframe whose page
// carries a report-uri CSP — then POSTs /results and renders a
// "Request sent" / "Request blocked" verdict per vector.  This smoke
// clicks the button once the SPA mounts it, polls the three verdict
// cells until none reads "Unknown", and exits 0 only when all three
// report "Request blocked".  The site uses the legacy report-uri
// directive (verified from its /csp-frame response headers), which
// PING01's ResourceTypeCspReport block covers; Reporting-API
// report-to deliveries do not exist on this engine at all (probed
// against a SPKI-pinned https collector — see the PING02 task notes).
// Live-site dependency — deliberately absent from check-coverage's
// SMOKE_FLAGS.
int pingSpotterSmoke(BrowserApplication &application, WebView *view)
{
    view->window()->show();
    const QUrl site(qEnvironmentVariable("ARKTOS_PINGSPOTTER_URL",
        QStringLiteral("https://apps.armin.dev/ping-spotter/")));
    qInfo() << "pingspotter-smoke: loading" << site;

    auto clicked = std::make_shared<bool>(false);
    QTimer *poller = new QTimer(&application);
    poller->setInterval(1000);
    QObject::connect(poller, &QTimer::timeout, &application,
                     [&application, view, clicked]() {
        if (!*clicked) {
            view->enginePage()->runJavaScript(QStringLiteral(
                "var b = document.querySelector('.start-button');"
                "if (b) { b.click(); 'clicked'; } else { ''; }"),
                [clicked](const QVariant &result) {
                    if (result.toString() == QLatin1String("clicked"))
                        *clicked = true;
                });
            return;
        }
        view->enginePage()->runJavaScript(QStringLiteral(
            "JSON.stringify(Array.prototype.map.call("
            "  document.querySelectorAll('.request-status-text'),"
            "  function (e) { return e.textContent.trim(); }))"),
            [&application](const QVariant &result) {
                const QJsonArray verdicts = QJsonDocument::fromJson(
                    result.toString().toUtf8()).array();
                if (verdicts.size() < 3)
                    return;
                QStringList texts;
                bool unknown = false;
                for (const QJsonValue &v : verdicts) {
                    const QString text = v.toString();
                    texts << text;
                    if (text.contains(QLatin1String("Unknown"))
                        || text.isEmpty())
                        unknown = true;
                }
                if (unknown)
                    return;
                // Cell order in the SPA: Beacon API, Ping, CSP report.
                bool pass = true;
                for (const QString &text : texts) {
                    if (!text.contains(QLatin1String("blocked")))
                        pass = false;
                }
                qInfo() << "pingspotter-smoke:" << (pass ? "PASS" : "FAIL")
                        << "beacon:" << texts.value(0)
                        << "ping:" << texts.value(1)
                        << "csp:" << texts.value(2);
                application.exit(pass ? 0 : 1);
            });
    });
    poller->start();
    view->loadUrl(site);

    QTimer::singleShot(60000, &application, [&application]() {
        qInfo() << "pingspotter-smoke: FAIL (timeout — site"
                << "unreachable or test never completed)";
        application.exit(1);
    });
    return application.exec();
}

// START01: the qrc start page must always finish loading AND get a
// working channel — the regression net for both reported suspects:
// a stalled qrc subresource in the interceptor path (STALL01's
// mechanism aimed at the start page's own qrc:///qtwebchannel/
// qwebchannel.js, qrc:/startpage.css and qrc:/arktos.svg fetches —
// any one of them spinning keeps isLoading() true forever) and the
// channel-registration ordering ('arktos' registers on urlChanged at
// commit; the page's init() handshake at onload must still resolve
// it on every load).
//
// The shared custom subscription is armed with the same widened uBO
// shape that produced the original hang — a global $script
// redirect-rule whose arktos-resource: stub re-entered the matcher —
// plus rules naming the start page's own qrc subresources, so every
// one of the fifty loads crosses the interceptor with hostile rules
// live.  Each load must emit loadFinished inside the per-load
// deadline, then resolve channel.objects.arktos — proven by the
// page's own update() filling document.title and the search button
// — and answer an explicit searchUrl() round-trip, the call the
// search box itself makes.
// DEVT03: --bidi-smoke exercises the engine-neutral devtools channel
// end to end — connect to the armed loopback endpoint (Origin-token
// gated), open the BiDi session, subscribe for events, list browsing
// contexts, evaluate script, navigate the view's context, and require
// a console log entry plus network lifecycle events.  Exits 0 on
// PASS, 1 on FAIL.
int bidiSmoke(BrowserApplication &application, WebView *view)
{
    struct Smoke {
        BidiClient client;
        QString context;
        quint64 cacheId = 0;
        bool sawTree = false;
        bool sawEval = false;
        bool sawLog = false;
        bool sawNetRequest = false;
        bool sawNetResponse = false;
        bool sawNetTiming = false;
        bool sawCookies = false;
        bool sawCache = false;
        // DEVT13: per-domain probe verdicts through the arktos.cdp
        // passthrough — id -> domain name.
        QHash<quint64, QString> probes;
        int probesAnswered = 0;
        bool runtimeProbeUp = false;
        // DEVT13: functional chain — the tabs' backing calls, not
        // just enables: resource tree -> content, CPU capture,
        // allocation sampling.  id -> step name.
        QHash<quint64, QString> funcs;
        QString funcFrameId;
        QStringList funcUrls; // content candidates, tried in order
        bool funcStarted = false;
        bool sawFunc = false;
        bool done = false;
        // Sends one step of the functional CDP chain — needs
        // client/context/funcs, so it lives on the struct and is
        // assigned after sm exists.
        std::function<void(const QString &, const QJsonObject &,
                           const QString &)>
            funcSend;
    };
    Smoke *sm = new Smoke;

    const auto finish = [&application, sm](bool pass, const QString &why) {
        if (sm->done)
            return;
        sm->done = true;
        qInfo() << "bidi-smoke:" << (pass ? "PASS" : "FAIL") << why;
        application.exit(pass ? 0 : 1);
    };

    // Evaluate completion only once the functional CDP chain has
    // finished — it's the last leg started and answers slowest, so
    // the old "all event flags set" trigger raced it and failed.
    const auto checkDone = [sm, finish]() {
        if (sm->sawTree && sm->sawEval && sm->sawLog && sm->sawNetRequest
            && sm->sawCookies && sm->sawCache && sm->sawFunc) {
            const bool ok = sm->sawNetResponse && sm->sawNetTiming
                && sm->runtimeProbeUp
                && sm->probesAnswered >= sm->probes.size();
            finish(ok, ok ? QStringLiteral("all checks green")
                          : QStringLiteral("network event missing "
                                           "terminal/timing data, or "
                                           "arktos.cdp probes "
                                           "unanswered/failed"));
        }
    };

    QObject::connect(&sm->client, &BidiClient::connectionChanged,
                     &application, [&application, sm, view](int state) {
        if (state == BidiClient::Connected) {
            sm->client.sendCommand(QStringLiteral("session.new"));
            sm->client.sendCommand(QStringLiteral("session.subscribe"),
                QByteArray("{\"events\":[\"browsingContext\",\"log\",\"network\"]}"));
            // DEVT06: the panel's Disable cache checkbox drives this —
            // prove the bridge accepts it end to end.
            sm->cacheId = sm->client.sendCommand(
                QStringLiteral("network.setCacheBehavior"),
                QByteArray("{\"cacheBehavior\":\"bypass\"}"));
            sm->client.sendCommand(QStringLiteral("browsingContext.getTree"));
        } else if (state == BidiClient::Unavailable
                   || (state == BidiClient::Disconnected && sm->done == false
                       && sm->sawTree)) {
            qInfo() << "bidi-smoke: FAIL (channel:" << state << ")"
                    << sm->client.unavailableReason();
            sm->done = true;
            application.exit(1);
        }
        Q_UNUSED(view);
    });

    sm->funcSend = [sm](const QString &method,
                        const QJsonObject &params,
                        const QString &next) {
        QJsonObject wrap;
        wrap[QStringLiteral("method")] = method;
        wrap[QStringLiteral("params")] = params;
        wrap[QStringLiteral("context")] = sm->context;
        const quint64 nid = sm->client.sendCommand(
            QStringLiteral("arktos.cdp"),
            QJsonDocument(wrap).toJson(QJsonDocument::Compact));
        if (nid)
            sm->funcs.insert(nid, next);
    };

    QObject::connect(&sm->client, &BidiClient::responseReceived,
                     &application, [sm, view, finish, checkDone](quint64 id,
                                               const QByteArray &json) {
        const QJsonObject root =
            QJsonDocument::fromJson(json).object();
        const QJsonObject result =
            root[QStringLiteral("result")].toObject();

        // DEVT13: domain probe answers — any envelope (result or a
        // clean CDP error) proves the passthrough works; the verdict
        // itself is up/down for the panel's honest-disabled tabs.
        const QString probeDomain = sm->probes.value(id);
        if (!probeDomain.isEmpty()) {
            ++sm->probesAnswered;
            const bool up = !root.contains(QStringLiteral("error"));
            if (probeDomain == QLatin1String("Runtime") && up)
                sm->runtimeProbeUp = true;
            qInfo() << "bidi-smoke: probe" << probeDomain
                    << (up ? QStringLiteral("up")
                           : QStringLiteral("down (")
                                 + root[QStringLiteral("error")]
                                       .toObject()
                                       [QStringLiteral("message")]
                                       .toString()
                                 + QLatin1String(")"));
            checkDone();
            return;
        }

        // DEVT13: the functional chain — the calls the new tabs
        // actually make, in order.  A hard error fails the smoke.
        const QString step = sm->funcs.value(id);
        if (!step.isEmpty()) {
            const auto &cdpSend = sm->funcSend;
            if (root.contains(QStringLiteral("error"))) {
                // Not every tree url is retrievable (data:, about:) —
                // walk to the next candidate before declaring a miss.
                if (step == QLatin1String("content")
                    && sm->funcUrls.size() > 1) {
                    sm->funcUrls.removeFirst();
                    cdpSend(QStringLiteral("Page.getResourceContent"),
                            QJsonObject{
                                {QStringLiteral("frameId"),
                                 sm->funcFrameId},
                                {QStringLiteral("url"),
                                 sm->funcUrls.first()}},
                            QStringLiteral("content"));
                    return;
                }
                qInfo() << "bidi-smoke: func" << step << "FAILED"
                        << root[QStringLiteral("error")].toObject()
                               [QStringLiteral("message")].toString();
                finish(false, QStringLiteral("functional CDP %1 "
                                             "failed").arg(step));
                return;
            }
            qInfo() << "bidi-smoke: func" << step << "ok";
            if (step == QLatin1String("tree")) {
                const QJsonObject tree =
                    result[QStringLiteral("frameTree")].toObject();
                const QJsonObject frame =
                    tree[QStringLiteral("frame")].toObject();
                sm->funcFrameId =
                    frame[QStringLiteral("id")].toString();
                // data: documents sometimes register no resource —
                // try the frame url, then every tree resource.
                sm->funcUrls << frame[QStringLiteral("url")].toString();
                for (const QJsonValue &r :
                     tree[QStringLiteral("resources")].toArray())
                    sm->funcUrls << r.toObject()
                                        [QStringLiteral("url")]
                                        .toString();
                sm->funcUrls.removeAll(QString());
                if (sm->funcFrameId.isEmpty()
                    || sm->funcUrls.isEmpty()) {
                    finish(false, QStringLiteral(
                               "resource tree carried no frame"));
                    return;
                }
                cdpSend(QStringLiteral("Page.getResourceContent"),
                        QJsonObject{
                            {QStringLiteral("frameId"),
                             sm->funcFrameId},
                            {QStringLiteral("url"),
                             sm->funcUrls.first()}},
                        QStringLiteral("content"));
            } else if (step == QLatin1String("content")) {
                if (result[QStringLiteral("content")].toString()
                        .isEmpty()) {
                    finish(false, QStringLiteral(
                               "resource content empty"));
                    return;
                }
                cdpSend(QStringLiteral("Profiler.start"),
                        QJsonObject(), QStringLiteral("profStart"));
            } else if (step == QLatin1String("profStart")) {
                cdpSend(QStringLiteral("Profiler.stop"),
                        QJsonObject(), QStringLiteral("profStop"));
            } else if (step == QLatin1String("profStop")) {
                cdpSend(QStringLiteral("HeapProfiler.startSampling"),
                        QJsonObject(), QStringLiteral("heapStart"));
            } else if (step == QLatin1String("heapStart")) {
                cdpSend(QStringLiteral("HeapProfiler.stopSampling"),
                        QJsonObject(), QStringLiteral("heapStop"));
            } else if (step == QLatin1String("heapStop")) {
                sm->sawFunc = true;
                qInfo() << "bidi-smoke: functional chain complete";
                checkDone();
            }
            return;
        }

        if (id == sm->cacheId && sm->cacheId) {
            if (json.contains(QByteArray("\"error\""))) {
                finish(false, QStringLiteral(
                           "network.setCacheBehavior rejected"));
                return;
            }
            sm->sawCache = true;
        }

        if (result.contains(QStringLiteral("contexts"))) {
            // browsingContext.getTree
            const QJsonArray contexts =
                result[QStringLiteral("contexts")].toArray();
            if (contexts.isEmpty())
                return;
            sm->sawTree = true;
            // Prefer the context matching the view's url.
            const QString want = view->url().toString();
            QString pick = contexts.first().toObject()
                               [QStringLiteral("context")].toString();
            for (const QJsonValue &cv : contexts) {
                const QJsonObject c = cv.toObject();
                if (c[QStringLiteral("url")].toString() == want)
                    pick = c[QStringLiteral("context")].toString();
            }
            sm->context = pick;
            qInfo() << "bidi-smoke: tree has" << contexts.size()
                    << "contexts, using" << pick;
            // eval
            sm->client.sendCommand(QStringLiteral("script.evaluate"),
                QByteArray("{\"expression\":\"40+2\",\"target\":{\"context\":\"")
                + pick.toUtf8()
                + QByteArray("\"},\"awaitPromise\":true}"));
            // storage
            sm->client.sendCommand(QStringLiteral("storage.getCookies"),
                QByteArray("{\"context\":\"") + pick.toUtf8()
                + QByteArray("\"}"));
            // DEVT13: probe each CDP domain the panel cares about
            // through the arktos.cdp passthrough — cheapest real method
            // per domain, session-scoped (page domains only exist on
            // the page session; Tracing lives on the browser target).
            static const struct {
                const char *domain;
                const char *method;
                const char *params;
                bool session;
            } kProbes[] = {
                {"Runtime", "Runtime.evaluate",
                 "{\"expression\":\"1\"}", true},
                {"DOM", "DOM.getDocument", "{\"depth\":0}", true},
                {"CSS", "CSS.enable", "{}", true},
                {"Debugger", "Debugger.enable", "{}", true},
                {"Profiler", "Profiler.enable", "{}", true},
                {"HeapProfiler", "HeapProfiler.enable", "{}", true},
                {"Page", "Page.getResourceTree", "{}", true},
                {"Security", "Security.enable", "{}", true},
                {"Storage", "Storage.getCookies", "{}", true},
                // DEVT21: enable, not getMetrics — an un-enabled
                // getMetrics answers clean-but-empty, which reads
                // "up" while serving no data.
                {"Performance", "Performance.enable", "{}", true},
                {"Tracing", "Tracing.getCategories", "{}", false},
            };
            for (const auto &probe : kProbes) {
                QJsonObject params;
                params[QStringLiteral("method")] =
                    QString::fromLatin1(probe.method);
                params[QStringLiteral("params")] =
                    QJsonDocument::fromJson(probe.params).object();
                if (probe.session)
                    params[QStringLiteral("context")] = pick;
                const quint64 id = sm->client.sendCommand(
                    QStringLiteral("arktos.cdp"),
                    QJsonDocument(params).toJson(
                        QJsonDocument::Compact));
                if (id)
                    sm->probes.insert(
                        id, QString::fromLatin1(probe.domain));
            }
            // navigate to a page that logs and fetches
            sm->client.sendCommand(QStringLiteral("browsingContext.navigate"),
                QByteArray("{\"context\":\"") + pick.toUtf8()
                + QByteArray("\",\"url\":\"data:text/html,"
                    "<script>console.log('bidi-marker');"
                    "fetch('data:,ok')</script>bidi-smoke-page\"}"));
            return;
        }
        if (result.contains(QStringLiteral("cookies"))) {
            sm->sawCookies = true;
            qInfo() << "bidi-smoke: cookies"
                    << result[QStringLiteral("cookies")].toArray().size();
            return;
        }
        if (result[QStringLiteral("type")].toString()
            == QLatin1String("success")) {
            const QJsonObject remote =
                result[QStringLiteral("result")].toObject();
            if (remote[QStringLiteral("value")].toInt() == 42) {
                sm->sawEval = true;
                qInfo() << "bidi-smoke: eval 40+2 == 42";
            }
        }
    });

    QObject::connect(&sm->client, &BidiClient::eventReceived,
                     &application, [sm, checkDone](const QByteArray &json) {
        const QJsonObject env = QJsonDocument::fromJson(json).object();
        const QString method =
            env[QStringLiteral("method")].toString();
        const QJsonObject params =
            env[QStringLiteral("params")].toObject();
        // DEVT13: start the functional chain once the page has
        // loaded — earlier, the resource tree is still about:blank
        // and getResourceContent has nothing to return.
        if (method == QLatin1String("browsingContext.load")
            && params[QStringLiteral("context")].toString()
                   == sm->context
            && !sm->funcStarted) {
            sm->funcStarted = true;
            sm->funcSend(QStringLiteral("Page.getResourceTree"),
                         QJsonObject(), QStringLiteral("tree"));
        }
        if (method == QLatin1String("log.entryAdded")
            && params[QStringLiteral("text")].toString()
                   .contains(QLatin1String("bidi-marker"))) {
            sm->sawLog = true;
            qInfo() << "bidi-smoke: saw console marker";
        }
        if (method == QLatin1String("network.beforeRequestSent")) {
            sm->sawNetRequest = true;
            // DEVT06: the panel's Time/Waterfall columns need the
            // CDP timestamp — require it to arrive as ms.
            if (params[QStringLiteral("timestamp")].isDouble())
                sm->sawNetTiming = true;
        }
        if (method == QLatin1String("network.responseCompleted")
            || method == QLatin1String("network.fetchError"))
            sm->sawNetResponse = true;
        checkDone();
    });

    sm->client.connectToEngine();
    if (sm->client.state() == BidiClient::Unavailable) {
        // exit() before exec() is a no-op — return the code directly.
#ifndef ARKTOS_RUSTCORE
        // Same convention as --adblock-rust-smoke: an absent backend
        // is a skip, not a failure.
        qInfo() << "bidi-smoke: SKIP" << sm->client.unavailableReason();
        delete sm;
        return 0;
#else
        qInfo() << "bidi-smoke: FAIL" << sm->client.unavailableReason();
        delete sm;
        return 1;
#endif
    }
    QTimer::singleShot(20000, &application, [sm, finish]() {
        finish(false, QStringLiteral(
                   "timeout tree=%1 eval=%2 log=%3 net=%4/%5/%6 "
                   "cookies=%7 cache=%8 probes=%9/%10")
                   .arg(sm->sawTree).arg(sm->sawEval).arg(sm->sawLog)
                   .arg(sm->sawNetRequest).arg(sm->sawNetResponse)
                   .arg(sm->sawNetTiming).arg(sm->sawCookies)
                   .arg(sm->sawCache).arg(sm->probesAnswered)
                   .arg(sm->probes.size()));
    });
    const int rc = application.exec();
    delete sm;
    return rc;
}

// DEVT17: --bidi-elements-smoke drives the REAL BidiPanel UI end to
// end — connect, combo claim, Elements lazy DOM fetch — the way the
// dock does it, where --bidi-smoke only proves the wire.
// DEVT19 grows it into the parity legs: after the tree materializes
// it expands body, selects a real element (the styles chain's
// Attributes/Computed styles/Box model groups must fill from live
// CDP answers), mutates the page's DOM (the MutationObserver-driven
// live refresh must grow the tree), and runs the find bar (the hit
// must land as the current item).  PASS when every stage lands.
int bidiElementsSmoke(BrowserApplication &application,
                             WebView *view)
{
    BidiPanel *panel = new BidiPanel;
    panel->resize(640, 420);
    panel->show();
    // Give the page real element content so a populated tree is
    // distinguishable from the "loading…" placeholder.
    view->setHtml(QStringLiteral(
        "<html><head><title>elements-smoke</title></head>"
        "<body><h1 id=\"t\">elem</h1><p class=\"x\">para</p>"
        "</body></html>"),
        QUrl(QStringLiteral("http://elements-smoke.test/")));

    const auto finish = [&application](bool pass, const QString &why) {
        static bool done = false;
        if (done)
            return;
        done = true;
        qInfo() << "bidi-elements-smoke:" << (pass ? "PASS" : "FAIL")
                << why;
        application.exit(pass ? 0 : 1);
    };

    auto stage = std::make_shared<int>(0);
    QTimer *poll = new QTimer(panel);
    QObject::connect(poll, &QTimer::timeout, panel,
                     [panel, view, finish, stage]() {
        QComboBox *combo = panel->findChild<QComboBox *>(
            QStringLiteral("bidiContextCombo"));
        QTreeWidget *tree = panel->findChild<QTreeWidget *>(
            QStringLiteral("bidiElementsTree"));
        QTreeWidget *styles = panel->findChild<QTreeWidget *>(
            QStringLiteral("bidiElementsStyles"));
        QLineEdit *find = panel->findChild<QLineEdit *>(
            QStringLiteral("bidiElementsFind"));
        if (!combo || !tree || !styles || !find)
            return;
        if (combo->currentData().toString().isEmpty())
            return; // still waiting on getTree
        if (tree->topLevelItemCount() < 1)
            return;
        QTreeWidgetItem *root = tree->topLevelItem(0);
        // DEVT22: tree rows paint Chrome's <tag attr="v"> markup —
        // prefix-match on the "<tag" open or a substring probe.
        const auto childByLabel =
            [](QTreeWidgetItem *item, const QString &prefix) {
                for (int i = 0; i < item->childCount(); ++i) {
                    if (item->child(i)->text(0).startsWith(prefix))
                        return item->child(i);
                }
                return static_cast<QTreeWidgetItem *>(nullptr);
            };
        const auto childContaining =
            [](QTreeWidgetItem *item, const QString &needle) {
                for (int i = 0; i < item->childCount(); ++i) {
                    if (item->child(i)->text(0).contains(needle))
                        return item->child(i);
                }
                return static_cast<QTreeWidgetItem *>(nullptr);
            };
        const auto stylesGroup =
            [styles](const QString &header) -> QTreeWidgetItem * {
            for (int i = 0; i < styles->topLevelItemCount(); ++i) {
                QTreeWidgetItem *s = styles->topLevelItem(i);
                if (s->text(0) == header)
                    return s;
            }
            return nullptr;
        };
        QTreeWidgetItem *body = childByLabel(
            root, QStringLiteral("<body"));

        switch (*stage) {
        case 0: {
            // Wait for real element rows (index paths, not the
            // placeholder), then expand body so its lazy fetch runs.
            bool real = false;
            for (int i = 0; i < root->childCount(); ++i) {
                if (!root->child(i)->data(0, Qt::UserRole).isNull())
                    real = true;
            }
            if (!real || !body)
                return;
            body->setExpanded(true);
            *stage = 1;
            return;
        }
        case 1: {
            // body's children materialized — select the real <p> so
            // the objectId -> nodeId -> styles chain runs.
            if (!body)
                return;
            QTreeWidgetItem *para = childByLabel(
                body, QStringLiteral("<p"));
            if (!para || para->data(0, Qt::UserRole).isNull())
                return;
            tree->setCurrentItem(para);
            *stage = 2;
            return;
        }
        case 2: {
            // The styles pane must fill its groups from live CDP
            // answers — real computed values plus the DEVT22
            // box-model diagram holding real numbers.
            QTreeWidgetItem *computed =
                stylesGroup(QStringLiteral("Computed styles"));
            QTreeWidgetItem *box =
                stylesGroup(QStringLiteral("Box model"));
            QWidget *boxView = panel->findChild<QWidget *>(
                QStringLiteral("bidiElementsBoxModel"));
            if (!computed || !box || !boxView
                || computed->childCount() < 1
                || boxView->property("state").toString()
                       != QLatin1String("model"))
                return;
            // Mutate the page's DOM — the MutationObserver should
            // report it and grow the tree without a manual refresh.
            view->page()->runJavaScript(QStringLiteral(
                "var p=document.createElement('p');"
                "p.id='mut';p.textContent='mutated';"
                "document.body.appendChild(p);"));
            *stage = 3;
            return;
        }
        case 3: {
            // The live refresh re-pulls materialized branches —
            // wait for the new <p id=mut> row to land under body.
            if (!body)
                return;
            if (!childContaining(body, QStringLiteral("id=\"mut\"")))
                return;
            find->setText(QStringLiteral("#mut"));
            *stage = 4;
            return;
        }
        case 4: {
            // The debounced search answers index paths; the hit
            // selects through the lazy-walk like the inspect pick.
            QTreeWidgetItem *cur = tree->currentItem();
            if (!cur || !cur->text(0).contains(QLatin1String("mut")))
                return;
            finish(true, QStringLiteral("ctx=%1 styles+box+live+find")
                             .arg(combo->currentData().toString()));
            return;
        }
        default:
            break;
        }
    });
    poll->start(200);
    QTimer::singleShot(25000, panel, [finish, stage]() {
        finish(false, QStringLiteral("timeout in stage %1").arg(*stage));
    });
    return application.exec();
}

// DEVT18: --bidi-network-smoke drives the REAL BidiPanel's Network
// tab against a live in-process HTTP server — tst_devtools feeds
// onEvent synthesized JSON, which can't catch a live-delivery gap in
// the waterfall's timing fields (the bug report: no vertical graph
// in the live panel).  An in-flight poll waits for the context
// selector to attach (that is what arms CDP Network.enable on the
// page session), then navigates the real WebView to the fixture.
// PASS when real requests land with start/end times, at least one
// row carries the response.timing TTFB split, and the Waterfall
// column both sits inside the viewport and paints colored bars.
int bidiNetworkSmoke(BrowserApplication &application,
                            WebView *view)
{
#ifndef ARKTOS_RUSTCORE
    // Same convention as --bidi-smoke: an absent backend is a skip,
    // not a failure.
    Q_UNUSED(application);
    Q_UNUSED(view);
    qInfo() << "bidi-network-smoke: SKIP (built without rustcore)";
    return 0;
#else
    auto done = std::make_shared<bool>(false);
    const auto finish = smokeFinish(application,
                                    "bidi-network-smoke:", done);

    // The fixture page plus typed subresources — Document/Stylesheet/
    // Script/Image/XHR hit different waterfall swatches, and /slow.png
    // stretches the window so the zoomed axis gets exercised too.
    QTcpServer *server = smokeServer(application, finish);
    if (!server)
        return application.exec();
    const quint16 port = server->serverPort();
    const QByteArray indexBody = QByteArray(
        "<html><head><link rel=\"stylesheet\" href=\"/style.css\">"
        "<script src=\"/app.js\"></script></head><body>"
        "<img src=\"/img.png\"><img src=\"/slow.png\">"
        "<script>fetch('/api.json')</script></body></html>");
    QObject::connect(server, &QTcpServer::newConnection, &application,
                     [server, indexBody]() {
        QTcpSocket *client = server->nextPendingConnection();
        auto header = std::make_shared<QByteArray>();
        auto served = std::make_shared<bool>(false);
        QObject::connect(client, &QTcpSocket::readyRead, client,
                         [client, header, served, indexBody]() {
            if (*served)
                return;
            header->append(client->readAll());
            const int end = int(header->indexOf("\r\n\r\n"));
            if (end < 0)
                return;
            *served = true;
            const QByteArray line = header->left(end).split('\n')
                                        .first().simplified();
            const QByteArray path = line.split(' ').value(1, "/");
            if (path == "/")
                smokeRespond(client, "text/html", indexBody);
            else if (path == "/style.css")
                smokeRespond(client, "text/css",
                        "body{background:#fff;margin:0}");
            else if (path == "/app.js")
                smokeRespond(client, "application/javascript",
                        "window.__ns=1;");
            else if (path == "/img.png")
                smokeRespond(client, "image/png",
                        QByteArray("\x89PNG\r\n\x1a\n", 8)
                        + QByteArray(64, 'p'));
            else if (path == "/api.json")
                smokeRespond(client, "application/json", "{\"ok\":true}");
            else if (path == "/slow.png") {
                // A ~900ms straggler so the waterfall window spans
                // long enough for tick steps and the dense zoom.
                QTimer::singleShot(900, client, [client]() {
                    smokeRespond(client, "image/png",
                            QByteArray(64, 's'));
                });
            } else {
                smokeRespond(client, "text/plain", "nf");
            }
        });
        QObject::connect(client, &QTcpSocket::disconnected, client,
                         &QTcpSocket::deleteLater);
    });

    BidiPanel *panel = new BidiPanel;
    const int panelWidth =
        qEnvironmentVariableIntValue("ARKTOS_BIDI_NET_W");
    panel->resize(panelWidth > 0 ? panelWidth : 980, 460);
    panel->show();

    auto navigated = std::make_shared<bool>(false);
    const QPointer<WebView> liveView(view);
    QTimer *poll = new QTimer(panel);
    QObject::connect(poll, &QTimer::timeout, panel, [=]() mutable {
        QComboBox *combo = panel->findChild<QComboBox *>(
            QStringLiteral("bidiContextCombo"));
        QTableView *netView = panel->findChild<QTableView *>(
            QStringLiteral("bidiNetworkView"));
        if (!combo || !netView)
            return;
        if (!*navigated) {
            // The combo selection is what fires the context-scoped
            // probe commands the bridge attaches on — wait for it,
            // then give attach + Network.enable a beat before the
            // page load so the Document row is captured too.
            if (combo->currentData().toString().isEmpty())
                return;
            *navigated = true;
            const QUrl pageUrl(QStringLiteral(
                "http://127.0.0.1:%1/").arg(port));
            QTimer::singleShot(1500, panel, [liveView, pageUrl]() {
                if (liveView)
                    liveView->loadUrl(pageUrl);
            });
            return;
        }
        QAbstractItemModel *model = netView->model();
        if (!model)
            return;
        // Roles mirror BidiNetworkModel::Role (Qt::UserRole + n).
        const int rows = model->rowCount();
        int started = 0, finished = 0, timed = 0;
        QStringList detail;
        for (int r = 0; r < rows; ++r) {
            const double s = model->data(model->index(r, 0),
                                         Qt::UserRole + 1).toDouble();
            const double e = model->data(model->index(r, 0),
                                         Qt::UserRole + 2).toDouble();
            const double t = model->data(model->index(r, 0),
                                         Qt::UserRole + 9).toDouble();
            if (s >= 0.0)
                ++started;
            if (e >= 0.0)
                ++finished;
            if (t >= 0.0)
                ++timed;
            detail << QStringLiteral("%1[s=%2 e=%3 t=%4]")
                          .arg(model->data(model->index(r, 0)).toString(),
                               QString::number(s, 'f', 1),
                               QString::number(e, 'f', 1),
                               QString::number(t, 'f', 1));
        }
        // Wait for the straggler to complete so the verdict runs on
        // a settled recording.
        if (rows < 4 || finished < 4)
            return;
        // The real user path: switch to the Network tab — the page's
        // first show is what should run the column fit before the
        // waterfall is ever looked at.
        QTabWidget *tabs = panel->findChild<QTabWidget *>();
        for (int i = 0; tabs && i < tabs->count(); ++i) {
            if (tabs->widget(i)->isAncestorOf(netView))
                tabs->setCurrentIndex(i);
        }
        QCoreApplication::processEvents();
        QHeaderView *head = netView->horizontalHeader();
        const int fallCol = model->columnCount() - 1;
        const int fx = head->sectionViewportPosition(fallCol);
        const int fw = head->sectionSize(fallCol);
        const int vw = netView->viewport()->width();
        const QScrollBar *hsb = netView->horizontalScrollBar();
        const QImage shot = netView->viewport()->grab().toImage();
        int colored = 0;
        const int x0 = qMax(0, fx), x1 = qMin(shot.width(), fx + fw);
        for (int y = 0; y < shot.height(); ++y) {
            for (int x = x0; x < x1; ++x) {
                const QRgb p = shot.pixel(x, y);
                const int spread =
                    qMax(qMax(qRed(p), qGreen(p)), qBlue(p))
                    - qMin(qMin(qRed(p), qGreen(p)), qBlue(p));
                if (spread > 40)
                    ++colored;
            }
        }
        const bool onScreen = fx >= 0 && fx < vw;
        const bool ok = started >= 4 && finished >= 4 && timed >= 1
            && onScreen && colored > 40;
        finish(ok, QStringLiteral(
                   "rows=%1 start=%2 end=%3 ttfb=%4 fall[x=%5 w=%6 "
                   "vw=%7 hscroll=%8/%9] barPx=%10 %11")
                   .arg(rows).arg(started).arg(finished).arg(timed)
                   .arg(fx).arg(fw).arg(vw)
                   .arg(hsb ? hsb->value() : -1)
                   .arg(hsb ? hsb->maximum() : -1)
                   .arg(colored).arg(detail.join(QLatin1Char(' '))));
    });
    poll->start(250);
    QTimer::singleShot(45000, panel, [finish]() {
        finish(false, QStringLiteral("timeout waiting for network rows"));
    });
    return application.exec();
#endif
}

// DEVT20: --bidi-sources-smoke drives the REAL BidiPanel's Sources
// tab end to end on a live page — tst_devtools feeds synthesized
// JSON which cannot prove the bridge forwards the Debugger.* event
// stream at all.  The poll stages: context attach -> navigate the
// fixture -> the resource tree enumerates frame+script -> selecting
// the script fills the view through the debugger's own copy -> a
// url:line breakpoint trips the ticking interval into a real
// paused state with call frames -> Resume unwinds the chrome.
int bidiSourcesSmoke(BrowserApplication &application,
                            WebView *view)
{
#ifndef ARKTOS_RUSTCORE
    // Same convention as --bidi-smoke: an absent backend is a skip,
    // not a failure.
    Q_UNUSED(application);
    Q_UNUSED(view);
    qInfo() << "bidi-sources-smoke: SKIP (built without rustcore)";
    return 0;
#else
    auto done = std::make_shared<bool>(false);
    const auto finish = smokeFinish(application,
                                    "bidi-sources-smoke:", done);

    QTcpServer *server = smokeServer(application, finish);
    if (!server)
        return application.exec();
    const quint16 port = server->serverPort();
    // The breakpoint leg relies on line 3 being the counter bump
    // inside tick() — keep it there.
    const QByteArray jsBody = QByteArray(
        "window.__ticks = 0;\n"
        "function tick() {\n"
        "  window.__ticks++;\n"
        "  document.title = 't' + window.__ticks;\n"
        "}\n"
        "setInterval(tick, 120);\n");
    const QByteArray indexBody = QByteArray(
        "<html><head><title>sources-smoke</title>"
        "<link rel=\"stylesheet\" href=\"/style.css\">"
        "<script src=\"/app.js\"></script></head>"
        "<body><p>src</p></body></html>");
    QObject::connect(server, &QTcpServer::newConnection, &application,
                     [server, indexBody, jsBody]() {
        QTcpSocket *client = server->nextPendingConnection();
        auto header = std::make_shared<QByteArray>();
        auto served = std::make_shared<bool>(false);
        QObject::connect(client, &QTcpSocket::readyRead, client,
                         [client, header, served, indexBody, jsBody]() {
            if (*served)
                return;
            header->append(client->readAll());
            const int end = int(header->indexOf("\r\n\r\n"));
            if (end < 0)
                return;
            *served = true;
            const QByteArray line = header->left(end).split('\n')
                                        .first().simplified();
            const QByteArray path = line.split(' ').value(1, "/");
            if (path == "/")
                smokeRespond(client, "text/html", indexBody);
            else if (path == "/app.js")
                smokeRespond(client, "application/javascript", jsBody);
            else if (path == "/style.css")
                smokeRespond(client, "text/css", "body{margin:0}");
            else
                smokeRespond(client, "text/plain", "nf");
        });
        QObject::connect(client, &QTcpSocket::disconnected, client,
                         &QTcpSocket::deleteLater);
    });

    BidiPanel *panel = new BidiPanel;
    panel->resize(900, 480);
    panel->show();

    auto stage = std::make_shared<int>(0);
    auto navigated = std::make_shared<bool>(false);
    const QPointer<WebView> liveView(view);
    QTimer *poll = new QTimer(panel);
    QObject::connect(poll, &QTimer::timeout, panel, [=]() {
        QComboBox *combo = panel->findChild<QComboBox *>(
            QStringLiteral("bidiContextCombo"));
        QTreeWidget *tree = panel->findChild<QTreeWidget *>(
            QStringLiteral("bidiSourcesTree"));
        QPlainTextEdit *srcView = panel->findChild<QPlainTextEdit *>(
            QStringLiteral("bidiSourceView"));
        QSpinBox *bpLine = panel->findChild<QSpinBox *>(
            QStringLiteral("bidiSourcesBpLine"));
        QToolButton *bpSet = panel->findChild<QToolButton *>(
            QStringLiteral("bidiSourcesBpSet"));
        QListWidget *bpList = panel->findChild<QListWidget *>(
            QStringLiteral("bidiSourcesBpList"));
        QListWidget *frames = panel->findChild<QListWidget *>(
            QStringLiteral("bidiSourcesCallStack"));
        QLabel *status = panel->findChild<QLabel *>(
            QStringLiteral("bidiDbgStatus"));
        QToolButton *resume = panel->findChild<QToolButton *>(
            QStringLiteral("bidiDbgResume"));
        if (!combo || !tree || !srcView || !bpLine || !bpSet
            || !bpList || !frames || !status || !resume)
            return;
        if (!*navigated) {
            // The combo selection is what fires the context-scoped
            // probes the bridge attaches on — pin it to THIS view's
            // page target (the browser process exposes sibling
            // targets too, so the first row is not reliably ours),
            // then give attach + Debugger.enable a beat before the
            // page load.
            if (!liveView)
                return;
            const QString want = liveView->page()->devToolsId();
            if (want.isEmpty())
                return;
            int row = -1;
            for (int i = 0; i < combo->count(); ++i) {
                if (combo->itemData(i).toString() == want) {
                    row = i;
                    break;
                }
            }
            if (row < 0)
                return;
            if (combo->currentIndex() != row)
                combo->setCurrentIndex(row);
            *navigated = true;
            const QUrl pageUrl(QStringLiteral(
                "http://127.0.0.1:%1/").arg(port));
            QTimer::singleShot(1500, panel, [liveView, pageUrl]() {
                if (liveView)
                    liveView->loadUrl(pageUrl);
            });
            return;
        }
        switch (*stage) {
        case 0: {
            // DEVT23: hunt the app.js leaf anywhere under the Page
            // root — the navigator is frame -> origin -> path
            // folders, so a leaf can sit at any depth.
            const QString js = QStringLiteral(
                "http://127.0.0.1:%1/app.js").arg(port);
            const std::function<QTreeWidgetItem *(QTreeWidgetItem *)>
                find = [&js, &find](QTreeWidgetItem *it)
                    -> QTreeWidgetItem * {
                for (int i = 0; i < it->childCount(); ++i) {
                    QTreeWidgetItem *c = it->child(i);
                    if (c->data(0, Qt::UserRole).toString() == js)
                        return c;
                    if (QTreeWidgetItem *hit = find(c))
                        return hit;
                }
                return nullptr;
            };
            QTreeWidgetItem *hit = nullptr;
            for (int i = 0; i < tree->topLevelItemCount() && !hit;
                 ++i)
                hit = find(tree->topLevelItem(i));
            if (!hit)
                return;
            tree->setCurrentItem(hit);
            *stage = 1;
            return;
        }
        case 1: {
            // The debugger's own copy of the script lands in the
            // view — then the breakpoint row must be live (the
            // Debugger probe answered) before we arm one.
            if (!srcView->toPlainText().contains(
                    QStringLiteral("setInterval")))
                return;
            if (!bpSet->isEnabled())
                return;
            bpLine->setValue(3);
            bpSet->click();
            *stage = 2;
            return;
        }
        case 2: {
            // The setBreakpointByUrl answer registered the row.
            if (bpList->count() < 1)
                return;
            *stage = 3;
            return;
        }
        case 3: {
            // The ticking interval must trip the breakpoint into a
            // real paused state with call frames.
            if (frames->count() < 1)
                return;
            if (!frames->item(0)->text().contains(
                    QStringLiteral("tick"))) {
                finish(false, QStringLiteral(
                           "paused but wrong frame: %1")
                           .arg(frames->item(0)->text()));
                return;
            }
            resume->click();
            *stage = 4;
            return;
        }
        case 4: {
            // Debugger.resumed cleared the chrome.
            if (frames->count() > 0 || status->isVisible())
                return;
            finish(true, QStringLiteral(
                       "resources+source+bp+pause+resume"));
            return;
        }
        default:
            break;
        }
    });
    poll->start(200);
    QTimer::singleShot(30000, panel, [finish, stage, panel]() {
        QTreeWidget *tree = panel->findChild<QTreeWidget *>(
            QStringLiteral("bidiSourcesTree"));
        QComboBox *combo = panel->findChild<QComboBox *>(
            QStringLiteral("bidiContextCombo"));
        QStringList dump;
        if (tree) {
            const std::function<void(QTreeWidgetItem *, int)> dump1 =
                [&dump, &dump1](QTreeWidgetItem *it, int depth) {
                dump << QString(qsizetype(depth) * 2, QLatin1Char(' '))
                        + it->text(0);
                for (int i = 0; i < it->childCount(); ++i)
                    dump1(it->child(i), depth + 1);
            };
            for (int i = 0; i < tree->topLevelItemCount(); ++i)
                dump1(tree->topLevelItem(i), 0);
        }
        finish(false, QStringLiteral(
                   "timeout in stage %1 ctx=[%2] tree=[%3]")
                   .arg(*stage)
                   .arg(combo ? combo->currentData().toString()
                              : QStringLiteral("?"))
                   .arg(dump.join(QLatin1Char('|'))));
    });
    return application.exec();
#endif
}

// DEVT21: --bidi-perfmem-smoke drives the REAL BidiPanel's
// Performance + Memory tabs end to end on a live page — tst_devtools
// feeds synthesized JSON which cannot prove the Profiler/HeapProfiler
// captures answer on a real endpoint.  The poll stages: context
// attach -> navigate the busy fixture -> probes apply -> the metrics
// poll ticks with nonzero counters -> a ~1.5s Profiler.start/stop
// capture fills the self/total table -> allocation sampling fills the
// heap table -> the heap summary reports used/total plus site count.
int bidiPerfMemSmoke(BrowserApplication &application,
                            WebView *view)
{
#ifndef ARKTOS_RUSTCORE
    // Same convention as --bidi-smoke: an absent backend is a skip,
    // not a failure.
    Q_UNUSED(application);
    Q_UNUSED(view);
    qInfo() << "bidi-perfmem-smoke: SKIP (built without rustcore)";
    return 0;
#else
    auto done = std::make_shared<bool>(false);
    const auto finish = smokeFinish(application,
                                    "bidi-perfmem-smoke:", done);

    QTcpServer *server = smokeServer(application, finish);
    if (!server)
        return application.exec();
    const quint16 port = server->serverPort();
    // Named functions doing measurable CPU work plus steady
    // allocation — the profiler needs self time and the heap
    // sampler needs live allocation sites.
    const QByteArray indexBody = QByteArray(
        "<html><head><title>perfmem-smoke</title><script>\n"
        "window.__junk = [];\n"
        "function spin(n) { var s = 0;\n"
        "  for (var i = 0; i < n; i++) s += Math.sqrt(i);\n"
        "  return s; }\n"
        "function alloc() {\n"
        "  for (var i = 0; i < 4000; i++)\n"
        "    window.__junk.push({a: i, b: 'x' + i}); }\n"
        "setInterval(function() { spin(300000); alloc(); }, 80);\n"
        "</script></head><body><p>pm</p></body></html>");
    QObject::connect(server, &QTcpServer::newConnection, &application,
                     [server, indexBody]() {
        QTcpSocket *client = server->nextPendingConnection();
        auto served = std::make_shared<bool>(false);
        QObject::connect(client, &QTcpSocket::readyRead, client,
                         [client, served, indexBody]() {
            if (*served)
                return;
            if (client->readAll().indexOf("\r\n\r\n") < 0)
                return;
            *served = true;
            client->write("HTTP/1.1 200 OK\r\nContent-Type: text/html"
                          "\r\nContent-Length: "
                          + QByteArray::number(indexBody.size())
                          + "\r\nConnection: close\r\n\r\n"
                          + indexBody);
            client->disconnectFromHost();
        });
        QObject::connect(client, &QTcpSocket::disconnected, client,
                         &QTcpSocket::deleteLater);
    });

    BidiPanel *panel = new BidiPanel;
    panel->resize(900, 480);
    panel->show();

    auto stage = std::make_shared<int>(0);
    auto navigated = std::make_shared<bool>(false);
    auto cpuStopAt = std::make_shared<qint64>(0);
    const QPointer<WebView> liveView(view);
    QTimer *poll = new QTimer(panel);
    QObject::connect(poll, &QTimer::timeout, panel, [=]() {
        QComboBox *combo = panel->findChild<QComboBox *>(
            QStringLiteral("bidiContextCombo"));
        QTabWidget *tabs = panel->findChild<QTabWidget *>();
        QWidget *perfPage = panel->findChild<QWidget *>(
            QStringLiteral("bidiPerfPage"));
        QWidget *memPage = panel->findChild<QWidget *>(
            QStringLiteral("bidiMemoryPage"));
        QTableWidget *metrics = panel->findChild<QTableWidget *>(
            QStringLiteral("bidiPerfMetrics"));
        QTableWidget *cpu = panel->findChild<QTableWidget *>(
            QStringLiteral("bidiPerfCpu"));
        QToolButton *record = panel->findChild<QToolButton *>(
            QStringLiteral("bidiPerfRecord"));
        QTableWidget *heap = panel->findChild<QTableWidget *>(
            QStringLiteral("bidiMemoryHeap"));
        QToolButton *collect = panel->findChild<QToolButton *>(
            QStringLiteral("bidiMemoryCollect"));
        QToolButton *snap = panel->findChild<QToolButton *>(
            QStringLiteral("bidiMemorySnapshot"));
        QLabel *memStatus = panel->findChild<QLabel *>(
            QStringLiteral("bidiMemoryStatus"));
        if (!combo || !tabs || !perfPage || !memPage || !metrics
            || !cpu || !record || !heap || !collect || !snap
            || !memStatus)
            return;
        if (!*navigated) {
            // Pin the combo to THIS view's page target — the browser
            // exposes sibling targets too (same convention as
            // --bidi-sources-smoke).
            if (!liveView)
                return;
            const QString want = liveView->page()->devToolsId();
            if (want.isEmpty())
                return;
            int row = -1;
            for (int i = 0; i < combo->count(); ++i) {
                if (combo->itemData(i).toString() == want) {
                    row = i;
                    break;
                }
            }
            if (row < 0)
                return;
            if (combo->currentIndex() != row)
                combo->setCurrentIndex(row);
            *navigated = true;
            const QUrl pageUrl(QStringLiteral(
                "http://127.0.0.1:%1/").arg(port));
            QTimer::singleShot(1500, panel, [liveView, pageUrl]() {
                if (liveView)
                    liveView->loadUrl(pageUrl);
            });
            return;
        }
        switch (*stage) {
        case 0:
            // Land on the Performance tab — once the probes apply,
            // applyDomainSupport arms the metrics poll itself.
            tabs->setCurrentWidget(perfPage);
            *stage = 1;
            return;
        case 1: {
            // Live metrics — require rows AND a nonzero counter; a
            // dead endpoint paints nothing.
            if (metrics->rowCount() < 1)
                return;
            bool nonzero = false;
            for (int i = 0; i < metrics->rowCount(); ++i) {
                QTableWidgetItem *v = metrics->item(i, 1);
                if (v && !v->text().startsWith(QLatin1Char('0'))
                    && v->text() != QLatin1String("-"))
                    nonzero = true;
            }
            if (!nonzero)
                return;
            if (!record->isEnabled())
                return;
            record->setChecked(true);
            *cpuStopAt = QDateTime::currentMSecsSinceEpoch() + 1500;
            *stage = 2;
            return;
        }
        case 2:
            if (QDateTime::currentMSecsSinceEpoch() < *cpuStopAt)
                return;
            record->setChecked(false);
            *stage = 3;
            return;
        case 3: {
            // The busy fixture must produce >0 rows with plausible
            // self time.
            if (cpu->rowCount() < 1)
                return;
            bool self = false;
            for (int i = 0; i < cpu->rowCount(); ++i) {
                QTableWidgetItem *v = cpu->item(i, 1);
                if (v) {
                    QString t = v->text();
                    t.remove(QLatin1String(" ms"));
                    if (t.toDouble() > 0.0)
                        self = true;
                }
            }
            if (!self) {
                finish(false, QStringLiteral(
                           "cpu profile rows but zero self time"));
                return;
            }
            if (!collect->isEnabled() || !snap->isEnabled())
                return;
            tabs->setCurrentWidget(memPage);
            collect->click();
            *stage = 4;
            return;
        }
        case 4:
            // The 2s allocation sample must produce site rows.
            if (heap->rowCount() < 1)
                return;
            snap->click();
            *stage = 5;
            return;
        case 5:
            // The summary line composes used/total + site count
            // once both legs answered.
            if (!memStatus->text().contains(
                    QStringLiteral("used of"))
                || !memStatus->text().contains(
                    QStringLiteral("allocation sites")))
                return;
            finish(true, QStringLiteral(
                     "metrics+cpu+heap+summary"));
            return;
        default:
            break;
        }
    });
    poll->start(200);
    QTimer::singleShot(40000, panel, [finish, stage, panel]() {
        QTableWidget *metrics = panel->findChild<QTableWidget *>(
            QStringLiteral("bidiPerfMetrics"));
        QTableWidget *cpu = panel->findChild<QTableWidget *>(
            QStringLiteral("bidiPerfCpu"));
        QTableWidget *heap = panel->findChild<QTableWidget *>(
            QStringLiteral("bidiMemoryHeap"));
        QLabel *memStatus = panel->findChild<QLabel *>(
            QStringLiteral("bidiMemoryStatus"));
        QLabel *perfOff = panel->findChild<QLabel *>(
            QStringLiteral("bidiPerfOffline"));
        QLabel *memOff = panel->findChild<QLabel *>(
            QStringLiteral("bidiMemoryOffline"));
        finish(false, QStringLiteral(
                   "timeout in stage %1 metrics=%2 cpu=%3 heap=%4 "
                   "memStatus=[%5] perfOff=[%6] memOff=[%7]")
                   .arg(*stage)
                   .arg(metrics ? metrics->rowCount() : -1)
                   .arg(cpu ? cpu->rowCount() : -1)
                   .arg(heap ? heap->rowCount() : -1)
                   .arg(memStatus ? memStatus->text()
                                  : QStringLiteral("?"))
                   .arg(perfOff && perfOff->isVisible()
                        ? perfOff->text() : QStringLiteral("-"))
                   .arg(memOff && memOff->isVisible()
                        ? memOff->text() : QStringLiteral("-")));
    });
    return application.exec();
#endif
}

int startPageSmoke(BrowserApplication &application, WebView *view)
{
    AdBlockManager *manager = AdBlockManager::instance();
    AdBlockSubscription *custom = manager->customRules();
    if (!custom->isEnabled())
        custom->setEnabled(true);
    custom->addRule(AdBlockRule(QLatin1String("*$script,redirect-rule=noopjs")));
    custom->addRule(AdBlockRule(QLatin1String("qwebchannel.js$script")));
    custom->addRule(AdBlockRule(QLatin1String("arktos.svg$image")));
    // addRule -> rulesChanged -> queued matcher rebuild; force it so
    // the snapshot is armed before the first load, then confirm it
    // through the IO-thread view of the rules — a run whose blocker
    // is off or whose rules parsed inert could not catch the stall
    // it exists to catch.
    AdBlockNetwork *network = manager->network();
    network->rebuildRules();
    const AdBlockDecision probe = network->match(
        QUrl(QLatin1String("http://start01.invalid/probe.js")),
        QUrl(), int(QWebEngineUrlRequestInfo::ResourceTypeScript));
    if (!manager->isEnabled()
        || probe.action == AdBlockDecision::Allow) {
        qInfo() << "startpage-smoke: FAIL (hostile rules not armed:"
                << "enabled" << manager->isEnabled()
                << "probe action" << int(probe.action) << ")";
        return 1;
    }

    const QUrl startUrl(QLatin1String("qrc:/startpage.html"));
    const int iterationCount = 50;
    auto iteration = std::make_shared<int>(0);
    // phaseDone: true while waiting on loadFinished, false while the
    // poll below verifies the channel.  Late JS results from an
    // earlier tick drop out on it.
    auto phaseDone = std::make_shared<bool>(true);
    auto verifyTicks = std::make_shared<int>(0);

    // The deadline is the stall tripwire — a poisoned qrc
    // subresource keeps isLoading() true forever.
    QTimer *deadline = new QTimer(&application);
    deadline->setSingleShot(true);
    QObject::connect(deadline, &QTimer::timeout, &application,
                     [&application, iteration]() {
        qInfo() << "startpage-smoke: FAIL (iteration" << *iteration
                << "stalled)";
        application.exit(1);
    });

    // init()'s handshake runs at onload; by loadFinished the channel
    // client exists iff 'arktos' was registered in time.  The probe
    // reports the whole page-side state so a failure says which
    // layer broke, and arms a searchUrl() round-trip once the
    // client is live.
    const QString probeJs = QStringLiteral(
        "(function(){"
        "  var s = document.getElementById('searchButton');"
        "  var e = document.getElementById('lineEdit');"
        "  var ready = (typeof arktos === 'object' && arktos !== null)"
        "      && document.title.length > 0"
        "      && !!s && s.value.length > 0"
        "      && !!e && e.placeholder.length > 0;"
        "  if (ready && !window.__spArmed) {"
        "      window.__spArmed = true;"
        "      window.__spUrl = '';"
        "      arktos.searchUrl('start01probe', function(u) {"
        "          window.__spUrl = String(u); });"
        "  }"
        "  return [(ready ? 1 : 0),"
        "      (typeof window.__arktosMainCall),"
        "      (arktos === null ? 'null' : typeof arktos),"
        "      document.title,"
        "      (s ? s.value : 'MISSING'),"
        "      (e ? e.placeholder : 'MISSING'),"
        "      (window.__spUrl || '')].join('|');"
        "})()");

    std::function<void()> startLoad;
    QTimer *poll = new QTimer(&application);
    QObject::connect(poll, &QTimer::timeout, &application,
        [view, &application, iteration, phaseDone, verifyTicks, poll,
         probeJs, &startLoad]() {
        if (*phaseDone)
            return;
        view->webPage()->runJavaScript(probeJs,
            [&application, iteration, phaseDone, verifyTicks,
             poll, &startLoad](const QVariant &result) {
            if (*phaseDone)
                return;
            const QStringList parts =
                result.toString().split(QLatin1Char('|'));
            const bool ready = parts.value(0) == QLatin1String("1");
            const QString searchUrl = parts.value(6);
            if (ready && searchUrl.startsWith(QLatin1String("http"))) {
                *phaseDone = true;
                poll->stop();
                qInfo() << "startpage-smoke: load" << *iteration
                        << "ok —" << parts.value(3)
                        << "| engine" << parts.value(5)
                        << "| search" << searchUrl;
                startLoad();
                return;
            }
            if (++*verifyTicks > 60) {
                *phaseDone = true;
                poll->stop();
                qInfo() << "startpage-smoke: FAIL (iteration"
                        << *iteration << "channel never resolved:"
                        << result.toString() << ")";
                application.exit(1);
            }
        });
    });

    QObject::connect(view, &QWebEngineView::loadFinished, &application,
        [view, &application, startUrl, iteration, phaseDone,
         verifyTicks, poll, deadline](bool ok) {
        // The smoke issues the only navigations, so a finish while
        // the start page is committed is this iteration's.
        if (!*phaseDone || view->webPage()->isLoading()
            || view->url() != startUrl)
            return;
        if (!ok) {
            qInfo() << "startpage-smoke: FAIL (iteration" << *iteration
                    << "loadFinished false)";
            application.exit(1);
            return;
        }
        *phaseDone = false;
        *verifyTicks = 0;
        deadline->start(8000);
        poll->start(50);
    });

    startLoad = [view, startUrl, iteration, phaseDone, deadline,
                 &application]() {
        if (++*iteration > iterationCount) {
            qInfo() << "startpage-smoke: PASS (" << iterationCount
                    << "loads, channel resolved on every one)";
            application.exit(0);
            return;
        }
        deadline->start(5000);
        view->loadUrl(startUrl);
    };
    startLoad();
    return application.exec();
}

// SLEEP01: /proc helpers for the sleeping-tabs smoke — the RSS and
// renderer counters below read this process plus its whole child
// subtree (QtWebEngineProcess renderers/gpu/utility are children), so
// a discard sweep's reclaimed memory is observable.  Linux only; the
// counters return -1 elsewhere so the caller can skip the check.
// Child-pid map of /proc — shared by the RSS and renderer counters.
static QHash<int, QList<int>> processChildren()
{
    QHash<int, QList<int>> children;
#if defined(Q_OS_LINUX)
    const QDir proc(QStringLiteral("/proc"));
    const QStringList entries = proc.entryList(QDir::Dirs | QDir::NoDotAndDotDot);
    for (const QString &entry : entries) {
        bool ok = false;
        const int pid = entry.toInt(&ok);
        if (!ok)
            continue;
        QFile statFile(QStringLiteral("/proc/%1/stat").arg(pid));
        if (!statFile.open(QIODevice::ReadOnly))
            continue;
        const QByteArray stat = statFile.readAll();
        // comm may itself contain ')' — the fields begin after the
        // LAST one, so scan from the end.
        const int rparen = int(stat.lastIndexOf(')'));
        if (rparen < 0)
            continue;
        const QList<QByteArray> fields =
            stat.mid(rparen + 1).simplified().split(' ');
        // fields[0] = state, fields[1] = ppid.
        if (fields.size() < 2)
            continue;
        children[fields[1].toInt()].append(pid);
    }
#endif
    return children;
}

static QList<int> processTreePids()
{
    QList<int> tree;
#if defined(Q_OS_LINUX)
    const QHash<int, QList<int>> children = processChildren();
    QList<int> queue{int(::getpid())};
    QSet<int> seen{int(::getpid())};
    while (!queue.isEmpty()) {
        const int pid = queue.takeFirst();
        tree.append(pid);
        const QList<int> kids = children.value(pid);
        for (const int child : kids) {
            if (!seen.contains(child)) {
                seen.insert(child);
                queue.append(child);
            }
        }
    }
#endif
    return tree;
}

// QtWebEngineProcess children running with --type=renderer — each
// discarded site should retire one.
int rendererProcessCount()
{
#if defined(Q_OS_LINUX)
    int count = 0;
    const QList<int> tree = processTreePids();
    for (const int pid : tree) {
        QFile cmdlineFile(QStringLiteral("/proc/%1/cmdline").arg(pid));
        if (!cmdlineFile.open(QIODevice::ReadOnly))
            continue;
        if (cmdlineFile.readAll().contains("--type=renderer"))
            ++count;
    }
    return count;
#else
    return -1;
#endif
}

qint64 processTreeRssKb()
{
#if defined(Q_OS_LINUX)
    const QList<int> tree = processTreePids();
    qint64 total = 0;
    for (const int pid : tree) {
        QFile statusFile(QStringLiteral("/proc/%1/status").arg(pid));
        if (!statusFile.open(QIODevice::ReadOnly))
            continue;
        const QList<QByteArray> lines = statusFile.readAll().split('\n');
        for (const QByteArray &line : lines) {
            if (line.startsWith("VmRSS:")) {
                total += line.mid(6).trimmed()
                             .split(' ').first().toLongLong();
                break;
            }
        }
    }
    return total;
#else
    return -1;
#endif
}

// SAND01: --sandbox-probe runs INSIDE a bwrap invocation (spawned by
// --sandbox-smoke, or by hand) and reports what the mounted filesystem
// looks like from in there.  workdir is the parent-prepared fixture:
// allowed.txt reads back, deny/ is a masked directory (a tmpfs — empty
// view, writes land nowhere), secretfile.txt is a masked file
// (a /dev/null bind — opens but reads empty).  The parent asserts the
// host-side view afterwards, so the transient write proves the mask.
int sandboxProbe(BrowserApplication &application, WebView *view,
                        const QString &workdir)
{
    bool ok = true;
    const auto report = [&ok](const QString &name, bool pass) {
        qInfo() << "sandbox-probe:" << name
                << (pass ? "PASS" : "FAIL");
        ok = ok && pass;
    };

    report(QStringLiteral("env-marker"),
           qEnvironmentVariable("ARKTOS_SANDBOXED")
               == QLatin1String("bwrap"));

    QFile allowed(workdir + QStringLiteral("/allowed.txt"));
    report(QStringLiteral("read-allowed"),
           allowed.open(QIODevice::ReadOnly)
               && allowed.readAll() == "hello-sandbox");

    const QDir deniedDir(workdir + QStringLiteral("/deny"));
    QFile deniedSecret(
        deniedDir.filePath(QStringLiteral("secret.txt")));
    report(QStringLiteral("denied-dir-empty"),
           deniedDir.entryList(QDir::AllEntries | QDir::NoDotAndDotDot)
                   .isEmpty()
               && !deniedSecret.open(QIODevice::ReadOnly));

    QFile maskedFile(workdir + QStringLiteral("/secretfile.txt"));
    const bool maskedOpened = maskedFile.open(QIODevice::ReadOnly);
    report(QStringLiteral("denied-file-empty"),
           !maskedOpened || maskedFile.readAll().isEmpty());
    maskedFile.close();

    QFile written(workdir + QStringLiteral("/written-by-probe"));
    report(QStringLiteral("write-allowed"),
           written.open(QIODevice::WriteOnly)
               && written.write("from-inside") != -1);
    written.close();

    // Writing into the masked directory succeeds inside the tmpfs —
    // the parent's host-side check (the file must NOT exist) is what
    // makes the result meaningful.
    {
        QFile transient(
            deniedDir.filePath(QStringLiteral("evil.txt")));
        if (transient.open(QIODevice::WriteOnly))
            transient.write("x");
    }

    // The probe's own profile check: a file anywhere in $HOME outside
    // the denylist must be writable — downloads rely on this.
    const QString homeProbe = QDir::homePath()
        + QStringLiteral("/.arktos-sandbox-probe-write");
    QFile homeFile(homeProbe);
    const bool homeOk = homeFile.open(QIODevice::WriteOnly)
        && homeFile.write("x") != -1;
    homeFile.close();
    QFile::remove(homeProbe);
    report(QStringLiteral("home-write"), homeOk);

    // The page load (about:blank, already navigated by the standalone
    // harness) proves the engine itself works inside the wrap.
    QObject::connect(view, &QWebEngineView::loadFinished, &application,
                     [&application, &ok](bool loaded) {
        qInfo() << "sandbox-probe: engine-load"
                << (loaded ? "PASS" : "FAIL");
        ok = ok && loaded;
        qInfo() << "sandbox-probe: RESULT" << (ok ? "PASS" : "FAIL");
        application.exit(ok ? 0 : 1);
    });
    QTimer::singleShot(20000, &application, [&application]() {
        qInfo() << "sandbox-probe: FAIL (timeout)";
        application.exit(1);
    });
    return application.exec();
}

// SAND01: --sandbox-smoke — the end-to-end verification.  This process
// stays unwrapped (the flag makes it a standalone run, and only
// browsing launches self-wrap); it spawns real bwrap children against
// a fixture directory to prove the denylist hides files and
// directories, ordinary writes pass through, the engine runs inside
// the wrap, the real self-reexec path wraps browsing sessions, and a
// missing bwrap degrades to a warning rather than a failure.
int sandboxSmoke()
{
    bool ok = true;
    const auto report = [&ok](const QString &name, bool pass) {
        qInfo() << "sandbox-smoke:" << name
                << (pass ? "PASS" : "FAIL");
        ok = ok && pass;
    };

    const QString bwrap =
        QStandardPaths::findExecutable(QStringLiteral("bwrap"));
    if (bwrap.isEmpty()) {
        qInfo() << "sandbox-smoke: SKIP (bwrap not installed)";
        return 0;
    }

    const QString program = QCoreApplication::applicationFilePath();
    QTemporaryDir work;
    if (!work.isValid()) {
        report(QStringLiteral("fixture-dir"), false);
        return 1;
    }
    const QString dir = work.path();
    const auto writeFixture = [](const QString &path,
                                 const QByteArray &data) {
        QFile file(path);
        return file.open(QIODevice::WriteOnly) && file.write(data) != -1;
    };
    QDir().mkpath(dir + QStringLiteral("/deny"));
    const bool fixture = writeFixture(
            dir + QStringLiteral("/allowed.txt"), "hello-sandbox")
        && writeFixture(dir + QStringLiteral("/deny/secret.txt"),
                        "topsecret")
        && writeFixture(dir + QStringLiteral("/secretfile.txt"),
                        "filesecret");
    report(QStringLiteral("fixture"), fixture);

    const QProcessEnvironment baseEnv =
        QProcessEnvironment::systemEnvironment();
    const auto runChild = [](const QString &childProgram,
                             const QStringList &arguments,
                             const QProcessEnvironment &environment,
                             QByteArray *output,
                             int timeoutMs = 240000) {
        QProcess child;
        child.setProgram(childProgram);
        child.setArguments(arguments);
        child.setProcessEnvironment(environment);
        child.start();
        if (!child.waitForFinished(timeoutMs)) {
            child.kill();
            child.waitForFinished(5000);
        }
        *output = child.readAllStandardOutput()
            + child.readAllStandardError();
        return child.exitStatus() == QProcess::NormalExit
            && child.exitCode() == 0;
    };

    // Stage 1: a wrapped probe child with the fixture appended to the
    // real denylist — the generated argv drives bwrap verbatim.
    SandboxPolicy policy = SandboxPolicy::defaultPolicy();
    policy.deniedDirs << dir + QStringLiteral("/deny");
    policy.deniedFiles << dir + QStringLiteral("/secretfile.txt");
    QStringList command = BwrapGenerator::commandLine(
        policy, program,
        {QStringLiteral("--sandbox-probe=") + dir});
    command[0] = bwrap;
    QByteArray out;
    QProcessEnvironment env = baseEnv;
    env.remove(QStringLiteral("ARKTOS_SANDBOXED"));
    const bool probeOk = runChild(command.takeFirst(), command, env,
                                  &out)
        && out.contains("sandbox-probe: RESULT PASS");
    if (!probeOk)
        qInfo() << "sandbox-smoke: probe output:\n" << out;
    report(QStringLiteral("probe-child"), probeOk);
    report(QStringLiteral("denied-write-hidden"),
           !QFile::exists(dir + QStringLiteral("/deny/evil.txt")));
    report(QStringLiteral("write-through"),
           QFile::exists(dir + QStringLiteral("/written-by-probe")));
    {
        QFile secret(dir + QStringLiteral("/deny/secret.txt"));
        report(QStringLiteral("host-secret-intact"),
               secret.open(QIODevice::ReadOnly)
                   && secret.readAll() == "topsecret");
    }

    // Stage 2: the real self-wrap path — ARKTOS_SANDBOX_FORCE wraps the
    // flagged run through maybeReexec(); the wrapped --sandbox-status
    // reports the marker only a bwrap child can see.
    env.insert(QStringLiteral("ARKTOS_SANDBOX_FORCE"),
               QStringLiteral("1"));
    const bool selfWrap = runChild(
        program, {QStringLiteral("--sandbox-status")}, env, &out)
        && out.contains("this process sandboxed: yes")
        && out.contains("backend: bwrap");
    report(QStringLiteral("self-wrap"), selfWrap);

    // Stage 3: a real browsing run inside the wrap.
    const bool wrappedBrowse = runChild(
        program, {QStringLiteral("--quit-after-load")}, env, &out);
    report(QStringLiteral("wrapped-browse"), wrappedBrowse);

    // Stage 4: graceful fallback — bwrap resolution fails and the run
    // continues unsandboxed with a warning instead of failing.
    env.insert(QStringLiteral("ARKTOS_BWRAP"),
               QStringLiteral("/nonexistent/bwrap"));
    const bool fallback = runChild(
        program, {QStringLiteral("--quit-after-load")}, env, &out)
        && out.contains("running without");
    report(QStringLiteral("missing-bwrap-fallback"), fallback);
    env.remove(QStringLiteral("ARKTOS_BWRAP"));

    // Stage 5: the generated launcher script, executed from a scratch
    // bindir — it must wrap (status reports the marker) and honour
    // ARKTOS_NO_SANDBOX.
    QDir().mkpath(dir + QStringLiteral("/bin"));
    const QString binDir = dir + QStringLiteral("/bin");
    const QString scriptPath = binDir + QStringLiteral("/arktos-sandbox");
    bool scriptOk = QFile::link(program, binDir + QStringLiteral("/arktos"));
    {
        QFile script(scriptPath);
        scriptOk = scriptOk && script.open(QIODevice::WriteOnly);
        if (scriptOk) {
            script.write(BwrapGenerator::launcherScript().toUtf8());
            script.close();
            script.setPermissions(QFile::ReadOwner | QFile::WriteOwner
                | QFile::ExeOwner | QFile::ReadGroup | QFile::ExeGroup
                | QFile::ReadOther | QFile::ExeOther);
        }
    }
    env.remove(QStringLiteral("ARKTOS_SANDBOX_FORCE"));
    const bool scriptWraps = scriptOk
        && runChild(scriptPath, {QStringLiteral("--sandbox-status")},
                    env, &out)
        && out.contains("this process sandboxed: yes");
    report(QStringLiteral("launcher-script-wraps"), scriptWraps);
    env.insert(QStringLiteral("ARKTOS_NO_SANDBOX"), QStringLiteral("1"));
    const bool scriptHatch = runChild(
        scriptPath, {QStringLiteral("--sandbox-status")}, env, &out)
        && out.contains("this process sandboxed: no");
    report(QStringLiteral("launcher-script-hatch"), scriptHatch);

    qInfo() << "sandbox-smoke:" << (ok ? "PASS" : "FAIL");
    return ok ? 0 : 1;
}

// ENG06(b): --engine-smoke — the engine matrix.  The same scripted
// round-trip runs against every registered backend — navigate a
// data: document and record the observable signal sequence, then
// zoom, find and script-eval — so the engine-neutral contract
// (loadStarted precedes loadFinished, urlChanged echoes the request,
// progress reaches 100, zoom round-trips) is asserted per backend
// and the per-backend traces are diffed pairwise.  Surfaces a
// capability table already declares absent (find matches, script
// results) are reported as divergences, not failed — the parity the
// interface promises is what gets asserted.
int engineSmoke()
{
    bool ok = true;
    const auto report = [&ok](const QString &backend,
                              const QString &name, bool pass) {
        qInfo() << "engine-smoke:" << backend << name
                << (pass ? "PASS" : "FAIL");
        ok = ok && pass;
    };

    struct Trace {
        QString id;
        QStringList events;     // ordered observable signals
        QStringList urls;       // urlChanged sequence
        QList<int> progress;    // loadProgress sequence
        QStringList titles;     // titleChanged sequence
        bool started = false;
        bool finished = false;
        bool loadOk = false;
        QUrl finalUrl;
        qreal zoom = -1;
        int findMatches = -1;
        bool scriptRan = false;
        bool scriptSawCallback = false;
        QVariant scriptResult;
    };

    // A file:// fixture rather than a data: url — QtWebEngine's
    // find-in-page only counts matches once the renderer owns a real
    // frame, and file: round-trips identically through every backend
    // the smoke drives (servo included).
    const QString fixturePath = QDir::temp().filePath(
        QLatin1String("arktos-engine-smoke.html"));
    {
        QFile fixture(fixturePath);
        if (!fixture.open(QIODevice::WriteOnly)) {
            qInfo() << "engine-smoke: FAIL (cannot write fixture)";
            return 1;
        }
        fixture.write("<html><head><title>EngineSmokeProbe</title>"
                      "</head><body><p>needle one</p><p>haystack</p>"
                      "<p>needle two</p></body></html>");
    }
    const QUrl probe = QUrl::fromLocalFile(fixturePath);

    const auto pumpUntil = [](const std::function<bool()> &done,
                              qint64 timeoutMs) {
        QElapsedTimer timer;
        timer.start();
        while (!done() && timer.elapsed() < timeoutMs)
            QCoreApplication::processEvents(QEventLoop::AllEvents, 50);
    };

    QList<Trace> traces;
    const QList<Engine::Backend *> backendList = EngineRegistry::backends();
    report(QStringLiteral("matrix"), QStringLiteral("backends"),
           !backendList.isEmpty());
    for (Engine::Backend *backend : backendList) {
        Trace trace;
        trace.id = backend->id();
        QWidget host;
        host.resize(800, 600);
        host.show();

        Engine::ProfileOptions options;
        options.offTheRecord = true;
        Engine::Profile *profile =
            backend->createProfile(options, &host);
        report(trace.id, QStringLiteral("profile"), profile != nullptr);
        // A registered backend that declares it cannot host a page
        // right now skips the page/view legs — the declared reason is
        // the honest report, not a FAIL on a surface the backend
        // never claimed.
        const QString unavailable = backend->pageUnavailableReason();
        Engine::Page *page = nullptr;
        QWidget *view = nullptr;
        if (!unavailable.isEmpty()) {
            qInfo() << "engine-smoke:" << trace.id
                    << "page/view skipped:" << unavailable;
        } else {
            page = profile ? backend->createPage(profile, &host)
                           : nullptr;
            report(trace.id, QStringLiteral("page"), page != nullptr);
            view = page ? backend->createView(page, &host) : nullptr;
            report(trace.id, QStringLiteral("view"), view != nullptr);
            if (view)
                view->resize(800, 600);
        }
        if (!page)
            continue;

        QObject::connect(page, &Engine::Page::loadStarted, &host,
                         [&trace]() {
                             trace.started = true;
                             trace.events << QStringLiteral("loadStarted");
                         });
        QObject::connect(page, &Engine::Page::loadProgress, &host,
                         [&trace](int p) {
                             trace.progress << p;
                             trace.events << QStringLiteral("loadProgress");
                         });
        QObject::connect(page, &Engine::Page::loadFinished, &host,
                         [&trace](bool success) {
                             trace.finished = true;
                             trace.loadOk = success;
                             trace.events << QStringLiteral("loadFinished");
                         });
        QObject::connect(page, &Engine::Page::urlChanged, &host,
                         [&trace](const QUrl &u) {
                             trace.urls << u.toString();
                             trace.events << QStringLiteral("urlChanged");
                         });
        QObject::connect(page, &Engine::Page::titleChanged, &host,
                         [&trace](const QString &t) {
                             trace.titles << t;
                             trace.events << QStringLiteral("titleChanged");
                         });
        QObject::connect(page, &Engine::Page::findTextFinished, &host,
                         [&trace](const Engine::FindResult &r) {
                             trace.findMatches = r.numberOfMatches;
                         });

        // Let any init navigation settle before the scripted load —
        // a backend may start an about:blank load on view attach
        // (servo does) and a probe issued while that is still
        // in-flight can be dropped entirely.  Wait for the init
        // loadFinished, or for the observable stream to go quiet.
        {
            QElapsedTimer settle;
            settle.start();
            int quietCount = -1;
            qint64 quietSince = -1;
            while (settle.elapsed() < 15000 && !trace.finished) {
                QCoreApplication::processEvents(QEventLoop::AllEvents,
                                                100);
                if (trace.events.count() != quietCount) {
                    quietCount = int(trace.events.count());
                    quietSince = settle.elapsed();
                } else if (settle.elapsed()
                           - (quietSince < 0 ? 0 : quietSince) > 1500) {
                    break;
                }
            }
            // Scripted-nav recording starts clean from here —
            // init-lifecycle emissions are not part of the trace.
            trace.events.clear();
            trace.urls.clear();
            trace.progress.clear();
            trace.titles.clear();
            trace.started = false;
            trace.finished = false;
            trace.loadOk = false;
        }

        // Navigation: the hard contract, identical for every backend.
        page->load(probe);
        pumpUntil([&trace]() { return trace.finished; }, 30000);
        trace.finalUrl = page->url();
        report(trace.id, QStringLiteral("load-finished"),
               trace.finished && trace.loadOk);
        const int startedAt =
            int(trace.events.indexOf(QStringLiteral("loadStarted")));
        const int finishedAt =
            int(trace.events.lastIndexOf(QStringLiteral("loadFinished")));
        report(trace.id, QStringLiteral("signal-order"),
               startedAt >= 0 && finishedAt > startedAt);
        report(trace.id, QStringLiteral("url-echo"),
               trace.finalUrl == probe
                   || trace.urls.contains(probe.toString()));
        report(trace.id, QStringLiteral("progress-complete"),
               !trace.progress.isEmpty() && trace.progress.last() == 100);

        // Zoom: a pure engine-side setting — every backend round-trips.
        page->setZoomFactor(1.25);
        pumpUntil([&page]() {
                return qAbs(page->zoomFactor() - 1.25) < 0.001;
            }, 2000);
        trace.zoom = page->zoomFactor();
        report(trace.id, QStringLiteral("zoom-roundtrip"),
               qAbs(trace.zoom - 1.25) < 0.001);

        // Find: the match count is capability-shaped (a backend with
        // no find-in-page still must emit findTextFinished).
        page->findText(QStringLiteral("smoke-needle"), {});
        pumpUntil([&trace]() { return trace.findMatches >= 0; }, 5000);
        report(trace.id, QStringLiteral("find-answered"),
               trace.findMatches >= 0);

        // Script eval: only asserted where the capability table
        // claims a two-way result channel.
        if (backend->capabilities().scriptEvaluation) {
            trace.scriptRan = true;
            page->runJavaScript(QStringLiteral("1+1"),
                                [&trace](const QVariant &v) {
                                    trace.scriptSawCallback = true;
                                    trace.scriptResult = v;
                                });
            pumpUntil([&trace]() { return trace.scriptSawCallback; },
                      5000);
            report(trace.id, QStringLiteral("script-eval"),
                   trace.scriptSawCallback && trace.scriptResult == 2);
        }

        qInfo() << "engine-smoke: trace" << trace.id
                << "\n  events:" << trace.events
                << "\n  urls:" << trace.urls
                << "\n  progress:" << trace.progress
                << "\n  titles:" << trace.titles
                << "\n  zoom:" << trace.zoom
                << " find:" << trace.findMatches
                << " script:" << trace.scriptResult;
        traces.append(trace);

        // Teardown order: the profile adapter must outlive the page —
        // ~host frees children in insertion order (profile first),
        // which leaves a live WebEnginePage on a dead profile and
        // crashes Chromium's teardown.  Take the view and page down
        // by hand so the profile releases last.
        delete view;
        delete page;
    }

    // Pairwise diff: the load-family event kinds and the terminal
    // url are the parity the interface promises — diffed, not
    // assumed.  Exact progress ladders, initial-state emissions
    // (a backend may push about:blank on view attach), title text,
    // find counts and script results may legitimately diverge
    // (capability-shaped), so they print as divergences beside the
    // asserted rows.
    for (int i = 0; i < traces.count(); ++i) {
        for (int j = i + 1; j < traces.count(); ++j) {
            const Trace &a = traces.at(i);
            const Trace &b = traces.at(j);
            const QString pair = a.id + QLatin1Char('/') + b.id;
            const auto kinds = [](const Trace &t) {
                QSet<QString> set;
                for (const QString &event : t.events)
                    if (event != QLatin1String("titleChanged"))
                        set.insert(event);
                return set;
            };
            report(pair, QStringLiteral("diff-event-kinds"),
                   kinds(a) == kinds(b));
            report(pair, QStringLiteral("diff-terminal-url"),
                   !a.urls.isEmpty() && a.urls.last() == b.urls.last());
            if (a.urls != b.urls)
                qInfo() << "engine-smoke:" << pair
                        << "diff-urls divergent" << a.urls
                        << "vs" << b.urls;
            if (a.progress != b.progress)
                qInfo() << "engine-smoke:" << pair
                        << "diff-progress divergent" << a.progress
                        << "vs" << b.progress;
            if (a.titles != b.titles)
                qInfo() << "engine-smoke:" << pair
                        << "diff-titles divergent" << a.titles
                        << "vs" << b.titles;
            if (a.findMatches != b.findMatches)
                qInfo() << "engine-smoke:" << pair
                        << "diff-find divergent" << a.findMatches
                        << "vs" << b.findMatches;
            if (a.scriptResult != b.scriptResult)
                qInfo() << "engine-smoke:" << pair
                        << "diff-script divergent" << a.scriptResult
                        << "vs" << b.scriptResult;
        }
    }

    qInfo() << "engine-smoke:" << (ok ? "PASS" : "FAIL");
    return ok ? 0 : 1;
}

// ENG12 — the servo lifecycle guard.  The once-per-process piece is
// the ENGINE (libservo v0.7.0 parks Opts in a OnceLock — a second
// build panics across the C ABI); views are minted per tab since
// ENG36 (se_engine_init + se_view_create/se_view_destroy — N live
// WebViews on the shared engine).  Drives the reported flow — swap
// an empty Untitled tab onto Servo ("Reload in Servo"), reload it,
// hit the sibling entry points, swap back, swap forward again —
// asserting coexistence where a second view used to be fatal.
// The process surviving to the PASS line is itself the check.
// Skips cleanly when the servo backend/artifact is absent.
// ENG35: a RequestPolicy that records what the servo load gate
// asked and delegates to the real (adblock) policy installed on the
// profile — the smoke's proof the gate consulted the profile and
// which verdict it served for each load.
class GateProbePolicy : public Engine::RequestPolicy
{
public:
    explicit GateProbePolicy(Engine::RequestPolicy *inner)
        : m_inner(inner)
    {
    }
    Engine::RequestDecision decide(
            const Engine::NavigationRequest &request) override
    {
        ++calls;
        lastUrl = request.url;
        Engine::RequestDecision decision =
            m_inner ? m_inner->decide(request) : Engine::RequestDecision();
        lastAction = decision.action;
        return decision;
    }
    int calls = 0;
    QUrl lastUrl;
    Engine::RequestAction lastAction = Engine::RequestAction::Allow;
    Engine::RequestPolicy *m_inner;
};

#ifdef ARKTOS_SERVO
namespace {
// ENG37: scroll smoke legs poll to convergence under a generous
// deadline instead of asserting inside fixed wall-clock windows —
// under CPU contention (runaway process, sibling-lane build) the
// frame/sync path starves and stale reads used to flake the bench.
// These are file-scope helpers taking an explicit context, not [&]
// lambdas: a nested lambda-capture chain in this very large
// function miscompiled at -O2 (a captured closure slot was
// clobbered mid-run and the bench SIGSEGV'd entering the probe), so
// every cross-helper call is an ordinary function call.
struct ServoSmokeScroll {
    ServoView *view;
    EngineTab *tab;
    const QPointer<ServoView> *guard;
    int *seq;
    bool trace;
};

constexpr qint64 kServoScrollDeadlineMs = 30000;
constexpr qint64 kServoScrollFastWindowMs = 3000;
constexpr qint64 kServoScrollSettleDeadlineMs = 30000;
constexpr qint64 kServoScrollSendsQuietMs = 800;

void servoSmokePump(const std::function<bool()> &done,
                    qint64 timeoutMs)
{
    QElapsedTimer timer;
    timer.start();
    while (!done() && timer.elapsed() < timeoutMs)
        QCoreApplication::processEvents(QEventLoop::AllEvents, 50);
}

QString servoSmokeContentionTag()
{
    QFile loadavg(QStringLiteral("/proc/loadavg"));
    double avg = -1.0;
    if (loadavg.open(QIODevice::ReadOnly)) {
        avg = loadavg.readAll().split(' ').value(0).toDouble();
        loadavg.close();
    }
    const int cpus = QThread::idealThreadCount();
    return (avg > 0.0 && cpus > 0 && avg > double(cpus))
        ? QStringLiteral(" CONTENTION: loadavg=%1").arg(avg)
        : QString();
}

qreal servoSmokeProbeScrollY(const ServoSmokeScroll &ctx)
{
    if (ctx.guard->isNull())
        return -1.0;
    // A seq-nonce prefixes each probe so a stale title from the
    // previous eval can never satisfy the wait.
    const QString prefix = QStringLiteral("SY%1:").arg(++*ctx.seq);
    ctx.view->evaluateJavaScript(QStringLiteral(
        "document.title='%1'+(window.scrollY||"
        "document.documentElement.scrollTop||0)").arg(prefix));
    // 8s, not 3: under a starved box the eval -> script thread ->
    // title-change round trip legitimately outlives a 3s window,
    // and a timed-out probe reads as -1 which the settle loop must
    // not mistake for "scrollY did not move".
    const EngineTab *tab = ctx.tab;
    servoSmokePump([tab, &prefix]() {
        return tab->title().startsWith(prefix); }, 8000);
    const QString title = ctx.tab->title();
    return title.startsWith(prefix)
        ? title.mid(prefix.size()).toDouble() : -1.0;
}

// Poll the page's scrollY until it holds still across a quiet
// streak, bounded by the deadline — bounded by wall-clock, not an
// iteration count, so contention stretches each iteration without
// reading as a premature settle.  The returned value is the last
// good reading; the caller's converge leg decides whether it is a
// pass.
qreal servoSmokeSettleScrollY(const ServoSmokeScroll &ctx, qreal last)
{
    int probeFails = 0;
    QElapsedTimer quietStreak;
    bool quietArmed = false;
    QElapsedTimer deadline;
    deadline.start();
    while (deadline.elapsed() < kServoScrollSettleDeadlineMs) {
        if (ctx.guard->isNull()) {
            qInfo("servo-smoke: DIAG view gone at settle %lldms",
                  qlonglong(deadline.elapsed()));
            return last;
        }
        // Quiet required, not just equal — a frame slower than the
        // probe window must not read as "settled".  While a slice
        // remainder is still queued the 100ms wheel watchdog keeps
        // emitting sends, so wheelEventsSent stalls ONLY once the
        // input side is fully drained; scrollY must also hold
        // across the same window before the read counts.
        const int sentBefore = ctx.view->wheelEventsSent();
        servoSmokePump([]() { return false; }, 350);
        const qreal current = servoSmokeProbeScrollY(ctx);
        if (current < 0) {
            // A timed-out probe is not a scroll position — keep
            // polling so a starved script thread stalls the
            // measurement instead of corrupting it into a 0px
            // delta.  The settle deadline is the only bound.
            ++probeFails;
            continue;
        }
        if (probeFails)
            qInfo("servo-smoke: DIAG %d probe timeouts before "
                  "settle recovered", probeFails);
        probeFails = 0;
        if (ctx.trace)
            qInfo("servo-smoke: TRACE settle %lldms last=%.0f "
                  "current=%.0f sends %d->%d frames=%d",
                  qlonglong(deadline.elapsed()), double(last),
                  double(current), sentBefore,
                  ctx.view->wheelEventsSent(), ctx.view->frameCount());
        // Quiet must PERSIST on the wall clock, not just repeat —
        // se_scroll lands deltas in the compositor scroll tree and
        // DOM scrollY only catches up when SetScrollStates
        // round-trips constellation -> script.  On a starved box
        // that sync legitimately lags whole probe windows: two
        // frozen reads a few hundred ms apart are not proof the
        // scroll finished propagating.  Requiring ~2s of unbroken
        // quiet (sends stalled AND scrollY unchanged) lets a
        // late-arriving sync disturb the streak and keep the
        // settle alive.
        if (current == last
                && ctx.view->wheelEventsSent() == sentBefore) {
            if (!quietArmed) {
                quietStreak.start();
                quietArmed = true;
            } else if (quietStreak.elapsed() >= 2000) {
                return current;
            }
        } else {
            quietArmed = false;
        }
        last = current;
    }
    // Deadline without a quiet streak — the scroll may still be
    // propagating; the caller's converge leg decides whether the
    // last read is a pass.
    qInfo("servo-smoke: settle deadline expired (%lldms, last=%.0f)%s",
          qlonglong(deadline.elapsed()), double(last),
          qPrintable(servoSmokeContentionTag()));
    return last;
}

// Poll the page's scrollY until `target` holds or the deadline
// expires — the ENG37 leg primitive.  Probe readback failures keep
// the poll alive (they only consume budget); the returned value is
// the last good reading, so a timed-out leg still asserts on the
// best known position.
qreal servoSmokeConvergeScrollY(const ServoSmokeScroll &ctx,
        const QString &name,
        const std::function<bool(qreal)> &target)
{
    QElapsedTimer timer;
    timer.start();
    qreal value = -1.0;
    for (;;) {
        const qreal probe = servoSmokeProbeScrollY(ctx);
        if (probe >= 0.0) {
            value = probe;
            if (target(probe)) {
                if (timer.elapsed() > kServoScrollFastWindowMs)
                    qInfo("servo-smoke: %s converged late "
                          "(%lldms)%s", qPrintable(name),
                          qlonglong(timer.elapsed()),
                          qPrintable(servoSmokeContentionTag()));
                return probe;
            }
        }
        if (ctx.guard->isNull())
            return value;
        if (timer.elapsed() >= kServoScrollDeadlineMs) {
            qInfo("servo-smoke: %s TIMEOUT after %lldms "
                  "(last=%.0f)%s", qPrintable(name),
                  qlonglong(timer.elapsed()), double(value),
                  qPrintable(servoSmokeContentionTag()));
            return value;
        }
        servoSmokePump([]() { return false; }, 150);
    }
}

// Converge on the bound, then settle for the resting value the
// report/log quotes — the settle only runs when the target truly
// arrived, so a failing leg never pays it.
qreal servoSmokeConvergeThenSettle(const ServoSmokeScroll &ctx,
        const QString &name,
        const std::function<bool(qreal)> &target)
{
    const qreal value = servoSmokeConvergeScrollY(ctx, name, target);
    return (value >= 0.0 && target(value))
        ? servoSmokeSettleScrollY(ctx, value) : value;
}

// Poll wheelEventsSent until delivery provably drains — while a
// slice remainder is queued the 100ms watchdog keeps emitting
// sends, so a sustained stall means the input side is empty — or
// the deadline expires.  Returns the sends since `baseline` at
// drain/timeout.
int servoSmokeConvergeSends(const ServoSmokeScroll &ctx,
        const QString &name, int baseline)
{
    QElapsedTimer timer;
    timer.start();
    QElapsedTimer quiet;
    quiet.start();
    int lastSent = ctx.view->wheelEventsSent();
    for (;;) {
        servoSmokePump([]() { return false; }, 200);
        if (ctx.guard->isNull())
            return lastSent - baseline;
        const int now = ctx.view->wheelEventsSent();
        if (now != lastSent) {
            lastSent = now;
            quiet.restart();
        } else if (quiet.elapsed() >= kServoScrollSendsQuietMs) {
            if (timer.elapsed() > kServoScrollFastWindowMs)
                qInfo("servo-smoke: %s converged late (%lldms)%s",
                      qPrintable(name), qlonglong(timer.elapsed()),
                      qPrintable(servoSmokeContentionTag()));
            return now - baseline;
        }
        if (timer.elapsed() >= kServoScrollDeadlineMs) {
            qInfo("servo-smoke: %s TIMEOUT after %lldms "
                  "(%d sends)%s", qPrintable(name),
                  qlonglong(timer.elapsed()), now,
                  qPrintable(servoSmokeContentionTag()));
            return now - baseline;
        }
    }
}

void servoSmokeSendWheel(const ServoSmokeScroll &ctx,
        int dy, bool pixelDelta)
{
    if (ctx.guard->isNull())
        return;
    const QPointF center = QPointF(ctx.view->rect().center());
    const QPointF global =
        ctx.view->mapToGlobal(center.toPoint());
    QWheelEvent ev(center, global,
                   pixelDelta ? QPoint(0, dy) : QPoint(),
                   pixelDelta ? QPoint() : QPoint(0, dy),
                   Qt::NoButton, Qt::NoModifier,
                   Qt::NoScrollPhase, false);
    QApplication::sendEvent(ctx.view, &ev);
}

// Same deadline discipline as the legs — a loaded box just takes
// longer per burst; an un-scrollable page still gives up on the
// cap.
qreal servoSmokeScrollToTop(const ServoSmokeScroll &ctx)
{
    QElapsedTimer topDeadline;
    topDeadline.start();
    qreal y = servoSmokeSettleScrollY(
            ctx, servoSmokeProbeScrollY(ctx));
    for (int i = 0; i < 30 && y > 100.0
            && topDeadline.elapsed() < 90000; ++i) {
        for (int j = 0; j < 6; ++j) {
            servoSmokeSendWheel(ctx, 120, false);
            servoSmokePump([]() { return false; }, 20);
        }
        y = servoSmokeSettleScrollY(ctx, y);
    }
    if (y > 100.0)
        qInfo("servo-smoke: DIAG scrollToTop stopped at %.0f%s",
              double(y), qPrintable(servoSmokeContentionTag()));
    return y;
}
} // namespace
#endif // ARKTOS_SERVO

int servoLifecycleSmoke()
{
    Engine::Backend *servo =
        EngineRegistry::backendForId(QStringLiteral("servo"));
    if (!servo) {
        qInfo() << "servo-smoke: SKIP (no servo backend/artifact)";
        return 0;
    }
    bool ok = true;
    const auto report = [&ok](const QString &name, bool pass) {
        qInfo() << "servo-smoke:" << name << (pass ? "PASS" : "FAIL");
        ok = ok && pass;
    };
    const auto pumpUntil = [](const std::function<bool()> &done,
                              qint64 timeoutMs) {
        QElapsedTimer timer;
        timer.start();
        while (!done() && timer.elapsed() < timeoutMs)
            QCoreApplication::processEvents(QEventLoop::AllEvents, 50);
    };
    const auto pumpDeletes = [] {
        QApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
    };
#ifdef ARKTOS_SERVO
    // ENG29: the resolved artifact's profile flag and the marker the
    // engine surfaces show must agree — the flag is what
    // artifactPath() picked (env override included), the marker is
    // what the user sees.  Run once under each fixture (default
    // resolution -> release; ARKTOS_SERVO_EMBED_LIB -> a debug path)
    // to pin both directions; the loud qWarning fires in resolve().
    report(QStringLiteral("artifact-debug-marker"),
           ServoBackend::artifactIsDebug()
               == servo->displayName().contains(
                   QStringLiteral("(debug build)")));
#endif

    const QString fixturePath = QDir::temp().filePath(
        QLatin1String("arktos-servo-smoke.html"));
    {
        QFile fixture(fixturePath);
        if (!fixture.open(QIODevice::WriteOnly)) {
            qInfo() << "servo-smoke: FAIL (cannot write fixture)";
            return 1;
        }
        fixture.write("<html><head><title>ServoSmokeProbe</title>"
                      "</head><body>servo reload probe</body></html>");
    }
    const QUrl probe = QUrl::fromLocalFile(fixturePath);

    // (a)+(b): the user repro — an empty Untitled tab swapped onto
    // Servo, reloaded 10x plus the sibling entry points (stop/back/
    // forward/zoom/js), then a real load and a real reload.
    {
        TabWidget tabs;
        tabs.makeNewTab(true);       // empty Untitled, on webengine
        report(QStringLiteral("empty-tab"), tabs.count() == 1);
        // ENG18: the user's repro shape — swap a tab that is SHOWING
        // the start page onto Servo.  The swap carries the committed
        // qrc: url, which Servo cannot fetch on its own; the shim's
        // host resolver must answer it from the Qt resources.
        if (WebView *view = tabs.webView(0)) {
            bool webFinished = false;
            QObject::connect(view, &QWebEngineView::loadFinished, view,
                             [&webFinished](bool) { webFinished = true; });
            view->loadUrl(QUrl(QLatin1String("qrc:/startpage.html")));
            pumpUntil([&webFinished]() { return webFinished; }, 30000);
            report(QStringLiteral("startpage-webengine"), webFinished);
        }
        report(QStringLiteral("swap-to-servo"),
               tabs.reloadTabInEngine(0, QStringLiteral("servo")));
        EngineTab *engineTab = tabs.engineTab(0);
        report(QStringLiteral("engine-tab"), engineTab != nullptr);
        // ENG20: the crash shape the user hit — a visible engine tab
        // getting a REAL size before its first paint.  An unshown
        // TabWidget leaves the ServoView at 0x0 so se_resize never
        // runs and the painter-ordering path goes unexercised; show
        // it at a real size so resizeEvent -> se_resize runs ahead
        // of the first spun frame.  Surviving the pump is the assert.
        tabs.resize(900, 600);
        tabs.show();
        pumpUntil([]() { return false; }, 3000);
        report(QStringLiteral("resize-spin-survived"), true);
        // ENG15: a foreign tab draws ONE strip icon — the free-side
        // favicon label — never a QTabBar icon stacked beside it
        // (the pre-fix pair painted the default glyph twice).
        report(QStringLiteral("single-tab-icon"),
               tabs.tabBar()->tabIcon(0).isNull());
#if !defined(Q_OS_MACOS)
        if (QLabel *iconLabel = qobject_cast<QLabel*>(
                tabs.tabBar()->tabButton(0, tabs.tabBar()->freeSide()))) {
            report(QStringLiteral("single-icon-label"),
                   iconLabel->movie() || !iconLabel->pixmap().isNull());
        }
#endif
        if (engineTab && engineTab->page()) {
            Engine::Page *page = engineTab->page();
            bool finished = false;
            QObject::connect(engineTab, &EngineTab::loadFinished,
                             engineTab,
                             [&finished](bool) { finished = true; });
            // ENG18: the swap's qrc: start page must commit on Servo —
            // real content rendered.  ENG30 re-brands the carried url
            // at swap time: the source tab's chromium start page
            // re-resolves to the servo variant, still a qrc: fetch
            // through the same host resolver.  The title only reaches
            // "Welcome to Arktos!" if startpage.js loaded (a qrc:
            // SUBresource fetch) AND the injected arktos shim drove
            // update() — one assert that covers the whole stack.
            const QUrl startQrc(
                QLatin1String("qrc:/startpage-servo.html"));
            pumpUntil([page, &startQrc]() {
                return page->url() == startQrc;
            }, 30000);
            pumpUntil([engineTab]() {
                return engineTab->title()
                        == QLatin1String("Welcome to Arktos!");
            }, 15000);
            report(QStringLiteral("swap-startpage-commit"),
                   page->url() == startQrc);
            report(QStringLiteral("swap-startpage-title"),
                   engineTab->title()
                       == QLatin1String("Welcome to Arktos!"));

            // ENG21: the 'empty space' regression — a committed url
            // is not enough, the servo tab must land rendered PIXELS.
            // The ServoView blits the shim's RGBA frame in paintEvent,
            // so a widget grab that comes back one solid color is the
            // reported bug even when every commit assert passes.  The
            // pump gives the post-commit frame a beat to arrive.
            pumpUntil([]() { return false; }, 2000);
            if (QWidget *engineView = page->view()) {
                const QImage grab = engineView->grab().toImage();
                const QRgb base = grab.pixel(0, 0);
                int distinct = 0;
                for (int y = 0; y < grab.height(); y += 8)
                    for (int x = 0; x < grab.width(); x += 8)
                        if (grab.pixel(x, y) != base)
                            ++distinct;
                report(QStringLiteral("servo-renders-pixels"),
                       distinct > 100);
            }

            for (int i = 0; i < 10; ++i) {
                engineTab->reload();
                // Chrome path (ENG16): reaches the engine page — on
                // an empty tab the reload is a harmless no-op.
                tabs.reloadTab(0);
            }
            engineTab->stop();
            page->back();
            page->forward();
            page->setZoomFactor(1.1);
            page->runJavaScript(QStringLiteral("1+1"));
            report(QStringLiteral("reload-empty-10x"), true);

            // A loaded servo tab must still reload for real.
            pumpUntil([page]() { return !page->url().isEmpty(); },
                      30000);
            finished = false;
            engineTab->load(probe);
            pumpUntil([&finished]() { return finished; }, 30000);
            report(QStringLiteral("load-finished"), finished);
            finished = false;
            engineTab->reload();
            pumpUntil([&finished]() { return finished; }, 30000);
            report(QStringLiteral("reload-loaded"), finished);

            // ENG16: the user-facing dispatch — the strip slot that
            // used to die on webView()==nullptr must re-load too.
            finished = false;
            tabs.reloadTab(0);
            pumpUntil([&finished]() { return finished; }, 30000);
            report(QStringLiteral("chrome-reload-loaded"), finished);

            // ENG18: every app-internal qrc page rides the same
            // resolver — the servo-branded variant must show its own
            // page, and the other internal pages must at least commit
            // their content instead of the engine error page.
            const struct {
                const char *raw;
                const char *title;
            } qrcPages[] = {
                {"qrc:/startpage-servo.html", "Welcome to Arktos!"},
                {"qrc:/startpage-tor.html", "Welcome to Arktos!"},
                {"qrc:/notfound.html", "%1"},
            };
            for (const auto &internal : qrcPages) {
                const QUrl qrc(QLatin1String(internal.raw));
                const QString name = QString::fromUtf8(
                    internal.raw + 5);
                finished = false;
                engineTab->load(qrc);
                pumpUntil([page, &qrc]() {
                    return page->url() == qrc;
                }, 30000);
                pumpUntil([&finished]() { return finished; }, 30000);
                if (internal.title)
                    pumpUntil([engineTab, internal]() {
                        return engineTab->title()
                                == QLatin1String(internal.title);
                    }, 15000);
                report(QStringLiteral("qrc-commit-") + name,
                       finished && page->url() == qrc);
                if (internal.title)
                    report(QStringLiteral("qrc-title-") + name,
                           engineTab->title()
                               == QLatin1String(internal.title));
            }

            // ENG26: servo renders in-process — renderProcessId is
            // -1 by contract, but residentMemoryKb() must report the
            // SHARED host figure flagged memoryIsShared() so the
            // status bar shows a real "MEM <n> (shared)" instead of
            // the '—' placeholder.
            report(QStringLiteral("memory-no-pid"),
                   page->renderProcessId() == -1);
            report(QStringLiteral("memory-shared-flag"),
                   page->memoryIsShared());
            report(QStringLiteral("memory-host-rss"),
                   page->residentMemoryKb() > 0);
        }
        // ENG14: the typed-navigation repro — the engine tab's
        // location bar used to be a read-only echo, so Enter died
        // before dispatch ever ran.  It is a real omnibox now: a
        // typed url loads THIS servo tab (no spawned tab) and
        // non-address text resolves through guessUrlFromString's
        // shared search fallback to the same url a WebEngine bar
        // would dispatch.
        if (engineTab && engineTab->page()) {
            bool finished = false;
            QObject::connect(engineTab, &EngineTab::loadFinished,
                             engineTab,
                             [&finished](bool) { finished = true; });
            QLineEdit *bar = tabs.locationBar(0);
            report(QStringLiteral("bar-editable"),
                   bar && !bar->isReadOnly());
            if (bar) {
                const int tabsBefore = tabs.count();
                bar->setText(probe.toString());
                emit bar->returnPressed();
                pumpUntil([&finished]() { return finished; }, 30000);
                report(QStringLiteral("typed-url-load"), finished);
                report(QStringLiteral("typed-url-same-tab"),
                       tabs.count() == tabsBefore
                       && tabs.engineTab(0) == engineTab);

                // A bare phrase resolves to the context engine's
                // search url — the dispatch echoes it into the bar
                // synchronously (the remote fetch itself is
                // network-dependent and not asserted here).
                const QUrl searchUrl = TabWidget::guessUrlFromString(
                    QStringLiteral("hello servo search"));
                bar->setText(QStringLiteral("hello servo search"));
                emit bar->returnPressed();
                report(QStringLiteral("typed-search-resolved"),
                       bar->text()
                           == QString::fromUtf8(searchUrl.toEncoded()));
                report(QStringLiteral("typed-search-same-tab"),
                       tabs.count() == tabsBefore
                       && tabs.engineTab(0) == engineTab);
            }
        }
#ifdef ARKTOS_SERVO
        // ENG20: panic containment — the reported abort was a Servo
        // painter panic unwinding across the se_* extern boundary.
        // ffi_guard now catches every export and poisons the instance;
        // SE_SELFTEST_PANIC forces a panic inside se_spin so the real
        // path is exercised: caught -> poisoned -> every later call a
        // no-op, the app degrades to a dead tab instead of dying.  The
        // leg runs last on THIS instance — ENG28 makes a poisoned
        // instance recoverable by teardown + a fresh se_init on the
        // surviving engine, which the legs below exercise.
        ServoView *servoView = engineTab && engineTab->page()
            ? qobject_cast<ServoView *>(engineTab->page()->view())
            : nullptr;
        // ENG32 diag: the scroll bench held a raw view pointer across
        // nested event pumps — if anything tears the view down mid-
        // bench the raw pointer dangles into a member-read crash.
        // QPointer nulls on destruction so the bench can skip
        // honestly; the destroyed connect logs WHERE it happened.
        const QPointer<ServoView> servoViewGuard(servoView);
        if (servoView) {
            QObject::connect(servoView, &QObject::destroyed,
                             servoView, [] {
                qInfo("servo-smoke: DIAG ServoView destroyed "
                      "mid-bench");
#if defined(Q_OS_UNIX)
                void *frames[32];
                const int count = backtrace(frames, 32);
                backtrace_symbols_fd(frames, count, STDERR_FILENO);
#endif
            });
            // ENG25: scroll measurement through the REAL input path —
            // synthetic QWheelEvents into ServoView::wheelEvent, the
            // page's scrollY read back through the one string channel
            // the shim has (evaluate_javascript drops its JSValue, but
            // a document.title write surfaces through
            // notify_page_title_changed -> titleChanged end-to-end),
            // frames blitted counted via ServoView::frameCount so the
            // log splits px-per-notch (input side) from ms-per-frame
            // (paint side).  Pace/direction/clamp are asserted; raw
            // timings are reported, never gated (hardware-dependent).
            const QString scrollPath = QDir::temp().filePath(
                QLatin1String("arktos-servo-scroll.html"));
            {
                // ENG32: Servo 0.7 lays this document out far shorter
                // than the nominal px height (scrollHeight probe reads
                // ~2.3k for 320x80px rows and barely grows with more
                // rows — incremental layout), so the scroll bench can
                // exhaust the whole range.  Legs that need headroom
                // reset to the top via up-wheels (scrollToTop below)
                // instead of relying on fixture height.
                QStringList rows;
                rows.reserve(320);
                for (int i = 0; i < 320; ++i)
                    rows.append(QStringLiteral(
                        "<div style='height:80px;background:%1'>"
                        "scroll row %2</div>")
                            .arg(i % 2 ? QLatin1String("#9ab")
                                       : QLatin1String("#ba9"))
                            .arg(i));
                QFile fixture(scrollPath);
                if (fixture.open(QIODevice::WriteOnly))
                    fixture.write(
                        QStringLiteral("<html><head><title>"
                                       "ServoScrollBench</title></head>"
                                       "<body style='margin:0'>")
                            .toUtf8()
                        + rows.join(QString()).toUtf8()
                        + "</body></html>");
            }
            bool scrollLoaded = false;
            QObject::connect(engineTab, &EngineTab::loadFinished,
                             engineTab,
                             [&scrollLoaded](bool) {
                                 scrollLoaded = true; });
            engineTab->load(QUrl::fromLocalFile(scrollPath));
            pumpUntil([&scrollLoaded]() { return scrollLoaded; }, 30000);
            pumpUntil([]() { return false; }, 1500);
            report(QStringLiteral("scroll-fixture"), scrollLoaded);
            // ENG32 diag: the scroll bench's clamps/asserts hinge on
            // the fixture's real scroll range — log the DOM-side
            // geometry once so a compositor-vs-layout clamp gap is
            // visible in the run log.
            {
                servoView->evaluateJavaScript(QStringLiteral(
                    "document.title='GEO:'+(document.documentElement"
                    ".scrollHeight||0)+'/'+(document.body"
                    ".scrollHeight||0)+'/'+(window.innerHeight||0)"));
                pumpUntil([&]() {
                    return engineTab->title().startsWith(
                        QStringLiteral("GEO:"));
                }, 8000);
                qInfo("servo-smoke: scroll-geometry %s",
                      qPrintable(engineTab->title()));
            }

            int probeSeq = 0;
            const bool traceSettle =
                !qgetenv("ARKTOS_SERVO_SMOKE_TRACE").isEmpty();
            // ENG37: deadline-based convergence.  The scroll legs used
            // to assert inside fixed settle/pump windows, so ANY CPU
            // contention (a runaway process, a sibling lane build)
            // starved the frame/sync path and read stale scrollY as a
            // leg failure — every loaded-box run paid an A/B
            // stash-test to prove the red was environmental.  Now
            // each leg polls until its TARGET arrives or a generous
            // deadline expires: pass on eventual convergence, fail
            // only on a true timeout (a slow llvmpipe frame is still
            // a correct frame — the moved-assertion itself does not
            // weaken).  A target met inside roughly the old window
            // passes silently, so unloaded runs gain no latency; a
            // late pass or timeout on a loaded box logs
            // "CONTENTION: loadavg=X" so flakes self-diagnose.  The
            // helpers live at file scope (ServoSmokeScroll) — a
            // nested [&]-capture chain here collapsed under -O2.
            const ServoSmokeScroll scrollCtx{
                servoView, engineTab, &servoViewGuard,
                &probeSeq, traceSettle};
            const qreal yTop = servoSmokeConvergeScrollY(
                    scrollCtx, QStringLiteral("scroll-starts-top"),
                    [](qreal v) { return v >= 0.0; });
            report(QStringLiteral("scroll-starts-top"),
                   yTop >= 0 && yTop <= 1.0);
            // The bench itself: 10 down-notches, timed.  The logged
            // line is the input-vs-paint measurement ENG25/ENG31
            // exist for — px/notch pins the input delta, se_wheel
            // sends vs paints exposes the pacing ratio, ms/frame and
            // the interval histogram expose the paint-path bound.
            servoView->resetScrollStats();
            QElapsedTimer bench;
            bench.start();
            const int framesBefore = servoView->frameCount();
            for (int i = 0; i < 10; ++i) {
                servoSmokeSendWheel(scrollCtx, -120, false);
                pumpUntil([]() { return false; }, 30);
            }
            // ENG37: converge on the pace leg's own bound — 10
            // notches must land >=100px each — instead of a fixed
            // settle.  scrollY crossing the bound is the PASS; the
            // follow-up settle only refines the resting value the
            // bench line logs.
            qreal yDown = servoSmokeConvergeThenSettle(
                    scrollCtx, QStringLiteral("scroll-bench"),
                    [yTop](qreal v) { return v >= yTop + 1000.0; });
            const qint64 benchMs = bench.elapsed();
            const int benchPaints = servoView->frameCount() - framesBefore;
            const int benchSends = servoView->wheelEventsSent();
            const qreal pxPerNotch = (yDown - yTop) / 10.0;
            qInfo("servo-smoke: scroll-bench 10 notches -> %.0fpx "
                  "(%.0fpx/notch, accel-ramped) in %lldms, "
                  "%d scroll sends, %d paints (%.0fms/frame), "
                  "largest step %.0fpx",
                  double(yDown - yTop), double(pxPerNotch),
                  qlonglong(benchMs), benchSends, benchPaints,
                  benchPaints
                      ? double(benchMs) / double(benchPaints) : 0.0,
                  double(servoView->largestWheelStepPx()));
            // ENG31: frame-time histogram over the bench window —
            // where llvmpipe's raster bound actually sits, bucketed.
            {
                int lt16 = 0, lt33 = 0, lt66 = 0, lt120 = 0, over = 0;
                const QList<qint64> intervals =
                    servoView->frameIntervalsMs();
                for (qint64 ms : intervals) {
                    if (ms < 16)       ++lt16;
                    else if (ms < 33)  ++lt33;
                    else if (ms < 66)  ++lt66;
                    else if (ms < 120) ++lt120;
                    else               ++over;
                }
                qInfo("servo-smoke: frame-histogram %d frames: "
                      "<16ms:%d 16-33:%d 33-66:%d 66-120:%d >120:%d",
                      int(intervals.size()), lt16, lt33, lt66,
                      lt120, over);
            }
            report(QStringLiteral("scroll-moves"), yDown > yTop);
            // Browser-pace scroll: ~3 lines x ~53px per notch
            // (Chrome/Firefox territory is 150-300px; the pre-ENG25
            // angleDelta/8 conversion yielded 15px).  ENG32's accel
            // ramp pushes the rapid-notch average above the flat
            // baseline — the floor stays the lone-notch bound.
            report(QStringLiteral("scroll-notch-pace"),
                   pxPerNotch >= 100.0);
            // ENG31 frame pacing, ENG32 honest bound: a send
            // happens once per completed frame, once per wheel
            // event that found the gate open (≤ the notch count),
            // and once per 100ms watchdog fire while a delivery
            // produced no frame — under a stalled painter (frames
            // slower than the watchdog) watchdog sends legitimately
            // outnumber paints, so the bound is paints + watchdog
            // window + notch slack, never a raw paints+2.  A real
            // regression — sends outrunning frames AND input — is
            // still caught: a fixed-cadence forwarder would emit
            // ~benchMs/16 sends and blow past this bound.
            report(QStringLiteral("scroll-input-paced"),
                   benchSends >= 1
                       && benchSends
                              <= benchPaints + int(benchMs / 100)
                                     + 12);
            // ENG32 smooth-scroll slicing: a lone notch must NOT
            // land in a single send — the ease-out slicer spreads it
            // over ~4-6 frame-paced deliveries and caps the largest
            // single jump below the whole notch delta.  The 900ms
            // pump covers the animation tail at llvmpipe frame cost;
            // resetScrollStats zeroes the largest-step probe and the
            // accel ramp so the measurement starts clean.
            const qreal notchBasePx =
                qMax(1, QApplication::styleHints()->wheelScrollLines())
                * 53.0;
            servoSmokeScrollToTop(scrollCtx);
            servoView->resetScrollStats();
            servoSmokeSendWheel(scrollCtx, -120, false);
            // ENG37: wait for the delivery to provably drain (sends
            // stall only once the remainder is empty) instead of a
            // fixed 900ms — a starved painter just takes longer.
            const int sliceSends = servoSmokeConvergeSends(
                    scrollCtx, QStringLiteral("scroll-notch-sliced"), 0);
            qInfo("servo-smoke: single notch -> %d scroll sends, "
                  "largest step %.0fpx of %.0fpx base",
                  sliceSends,
                  double(servoView->largestWheelStepPx()),
                  double(notchBasePx));
            report(QStringLiteral("scroll-notch-sliced"),
                   sliceSends >= 2 && sliceSends <= 12);
            report(QStringLiteral("scroll-step-bounded"),
                   servoView->largestWheelStepPx() > 0.0
                       && servoView->largestWheelStepPx() < notchBasePx);
            const qreal yPixelStart = servoSmokeScrollToTop(scrollCtx);
            // pixelDelta (trackpads, hi-res wheels) — raw passthrough,
            // never sliced.
            servoSmokeSendWheel(scrollCtx, -300, true);
            const qreal yPixel = servoSmokeConvergeThenSettle(
                    scrollCtx, QStringLiteral("scroll-pixel-delta"),
                    [yPixelStart](qreal v) {
                        return v > yPixelStart + 50.0;
                    });
            qInfo("servo-smoke: pixel-delta -300 -> %.0fpx",
                  double(yPixel - yPixelStart));
            report(QStringLiteral("scroll-pixel-delta"),
                   yPixel > yPixelStart + 50.0);
            // ENG31+ENG32 coalescing: a 20-notch burst delivered
            // synchronously (no event-loop turns between events, so
            // no frame can complete mid-burst) must still collapse —
            // every send is frame-paced, and the ease-out slicer
            // converges the summed remainder in capped+log-bounded
            // steps (~15-20 at a ~10k ramped remainder), far below
            // the ~35 a naive one-send-per-notch plus tail would
            // take.
            const int sentBeforeBurst = servoView->wheelEventsSent();
            for (int i = 0; i < 20; ++i)
                servoSmokeSendWheel(scrollCtx, -120, false);
            const int burstSent = servoSmokeConvergeSends(
                    scrollCtx, QStringLiteral("scroll-burst"),
                    sentBeforeBurst);
            qInfo("servo-smoke: scroll-burst 20 notches -> %d "
                  "scroll sends", burstSent);
            report(QStringLiteral("scroll-burst-coalesced"),
                   burstSent >= 2 && burstSent <= 24);
            // ENG32 accel ramp: six notches fired 30ms apart must
            // cover clearly more than six flat notches (the ramp
            // reaches ~2.25x the flat sum by the sixth) — a pause or
            // reversal before this leg restarts at 1x, so the
            // discriminating bound sits between flat and ramped.
            const qreal yAccelStart = servoSmokeScrollToTop(scrollCtx);
            for (int i = 0; i < 6; ++i) {
                servoSmokeSendWheel(scrollCtx, -120, false);
                pumpUntil([]() { return false; }, 30);
            }
            const qreal yAccel = servoSmokeConvergeThenSettle(
                    scrollCtx, QStringLiteral("scroll-accel"),
                    [yAccelStart, notchBasePx](qreal v) {
                        return v - yAccelStart
                               > 6.0 * notchBasePx * 1.3;
                    });
            const qreal accelPx = yAccel - yAccelStart;
            qInfo("servo-smoke: accel-ramp 6 notches -> %.0fpx "
                  "(flat base %.0fpx)",
                  double(accelPx), double(6.0 * notchBasePx));
            report(QStringLiteral("scroll-accel-ramps"),
                   accelPx > 6.0 * notchBasePx * 1.3);
            // Drive to the bottom adaptively (stop when scrollY stops
            // growing, capped), then keep wheeling — overscroll must
            // clamp at max, never wrap.  ENG32: the fixture is ~10x
            // taller now, so the loop needs the notch budget to cover
            // ~40k+ px — 50 iters of 6 accel-ramped notches reach it.
            qreal yBottom = yPixel;
            int plateau = 0;
            QElapsedTimer driveDeadline;
            driveDeadline.start();
            for (int i = 0; i < 50 && plateau < 2
                    && driveDeadline.elapsed() < 120000; ++i) {
                for (int j = 0; j < 6; ++j) {
                    servoSmokeSendWheel(scrollCtx, -120, false);
                    pumpUntil([]() { return false; }, 20);
                }
                const qreal cur = servoSmokeSettleScrollY(
                        scrollCtx, yBottom);
                plateau = (cur <= yBottom) ? plateau + 1 : 0;
                yBottom = qMax(yBottom, cur);
            }
            if (driveDeadline.elapsed() >= 120000)
                qInfo("servo-smoke: DIAG drive-to-bottom deadline at "
                      "%.0fpx%s", double(yBottom),
                      qPrintable(servoSmokeContentionTag()));
            for (int i = 0; i < 5; ++i)
                servoSmokeSendWheel(scrollCtx, -120, false);
            const qreal yClamp = servoSmokeConvergeThenSettle(
                    scrollCtx, QStringLiteral("scroll-overscroll"),
                    [yBottom](qreal v) {
                        return qAbs(v - yBottom) < 2.0;
                    });
            report(QStringLiteral("scroll-overscroll-clamped"),
                   qAbs(yClamp - yBottom) < 2.0
                       && yBottom > yTop + 500.0);
            // Up-notches must reduce scrollY — the sign convention
            // survives the scaling.
            for (int i = 0; i < 6; ++i) {
                servoSmokeSendWheel(scrollCtx, 120, false);
                pumpUntil([]() { return false; }, 30);
            }
            const qreal yUp = servoSmokeConvergeThenSettle(
                    scrollCtx, QStringLiteral("scroll-direction"),
                    [yBottom](qreal v) {
                        return v < yBottom - 200.0;
                    });
            report(QStringLiteral("scroll-direction-kept"),
                   yUp >= 0 && yUp < yBottom - 200.0);

            // ENG23: the desktop panic fix — servo-embed pins the
            // painter to the software rasterizer: the model is
            // render+readback (frames go to a QImage, never to a
            // window), so the display-bound hardware EGL context whose
            // sticky GL_INVALID_OPERATION tripped painter.rs:416 is no
            // longer created at all.  Verify, don't assume: the shim
            // sampled GL_RENDERER at se_init and reports it through
            // se_gl_renderer; an artifact predating the export reads
            // empty and fails — the pin is absent there anyway.
            const QString renderer = servoView->glRenderer();
            qInfo() << "servo-smoke: GL renderer:" << renderer;
            const QString lower = renderer.toLower();
            report(QStringLiteral("servo-software-renderer"),
                   lower.contains(QLatin1String("llvmpipe"))
                   || lower.contains(QLatin1String("swrast"))
                   || lower.contains(QLatin1String("softpipe"))
                   || lower.contains(QLatin1String("software")));
            report(QStringLiteral("panic-pre-live"),
                   servoView->isReady() && !servoView->isPoisoned());
            qputenv("SE_SELFTEST_PANIC", "1");
            servoView->spinOnce();  // panics in the shim — ffi_guard catches
            qunsetenv("SE_SELFTEST_PANIC");
            report(QStringLiteral("panic-contained"),
                   servoView->isPoisoned());
            // Every post-poison entry point must no-op instead of
            // reaching incoherent servo state; the dead tab also paints
            // its crash notice (grab drives paintEvent through the
            // poisoned branch).  Reaching the report is the assert.
            Engine::Page *page = engineTab->page();
            engineTab->reload();
            page->load(probe);
            page->back();
            page->setZoomFactor(1.3);
            page->runJavaScript(QStringLiteral("1+1"));
            pumpUntil([]() { return false; }, 500);
            servoView->grab();
            report(QStringLiteral("panic-survived"), true);
            // ENG28: the crashed surface paints its disabled notice AND
            // offers the retry affordance — the grab above drove
            // paintEvent through the poisoned branch, which lazily
            // installs the "Try Servo Again" button.
            report(QStringLiteral("retry-offered"),
                   servoView->findChild<QPushButton *>() != nullptr);
            // ENG36: the crashed-but-live view no longer claims the
            // engine — a SECOND view mints on it alongside the dead
            // one (per-view crash: the dead tab stays disabled until
            // retried or closed; siblings are unaffected).  The
            // sibling is destroyed before the swap-back so the
            // slot-freed readback below still sees zero live views.
            Engine::Profile *profile =
                servo->createProfile(Engine::ProfileOptions(), nullptr);
            Engine::Page *siblingPage =
                profile ? servo->createPage(profile, nullptr) : nullptr;
            QWidget *siblingWidget =
                siblingPage ? servo->createView(siblingPage, nullptr)
                            : nullptr;
            ServoView *siblingView =
                qobject_cast<ServoView *>(siblingWidget);
            report(QStringLiteral("second-view-allowed-live-crash"),
                   siblingView && siblingView->isReady()
                   && !siblingView->isPoisoned());
            delete siblingWidget;
            delete siblingPage;
            // profile is servo's shared backend-owned context —
            // never deleted here (a delete would leave the backend's
            // m_defaultProfile dangling).
        }

        // ENG27/ENG36: the crashed view must still read as live — and
        // after the swap-back destroys it the registry must read
        // EMPTY EVEN THOUGH teardown itself panics
        // (SE_SELFTEST_DESTROY_PANIC injects the panic inside
        // se_view_destroy's catch-wrapped teardown — the desktop
        // log's webrender-GL-during-drop shape).  The readback is
        // se_instance_active through ServoView::instanceActive();
        // artifacts predating the export fail the held-leg loudly.
        report(QStringLiteral("instance-slot-held"),
               ServoView::instanceActive());
        qputenv("SE_SELFTEST_DESTROY_PANIC", "1");
#endif
        // (c) ENG28 recovery: swapping the crashed tab to Chromium
        // destroys the poisoned view — se_view_destroy releases ONLY
        // it — so the NEXT swap back to Servo creates a FRESH view on
        // the still-running engine instead of being refused forever.
        report(QStringLiteral("swap-back"),
               tabs.reloadTabInEngine(0, QStringLiteral("webengine")));
        pumpDeletes();
#ifdef ARKTOS_SERVO
        // ENG27: the destroy above ran with the panic injection armed
        // — the shim caught it AND still unregistered the view.
        qunsetenv("SE_SELFTEST_DESTROY_PANIC");
        // servoView itself is gone — only the registry readback
        // survives.
        report(QStringLiteral("destroy-panic-slot-freed"),
               !ServoView::instanceActive());
#endif
        report(QStringLiteral("reswap-recovers"),
               tabs.reloadTabInEngine(0, QStringLiteral("servo")));
#ifdef ARKTOS_SERVO
        EngineTab *recovered = tabs.engineTab(0);
        ServoView *recoveredView = recovered && recovered->page()
            ? qobject_cast<ServoView *>(recovered->page()->view())
            : nullptr;
        // The recovery is a verified-clean instance: ctor probe
        // (resize+spin) passed AND the poison flag reads false — the
        // dead instance's flag was never silently cleared, it was
        // dropped with its object.
        report(QStringLiteral("recovery-fresh-instance"),
               recoveredView && recoveredView != servoView
               && recoveredView->isReady()
               && !recoveredView->isPoisoned());
        if (recoveredView && recovered) {
            bool finished = false;
            QObject::connect(recovered, &EngineTab::loadFinished,
                             recovered,
                             [&finished](bool) { finished = true; });
            recovered->load(probe);
            pumpUntil([&finished]() { return finished; }, 30000);
            pumpUntil([]() { return false; }, 2000);
            const QImage grab = recoveredView->grab().toImage();
            int distinct = 0;
            QSet<QRgb> colors;
            for (int y = 0; y < grab.height() && distinct <= 100; ++y) {
                for (int x = 0; x < grab.width(); ++x) {
                    const QRgb pixel = grab.pixel(x, y);
                    if (!colors.contains(pixel)) {
                        colors.insert(pixel);
                        ++distinct;
                    }
                }
            }
            report(QStringLiteral("recovery-renders"),
                   finished && distinct > 100
                   && !recoveredView->isPoisoned());
            // RC09: the committed servo visit must land in the shared
            // app-side history store — EngineTab records page commits
            // into the persona-bound HistoryManager (the facade's
            // history.db under the smoke store), the same file a
            // Chromium tab's WebPage wiring writes.
            report(QStringLiteral("history-recorded"),
                   HistoryManager::instance()->historyContains(
                       probe.toString()));
            // ENG36: a live view no longer refuses a concurrent
            // second — page AND view both mint alongside the
            // recovered one.
            Engine::Profile *profile =
                servo->createProfile(Engine::ProfileOptions(), nullptr);
            Engine::Page *coPage =
                profile ? servo->createPage(profile, nullptr) : nullptr;
            QWidget *coWidget =
                coPage ? servo->createView(coPage, nullptr) : nullptr;
            ServoView *coView = qobject_cast<ServoView *>(coWidget);
            report(QStringLiteral("second-view-coexists"),
                   coView && coView->isReady()
                   && !coView->isPoisoned());
            delete coWidget;
            delete coPage;
            // profile is servo's shared backend-owned context —
            // never deleted here (see second-view-allowed-live-crash).

            // The in-tab retry path: re-poison the recovered view,
            // let paintEvent install "Try Servo Again", click it —
            // EngineTab tears the dead objects down and recreates
            // page+view on a THIRD SeInstance.  The restart is
            // queued (the click must finish its signal emission
            // before the owning view dies), so the wait is on
            // pageRecreated, not the click's return.
            QPointer<ServoView> oldView = recoveredView;
            bool recreated = false;
            QObject::connect(recovered, &EngineTab::pageRecreated,
                             recovered,
                             [&recreated]() { recreated = true; });
            qputenv("SE_SELFTEST_PANIC", "1");
            recoveredView->spinOnce();
            qunsetenv("SE_SELFTEST_PANIC");
            report(QStringLiteral("re-poisoned"),
                   recoveredView->isPoisoned());
            recoveredView->grab();
            QPushButton *retry =
                recoveredView->findChild<QPushButton *>();
            report(QStringLiteral("retry-button-present"),
                   retry != nullptr);
            if (retry)
                retry->click();
            pumpUntil([&recreated]() { return recreated; }, 10000);
            pumpDeletes();
            ServoView *retried = recovered->page()
                ? qobject_cast<ServoView *>(recovered->page()->view())
                : nullptr;
            report(QStringLiteral("retry-recreates"),
                   retried && retried != oldView
                   && retried->isReady() && !retried->isPoisoned());
            if (retried) {
                pumpUntil([recovered, &probe]() {
                    return recovered->url() == probe;
                }, 30000);
                report(QStringLiteral("retry-reloads"),
                       recovered->url() == probe);
            }
        }
#endif
        report(QStringLiteral("swap-back-final"),
               tabs.reloadTabInEngine(0, QStringLiteral("webengine")));
        pumpDeletes();
        report(QStringLiteral("original-kept"),
               tabs.webView(0) != nullptr);
    }

    // ENG30: the reported "start page can not be changed to servo /
    // the servo start page is never viewable" — newTab() created the
    // engine tab but never navigated it, and a swapped tab kept the
    // SOURCE engine's branded start page.
    {
        const QVariant savedDefault = ProfileSettings().value(
            QLatin1String("MainWindow/defaultEngine"));
        EngineRegistry::setDefaultBackendId(QStringLiteral("servo"));

        const QUrl servoStart(
            QStringLiteral("qrc:/startpage-servo.html"));
        const QUrl chromiumStart(
            QStringLiteral("qrc:/startpage.html"));
        TabWidget tabs;
        tabs.newTab();   // default engine pick -> servo tab
        EngineTab *tab = tabs.engineTab(0);
        report(QStringLiteral("newtab-is-servo"), tab != nullptr);
        if (tab && tab->page()) {
            pumpUntil([tab, &servoStart]() {
                return tab->url() == servoStart;
            }, 30000);
            report(QStringLiteral("newtab-shows-startpage"),
                   tab->url() == servoStart);

            // (c): Home on the servo tab must land the SERVO variant
            // even when the app default flips back to chromium — the
            // about:home pick is re-resolved for the destination
            // engine at dispatch, not taken from the default.
            EngineRegistry::setDefaultBackendId(
                QStringLiteral("webengine"));
            tabs.loadString(QStringLiteral("about:home"));
            pumpUntil([tab, &servoStart]() {
                return tab->url() == servoStart;
            }, 30000);
            report(QStringLiteral("home-keeps-servo-branding"),
                   tab->url() == servoStart);

            // (b): a swapped tab's carried start page re-brands to
            // the destination engine in both directions.
            report(QStringLiteral("swap-servo-to-chromium"),
                   tabs.reloadTabInEngine(0, QStringLiteral("webengine")));
            pumpDeletes();
            if (WebView *view = tabs.webView(0)) {
                pumpUntil([view, &chromiumStart]() {
                    return view->url() == chromiumStart;
                }, 30000);
                report(QStringLiteral("swap-brands-chromium"),
                       view->url() == chromiumStart);
            }
            report(QStringLiteral("swap-chromium-to-servo"),
                   tabs.reloadTabInEngine(0, QStringLiteral("servo")));
            tab = tabs.engineTab(0);
            if (tab) {
                pumpUntil([tab, &servoStart]() {
                    return tab->url() == servoStart;
                }, 30000);
                report(QStringLiteral("swap-brands-servo"),
                       tab->url() == servoStart);
            }
            // End on chromium — the swap destroys the servo view, and
            // the slot checks below need the instance freed.
            report(QStringLiteral("swap-back-brands-chromium"),
                   tabs.reloadTabInEngine(0, QStringLiteral("webengine")));
            pumpDeletes();
        }

        if (savedDefault.isValid())
            EngineRegistry::setDefaultBackendId(savedDefault.toString());
        else
            ProfileSettings().remove(QLatin1String("MainWindow/defaultEngine"));
    }

#ifdef ARKTOS_SERVO
    // (d) a freed slot is really free — the direct-API path (the old
    // "second-page-refused" leg's counterpart) now gets a fresh page
    // AND a live fresh instance, not a refusal and not the dead graph.
    pumpDeletes();
    report(QStringLiteral("slot-freed"),
           ServoView::instanceAvailable());
    {
        Engine::Profile *profile =
            servo->createProfile(Engine::ProfileOptions(), nullptr);
        Engine::Page *page =
            profile ? servo->createPage(profile, nullptr) : nullptr;
        QWidget *view =
            page ? servo->createView(page, nullptr) : nullptr;
        ServoView *servoView = qobject_cast<ServoView *>(view);
        report(QStringLiteral("post-destroy-recreates"),
               servoView && servoView->isReady()
               && !servoView->isPoisoned());
        delete view;
        delete page;
        delete profile;
    }

    // (e) ENG35 — adblock through the shim's load gate.  The gate
    // consults the profile's RequestPolicy per resource load; the
    // probe wrapper proves the gate fired and which verdict it
    // served.  A deny is an empty 403 — the request never reaches
    // the wire (no fetch is issued at all), which the tally +
    // verdict pair asserts.
    {
        Engine::Profile *profile =
            servo->createProfile(Engine::ProfileOptions(), nullptr);
        Engine::Page *page =
            profile ? servo->createPage(profile, nullptr) : nullptr;
        QWidget *view =
            page ? servo->createView(page, nullptr) : nullptr;
        ServoView *gateView = qobject_cast<ServoView *>(view);
        report(QStringLiteral("load-gate-symbol"),
               servo->capabilities().requestInterception);
        if (gateView && gateView->isReady()) {
            AdBlockManager *manager = AdBlockManager::instance();
            manager->customRules()->addRule(AdBlockRule(
                QStringLiteral("||servo-gate-block.invalid^")));
            manager->installOnProfile(profile);
            report(QStringLiteral("gate-policy-bound"),
                   profile->requestPolicy() != nullptr);
            if (profile->requestPolicy()) {
                GateProbePolicy probe(profile->requestPolicy());
                profile->setRequestPolicy(&probe);

                // Allow leg FIRST — no rule covers this host; the
                // gate must consult and pass (verdict Allow, no
                // tally).  It runs before the deny because in this
                // servo pin a webview.load() issued while a previous
                // top-level navigation is still in flight is aborted
                // constellation-side — and the allow leg's fetch must
                // be given time to conclude (DNS fails on .invalid)
                // before the deny leg navigates.
                page->load(QUrl(QStringLiteral(
                    "http://servo-gate-allow.invalid/")));
                pumpUntil([&probe]() { return probe.calls > 0; }, 15000);
                report(QStringLiteral("adblock-allow-passes"),
                       probe.calls > 0
                       && probe.lastAction == Engine::RequestAction::Allow
                       && AdBlockRequestInterceptor::blockedRequestCount(
                              QStringLiteral("servo-gate-allow.invalid")) == 0);

                // Let the failed fetch settle — see above; racing it
                // would drop the deny leg's navigation.
                pumpUntil([]() { return false; }, 15000);

                // Deny leg — a blocklisted main-frame load; the gate
                // serves an empty 403 and the request never reaches
                // the wire (no fetch is issued at all), which the
                // verdict + tally pair asserts.
                const int callsBefore = probe.calls;
                page->load(QUrl(QStringLiteral(
                    "http://servo-gate-block.invalid/")));
                pumpUntil([&probe, callsBefore]() {
                    return probe.calls > callsBefore;
                }, 15000);
                report(QStringLiteral("gate-consults-policy"),
                       probe.calls > callsBefore);
                report(QStringLiteral("adblock-deny-tally"),
                       probe.lastAction == Engine::RequestAction::Block
                       && AdBlockRequestInterceptor::blockedRequestCount(
                              QStringLiteral("servo-gate-block.invalid")) > 0);
                profile->setRequestPolicy(probe.m_inner);
            }
        }
        delete view;
        delete page;
        // profile is servo's shared backend-owned context — never
        // deleted (see second-view-allowed-live-crash).
    }

    // (g) ENG36 — multi-view: two Servo views coexist on the shared
    // engine (the user report — a second Servo tab used to be
    // refused).  Both load the fixture, killing the first leaves the
    // second loading and painting on the surviving engine, and a
    // fresh third view mints into the freed slot.
    {
        Engine::Profile *profile =
            servo->createProfile(Engine::ProfileOptions(), nullptr);
        Engine::Page *pageA =
            profile ? servo->createPage(profile, nullptr) : nullptr;
        Engine::Page *pageB =
            profile ? servo->createPage(profile, nullptr) : nullptr;
        report(QStringLiteral("multi-view-pages"), pageA && pageB);
        QWidget *widgetA =
            pageA ? servo->createView(pageA, nullptr) : nullptr;
        QWidget *widgetB =
            pageB ? servo->createView(pageB, nullptr) : nullptr;
        ServoView *viewA = qobject_cast<ServoView *>(widgetA);
        ServoView *viewB = qobject_cast<ServoView *>(widgetB);
        report(QStringLiteral("multi-view-live"),
               viewA && viewA->isReady()
               && viewB && viewB->isReady());
        if (viewA && viewB && viewA->isReady() && viewB->isReady()) {
            widgetA->resize(480, 320);
            widgetB->resize(480, 320);
            bool finA = false, finB = false;
            QObject::connect(viewA, &ServoView::loadFinished, viewA,
                             [&finA](bool) { finA = true; });
            QObject::connect(viewB, &ServoView::loadFinished, viewB,
                             [&finB](bool) { finB = true; });
            pageA->load(probe);
            pageB->load(probe);
            pumpUntil([&finA, &finB]() { return finA && finB; }, 30000);
            report(QStringLiteral("multi-view-both-load"),
                   finA && finB);
            pumpUntil([]() { return false; }, 1500);
            report(QStringLiteral("multi-view-both-frames"),
                   viewA->frameCount() > 0 && viewB->frameCount() > 0);
            // Per-view teardown: destroying view A is not an engine
            // event — B must keep its instance, its paint flow and
            // its ability to navigate on the surviving engine.
            delete widgetA;
            widgetA = nullptr;
            viewA = nullptr;
            pumpDeletes();
            report(QStringLiteral("multi-view-survivor"),
                   viewB->isReady() && !viewB->isPoisoned()
                   && ServoView::instanceActive());
            finB = false;
            pageB->load(probe);
            pumpUntil([&finB]() { return finB; }, 30000);
            report(QStringLiteral("multi-view-survivor-loads"), finB);
            // The freed slot mints again on the same engine — the
            // per-view recovery path.
            Engine::Page *pageC =
                servo->createPage(profile, nullptr);
            QWidget *widgetC =
                pageC ? servo->createView(pageC, nullptr) : nullptr;
            ServoView *viewC = qobject_cast<ServoView *>(widgetC);
            report(QStringLiteral("multi-view-remint"),
                   viewC && viewC->isReady()
                   && !viewC->isPoisoned());
            delete widgetC;
            delete pageC;
        }
        delete widgetA;
        delete widgetB;
        delete pageA;
        delete pageB;
        // profile is servo's shared backend-owned context — never
        // deleted (see second-view-allowed-live-crash).
    }

    // (f) ENG35 — the BiDi panel's honesty on a servo tab: the
    // context selector lists the tab DISABLED with the reason, and
    // the backend's devTools capability stays false (servo's
    // devtools crate serves the Firefox remote protocol on
    // 127.0.0.1:7000 — a transport the CDP client cannot read, so no
    // fake channel is wired).
    report(QStringLiteral("bidi-devtools-false"),
           !servo->capabilities().devTools);
    {
        TabWidget tabs;
        tabs.makeNewTab(true);
        tabs.reloadTabInEngine(0, QStringLiteral("servo"));
        BidiPanel panel;
        panel.setTabWidget(&tabs);
        bool disabledWithReason = false;
        for (QComboBox *combo : panel.findChildren<QComboBox *>()) {
            QStandardItemModel *model =
                qobject_cast<QStandardItemModel *>(combo->model());
            if (!model)
                continue;
            for (int i = 0; i < combo->count(); ++i) {
                QStandardItem *item = model->item(i);
                const bool disabled = item
                    && !(item->flags() & Qt::ItemIsEnabled);
                const QString tip =
                    combo->itemData(i, Qt::ToolTipRole).toString();
                if (disabled && tip.contains(QLatin1String("devtools")))
                    disabledWithReason = true;
            }
        }
        report(QStringLiteral("bidi-combo-disabled-reason"),
               disabledWithReason);
    }
    // The smoke returns without exec(), so aboutToQuit never fires —
    // drive the engine's graceful shutdown explicitly or servo
    // threads outlive it into libc's static teardown (a
    // pthread_mutex_destroy-busy SIGSEGV at exit).
    ServoBackend::shutdownEngine();
#endif

    qInfo() << "servo-smoke:" << (ok ? "PASS" : "FAIL");
    return ok ? 0 : 1;
}

// PVAULT04: --vault-smoke* exercises the profile vault across the
// real app lifecycle, no stub WebView needed — the legs are
// filesystem + ProfileVault calls only.  --vault-smoke-seed creates,
// seeds and seals a dedicated profile id; --vault-smoke-dirty-seed
// additionally re-opens it then dies hard (_exit: no destructors,
// no auto-lock) to plant the crash-survivor DirtyUnlocked state a
// real kill leaves; --vault-smoke runs against the planted state —
// a locked profile must boot without unpacking anything (then the
// prompt path's unseal() runs and a normal exit lets the teardown
// auto-lock re-seal, which the driver verifies on disk after the
// process is gone), a dirty profile must surface in the boot scan
// and accept the re-seal offer.
int vaultSmoke(BrowserApplication &application,
                      const QStringList &args)
{
    const QLatin1String id("vsmoke");
    const QByteArray password("vault-smoke-pw");
    ProfileVault *vault = ProfileVault::instance();
    bool ok = true;
    const auto check = [&ok](const QString &what, bool pass) {
        qInfo() << "vault-smoke:" << (pass ? "PASS" : "FAIL") << what;
        ok = ok && pass;
    };
    const auto verdict = [&ok]() {
        qInfo() << "vault-smoke:" << (ok ? "PASS" : "FAIL");
        return ok ? 0 : 1;
    };

    const QString dir = ProfileVault::profileDirFor(id);
    const QString vdir = ProfileVault::vaultDirFor(id);
    const auto vaultPath = [&vdir](const QString &name) {
        return vdir + QLatin1Char('/') + name;
    };
    const auto dirIsEmpty = [&dir]() {
        return QDir(dir).entryList(
                   QDir::AllEntries | QDir::NoDotAndDotDot
                       | QDir::Hidden | QDir::System)
            .isEmpty();
    };

    if (args.contains(QLatin1String("--vault-smoke-seed"))
            || args.contains(QLatin1String("--vault-smoke-dirty-seed"))) {
        check(QLatin1String("rustcore vault available"),
              ProfileVault::isAvailable());
        if (!ok)
            return verdict();
        QDir().mkpath(dir + QLatin1String("/cache"));
        const auto seed = [&dir](const QString &rel,
                                 const QByteArray &bytes) {
            QFile f(dir + QLatin1Char('/') + rel);
            if (!f.open(QIODevice::WriteOnly | QIODevice::Truncate))
                return false;
            return f.write(bytes) == bytes.size();
        };
        check(QLatin1String("seed history.db"),
              seed(QLatin1String("history.db"),
                   "VSMOKE-CANARY history"));
        check(QLatin1String("seed cookies"),
              seed(QLatin1String("cookies"), "VSMOKE-CANARY cookies"));
        check(QLatin1String("seed settings.ini"),
              seed(QLatin1String("settings.ini"),
                   "VSMOKE-CANARY settings"));
        check(QLatin1String("seed cache/blob.bin"),
              seed(QLatin1String("cache/blob.bin"), "cached"));
        check(QLatin1String("seal"),
              vault->seal(id, password) == ProfileVault::NoError);
        check(QLatin1String("locked after seed"),
              vault->state(id) == ProfileVault::Locked);
        if (!args.contains(QLatin1String("--vault-smoke-dirty-seed")))
            return verdict();
        check(QLatin1String("unseal for dirty plant"),
              vault->unseal(id, password) == ProfileVault::NoError);
        check(QLatin1String("dirty state planted"),
              vault->state(id) == ProfileVault::DirtyUnlocked);
        const int rc = verdict();
        // The crash: _exit skips ~BrowserApplication AND the
        // qAddPostRoutine auto-lock, leaving plaintext + the armed
        // dirty marker exactly as a kill would.
        (void)fflush(nullptr);
        ::_exit(rc);
    }

    const ProfileVault::State state = vault->state(id);
    if (state == ProfileVault::Locked) {
        // Locked-profile boot: the ctor already ran the dirty scan —
        // nothing unpacked, the blob + marker are intact, no canary
        // materialized as plaintext.
        check(QLatin1String("blob + marker present"),
              QFile::exists(vaultPath(QLatin1String("vault.arv")))
                  && QFile::exists(
                         vaultPath(QLatin1String("vault.lock"))));
        check(QLatin1String("no plaintext unpacked on boot"),
              dirIsEmpty());
        check(QLatin1String("dirty scan quiet on locked"),
              vault->dirtyProfiles().isEmpty());
        // The unlock prompt's call (PVAULT03's dialog drives this
        // same unseal); a normal exit then lets ~BrowserApplication's
        // auto-lock re-seal from custody — verified on disk after
        // the process exits.
        check(QLatin1String("unseal (prompt path)"),
              vault->unseal(id, password) == ProfileVault::NoError);
        QFile canary(dir + QLatin1String("/history.db"));
        check(QLatin1String("canary restored"),
              canary.open(QIODevice::ReadOnly)
                  && canary.readAll().contains("VSMOKE-CANARY"));
        check(QLatin1String("dirty marker armed post-unlock"),
              vault->state(id) == ProfileVault::DirtyUnlocked);
        const int rc = verdict();
        QTimer::singleShot(500, &application,
                           [&application, rc]() {
                               application.exit(rc);
                           });
        return application.exec();
    }
    if (state == ProfileVault::DirtyUnlocked) {
        // Dirty boot: the ctor's checkForDirtyProfiles already
        // qWarned + emitted — the scan result is the offer's input.
        check(QLatin1String("dirty detected at boot"),
              vault->dirtyProfiles().contains(id));
        check(QLatin1String("crash plaintext still live"),
              !dirIsEmpty());
        // Accept "Re-seal now": a fresh process holds no password
        // custody, so the offer re-collects it — seal() is the call
        // the offer's handler makes.
        check(QLatin1String("re-seal needs a password"),
              vault->lockProfile(id) == ProfileVault::NoPassword);
        check(QLatin1String("re-seal offer accepted"),
              vault->seal(id, password) == ProfileVault::NoError);
        check(QLatin1String("locked after offer"),
              vault->state(id) == ProfileVault::Locked);
        return verdict();
    }
    qInfo() << "vault-smoke: FAIL (unexpected state" << int(state)
            << "— run --vault-smoke-seed or --vault-smoke-dirty-seed"
               " first)";
    return 1;
}

// ICONS01-04 verification, extracted from main() in split phase 2 —
// fully self-contained icon-theme coverage checks (synchronous, no
// engine, no fixtures).  Returns the process exit code.
int iconsSmoke()
{
    int failures = 0;
    auto check = [&failures](const QString &what, bool ok) {
        qInfo() << "icons-smoke:" << what << (ok ? "PASS" : "FAIL");
        if (!ok)
            ++failures;
    };
    auto opaquePixels = [](const QImage &image) {
        int count = 0;
        for (int y = 0; y < image.height(); ++y)
            for (int x = 0; x < image.width(); ++x)
                if (image.pixelColor(x, y).alpha() > 40)
                    ++count;
        return count;
    };

    const QStringList names = ArktosIcon::names();
    check(QLatin1String("name count"), names.count() >= 30);
    const QStringList sets = { QLatin1String("adwaita"),
                               QLatin1String("breeze"),
                               QLatin1String("tabler") };
    for (const QString &set : sets) {
        ArktosIcon::setTheme(set);
        int missing = 0;
        for (const QString &name : names) {
            const QImage image = ArktosIcon::get(name)
                .pixmap(QSize(24, 24)).toImage();
            if (image.isNull() || opaquePixels(image) == 0) {
                qInfo() << "icons-smoke: missing" << set << name;
                ++missing;
            }
        }
        check(set + QLatin1String(" coverage"), missing == 0);

        // ICONS04: the nav cluster must render as one family —
        // same monochrome paint (a red NegativeText glyph used to
        // slip through here) and reload/stop at the arrows' visual
        // weight, not a heavier filled style.
        auto navImage = [](const QLatin1String &iconName) {
            return ArktosIcon::get(iconName)
                .pixmap(QSize(18, 18)).toImage();
        };
        bool monochrome = true;
        int maxSpread = 0;
        const QStringList navNames = {
            QLatin1String("go-previous"), QLatin1String("go-next"),
            QLatin1String("view-refresh"),
            QLatin1String("process-stop") };
        for (const QString &navName : navNames) {
            const QImage image = navImage(
                QLatin1String(navName.toLatin1()));
            for (int y = 0; y < image.height() && monochrome; ++y) {
                for (int x = 0; x < image.width(); ++x) {
                    const QColor color = image.pixelColor(x, y);
                    if (color.alpha() <= 100)
                        continue;
                    const int spread = qMax(
                        qAbs(color.red() - color.green()),
                        qMax(qAbs(color.green() - color.blue()),
                             qAbs(color.red() - color.blue())));
                    maxSpread = qMax(maxSpread, spread);
                    if (spread > 60) {
                        monochrome = false;
                        break;
                    }
                }
            }
        }
        check(set + QLatin1String(" nav monochrome")
                  + QLatin1String(" (spread ")
                  + QString::number(maxSpread) + QLatin1String(")"),
              monochrome);
        const int arrowInk = qMax(1,
            (opaquePixels(navImage(QLatin1String("go-previous")))
             + opaquePixels(navImage(QLatin1String("go-next")))) / 2);
        const int refreshInk = opaquePixels(
            navImage(QLatin1String("view-refresh")));
        const int stopInk = opaquePixels(
            navImage(QLatin1String("process-stop")));
        check(set + QLatin1String(" nav weight"), refreshInk > 0
              && refreshInk <= arrowInk * 2
              && stopInk <= arrowInk * 2);

        // getOnDark serves the tor chrome's dark surfaces: light
        // glyphs from the -dark file, falling back to get().
        const QImage onDark = ArktosIcon::getOnDark(
            QLatin1String("go-previous"))
            .pixmap(QSize(18, 18)).toImage();
        qlonglong darkLum = 0;
        int darkOpaque = 0;
        for (int y = 0; y < onDark.height(); ++y)
            for (int x = 0; x < onDark.width(); ++x) {
                const QColor color = onDark.pixelColor(x, y);
                if (color.alpha() > 100) {
                    darkLum += qGray(color.rgb());
                    ++darkOpaque;
                }
            }
        check(set + QLatin1String(" onDark light"),
              darkOpaque > 0 && darkLum / darkOpaque > 140);
    }

    // Live apply: an existing QIcon follows setThemeName — that
    // is what makes the Settings combo need no widget rewiring.
    ArktosIcon::setTheme(QLatin1String("adwaita"));
    const QIcon live = ArktosIcon::get(QLatin1String("go-previous"));
    const QImage before = live.pixmap(QSize(24, 24)).toImage();
    ArktosIcon::setTheme(QLatin1String("tabler"));
    check(QLatin1String("live switch"),
          before != live.pixmap(QSize(24, 24)).toImage());

    // A dark palette selects the pre-recolored -dark variant (Qt
    // renders currentColor black, it does not palette-recolor).
    const QPalette savedPalette = qApp->palette();
    qApp->setPalette(BrowserTheme::darkPalette());
    check(QLatin1String("dark variant selection"),
          ArktosIcon::effectiveThemeName(QLatin1String("tabler"))
              == QLatin1String("arktos-tabler-dark"));
    ArktosIcon::setTheme(QLatin1String("tabler"));
    const QImage darkImage = ArktosIcon::get(QLatin1String("go-previous"))
        .pixmap(QSize(24, 24)).toImage();
    qlonglong luminance = 0;
    int opaque = 0;
    for (int y = 0; y < darkImage.height(); ++y) {
        for (int x = 0; x < darkImage.width(); ++x) {
            const QColor color = darkImage.pixelColor(x, y);
            if (color.alpha() > 128) {
                luminance += qGray(color.rgb());
                ++opaque;
            }
        }
    }
    check(QLatin1String("dark glyphs light"),
          opaque > 0 && luminance / opaque > 140);

    // ICONS12: the retired "native" id (and any unknown pick)
    // migrates to the default bundled set, so a profile pinned to
    // it still renders light -dark art on dark chrome.
    ArktosIcon::setTheme(QLatin1String("native"));
    check(QLatin1String("retired id migrates"),
          QIcon::themeName() == QLatin1String("arktos-tabler-dark"));
    const QImage nativeDark = ArktosIcon::get(
        QLatin1String("go-previous")).pixmap(QSize(24, 24)).toImage();
    luminance = 0;
    opaque = 0;
    for (int y = 0; y < nativeDark.height(); ++y) {
        for (int x = 0; x < nativeDark.width(); ++x) {
            const QColor color = nativeDark.pixelColor(x, y);
            if (color.alpha() > 128) {
                luminance += qGray(color.rgb());
                ++opaque;
            }
        }
    }
    check(QLatin1String("migrated dark glyphs light"),
          opaque > 0 && luminance / opaque > 140);
    qApp->setPalette(savedPalette);

    // ICONS13: the bundled Tabler set is the last resort — under
    // a theme that does not exist at all, names still resolve
    // through the fallback theme rather than painting blank.
    QIcon::setThemeName(QLatin1String("arktos-does-not-exist"));
    check(QLatin1String("bundled fallback"),
          !ArktosIcon::get(QLatin1String("tab-new"))
               .pixmap(QSize(16, 16)).isNull());
    check(QLatin1String("bundled fallback (nav)"),
          !ArktosIcon::get(QLatin1String("go-previous"))
               .pixmap(QSize(16, 16)).isNull());

    ArktosIcon::setTheme(ArktosIcon::theme());
    qInfo() << "icons-smoke:" << (failures == 0 ? "PASS" : "FAIL")
            << failures << "failures";
    return failures == 0 ? 0 : 1;
}

// Asynchronous cookie-store verification, extracted from main() in
// split phase 2.  Unlike iconsSmoke() this mode only *arms* timers —
// the process keeps starting up normally and the event loop drives the
// poll to completion, so this is a setup call, not run-and-return.
void cookieSmokeSetup(BrowserApplication &application, CookieJar *cookieJar)
{
    QTimer::singleShot(0, &application, [cookieJar]() {
        QNetworkCookie allowed("arktos_smoke", "1");
        allowed.setDomain(QLatin1String("example.com"));
        cookieJar->setCookiesFromUrl(QList<QNetworkCookie>() << allowed,
                                     QUrl(QLatin1String("http://example.com/")));

        cookieJar->setBlockedCookies(QStringList() << QLatin1String("blocked.example"));
        QNetworkCookie blocked("arktos_blocked", "1");
        blocked.setDomain(QLatin1String("blocked.example"));
        cookieJar->setCookiesFromUrl(QList<QNetworkCookie>() << blocked,
                                     QUrl(QLatin1String("http://blocked.example/")));
    });
    // The cookie store mirror updates asynchronously via
    // cookieAdded — poll for the allowed cookie instead of
    // checking once at a fixed delay (marginal on slow builds).
    QTimer *cookiePoll = new QTimer(&application);
    auto cookiePollTicks = std::make_shared<int>(0);
    QObject::connect(cookiePoll, &QTimer::timeout, &application,
                     [&application, cookieJar, cookiePoll,
                      cookiePollTicks]() {
        const QList<QNetworkCookie> allowed =
            cookieJar->cookiesForUrl(QUrl(QLatin1String("http://example.com/")));
        const QList<QNetworkCookie> blocked =
            cookieJar->cookiesForUrl(QUrl(QLatin1String("http://blocked.example/")));
        bool found = false;
        for (const QNetworkCookie &cookie : allowed)
            found |= (cookie.name() == "arktos_smoke");
        const bool pass = blocked.isEmpty() && found;
        if (!pass && ++*cookiePollTicks <= 20)
            return; // retry for ~10s
        qInfo() << "cookie-smoke:" << (pass ? "PASS" : "FAIL")
                << "(allowed:" << allowed.count() << "blocked:" << blocked.count() << ")";
        cookiePoll->stop();
        // leave no test residue in the saved exception list
        cookieJar->setBlockedCookies(QStringList());
        application.exit(pass ? 0 : 1);
    });
    cookiePoll->start(500);
}

// ---- async arm-and-continue smoke setups (batch extraction) ----

void namSmokeSetup(BrowserApplication &application, NetworkAccessManager *networkAccessManager)
{
    QNetworkRequest request(QUrl::fromLocalFile(QStringLiteral("/etc/hostname")));
    QNetworkReply *reply = networkAccessManager->get(request);
    QObject::connect(reply, &QNetworkReply::finished, &application,
                     [&application, reply]() {
        qInfo() << "nam-smoke:" << reply->error() << reply->url();
        application.exit(reply->error() == QNetworkReply::NoError ? 0 : 1);
    });
}

void historySmokeSetup(BrowserApplication &application, WebView *view)
{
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

// ---- PROF03 profile-wipe harness (batch extraction) ----

int profileWipeArmSmoke()
{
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

int profileWipeChildSmoke()
{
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

int profileWipeSmoke()
{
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

