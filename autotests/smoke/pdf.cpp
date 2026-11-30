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

int pdfSmokeSmoke(const QStringList &args, BrowserApplication &application, WebView *view, QWebEngineProfile *profile, DownloadManager *downloadManager)
{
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
    return application.exec();
}


int pdfviewSmokeSmoke(const QStringList &args, BrowserApplication &application, WebView *view)
{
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
    return application.exec();
}


int printpreviewSmokeSmoke(const QStringList &args, WebView *view, QMainWindow &window, BrowserApplication &application)
{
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
    return application.exec();
}

