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

int fingerprintSmokeSmoke(const QStringList &args, QWebEngineProfile *profile, BrowserApplication &application)
{
    int failures = 0;
    const auto check = [&failures](bool ok, const char *what) {
        qInfo() << "fingerprint-smoke:" << what
                << (ok ? "PASS" : "FAIL");
        if (!ok)
            ++failures;
    };

    ProfileSettings settings;

    // (b) Accept-Language normalization — a distinctive stored
    // list proves the toggle replaces it rather than appending or
    // reading the locale.
    settings.setValue(QLatin1String("network/acceptLanguages"),
                      QStringList{QLatin1String("Klingon [tlh]")});
    settings.setValue(QLatin1String("privacy/normalizeAcceptLanguage"),
                      false);
    check(AcceptLanguageDialog::acceptLanguages()
              == QStringList{QLatin1String("Klingon [tlh]")},
          "toggle off keeps the configured list");
    settings.setValue(QLatin1String("privacy/normalizeAcceptLanguage"),
                      true);
    check(AcceptLanguageDialog::acceptLanguages()
              == AcceptLanguageDialog::normalizedAcceptLanguages(),
          "toggle on normalizes the list");

    const QByteArray normalizedHeader = AcceptLanguageDialog::httpString(
        AcceptLanguageDialog::normalizedAcceptLanguages());
    check(normalizedHeader == "en-US, en;q=0.9",
          "normalized header string");
    BrowserProfile::applySettings(profile);
    check(profile->httpAcceptLanguage()
              == QString::fromUtf8(normalizedHeader),
          "profile sends normalized Accept-Language");
    // The app-side NAM's wire header is verified in the child run
    // (its /nam request is captured by the fixture server).

    // (a) TZ env round-trip — the save/restore path that
    // SettingsDialog::saveToSettings() exercises mid-session.
    const bool tzWasSet = qEnvironmentVariableIsSet("TZ");
    const QByteArray tzBefore = qgetenv("TZ");
    settings.setValue(QLatin1String("privacy/reportUtcTimezone"), true);
    BrowserProfile::applyFingerprintEnvironment();
    check(qgetenv("TZ") == "UTC", "TZ forced to UTC");
    settings.setValue(QLatin1String("privacy/reportUtcTimezone"), false);
    BrowserProfile::applyFingerprintEnvironment();
    check(qgetenv("TZ") == tzBefore && qEnvironmentVariableIsSet("TZ") == tzWasSet,
          "TZ restored on disable");

    // (c) UA consistency — the identity the wire and navigator.*
    // expose must tell the same story: vanilla Chrome UA, no
    // QtWebEngine token, client-hints brands agreeing.
    check(profile->httpUserAgent()
              == BrowserProfile::defaultHttpUserAgent(),
          "profile UA is the vanilla Chrome UA");
    check(!profile->httpUserAgent().contains(QLatin1String("QtWebEngine")),
          "no QtWebEngine token");
    const QVariantMap brands = profile->clientHints()->fullVersionList();
    check(!brands.value(QLatin1String("Google Chrome")).toString().isEmpty()
          && brands.value(QLatin1String("Google Chrome"))
                 == brands.value(QLatin1String("Chromium")),
          "client hints brands agree with the UA");

    // Seed the toggles for the child run — it must see them in the
    // settings store before its engine initializes.
    settings.setValue(QLatin1String("privacy/reportUtcTimezone"), true);
    settings.setValue(QLatin1String("privacy/normalizeAcceptLanguage"), true);
    settings.sync();

    QProcess child;
    child.setProcessChannelMode(QProcess::ForwardedChannels);
    child.start(QCoreApplication::applicationFilePath(),
                QStringList{QStringLiteral("--fingerprint-child-smoke")});
    const bool childOk = child.waitForFinished(120000)
        && child.exitStatus() == QProcess::NormalExit
        && child.exitCode() == 0;
    check(childOk, "child run: normalized surface visible to JS");

    qInfo() << "fingerprint-smoke:" << (failures == 0 ? "PASS" : "FAIL")
            << failures << "failures";
    return failures == 0 ? 0 : 1;
    return application.exec();
}


int fingerprintChildSmokeSmoke(const QStringList &args, BrowserApplication &application, WebView *view, QWebEngineProfile *profile, NetworkAccessManager *networkAccessManager)
{
    int failures = 0;
    const auto check = [&failures](bool ok, const QString &what) {
        qInfo() << "fingerprint-smoke(child):" << what
                << (ok ? "PASS" : "FAIL");
        if (!ok)
            ++failures;
    };

    check(qgetenv("TZ") == "UTC",
          QLatin1String("TZ env forced pre-engine"));
    check(profile->httpAcceptLanguage()
              .startsWith(QLatin1String("en-US")),
          QLatin1String("profile accept-language normalized"));

    QTcpServer *server = new QTcpServer(&application);
    if (!server->listen(QHostAddress::LocalHost)) {
        qInfo() << "fingerprint-smoke(child): FAIL (listen)"
                << server->errorString();
        return 1;
    }
    auto capturedLang = std::make_shared<QHash<QString, QByteArray>>();
    QObject::connect(server, &QTcpServer::newConnection, &application,
                     [server, capturedLang]() {
        QTcpSocket *client = server->nextPendingConnection();
        QObject::connect(client, &QTcpSocket::readyRead, client,
                         [client, capturedLang]() {
            const QByteArray request = client->readAll();
            QString path;
            const QList<QByteArray> lines = request.split('\n');
            for (const QByteArray &line : lines) {
                if (line.startsWith("GET ")) {
                    path = QString::fromLatin1(
                        line.mid(4, line.indexOf(" HTTP/") - 4).trimmed());
                } else if (line.startsWith("Accept-Language: ")) {
                    capturedLang->insert(path,
                                         line.mid(17).trimmed());
                }
            }
            const QByteArray body =
                "<html><head><title>fingerprint-child</title>"
                "</head><body>probe</body></html>";
            client->write("HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n"
                "Content-Length: " + QByteArray::number(body.size())
                + "\r\nConnection: close\r\n\r\n" + body);
            client->disconnectFromHost();
        });
    });

    auto done = std::make_shared<bool>(false);
    auto finish = [&application, &failures, done](bool ok) {
        if (*done)
            return;
        *done = true;
        qInfo() << "fingerprint-smoke(child):"
                << (ok && failures == 0 ? "PASS" : "FAIL")
                << failures << "failures";
        application.exit(ok && failures == 0 ? 0 : 1);
    };

    QObject::connect(view, &QWebEngineView::loadFinished, &application,
                     [&application, view, profile, server, check,
                      capturedLang, finish, networkAccessManager](
                         bool ok) {
        if (!ok || view->url().isEmpty()
            || view->url().scheme() != QLatin1String("http"))
            return;
        view->enginePage()->runJavaScript(QStringLiteral(
            "JSON.stringify({"
            "tz: Intl.DateTimeFormat().resolvedOptions().timeZone,"
            "offset: new Date().getTimezoneOffset(),"
            "langs: navigator.languages,"
            "lang: navigator.language,"
            "ua: navigator.userAgent,"
            "platform: navigator.platform,"
            "brands: (navigator.userAgentData"
            " ? navigator.userAgentData.brands : null),"
            "webdriver: !!navigator.webdriver})"),
            [&application, profile, server, check, capturedLang, finish,
             networkAccessManager](const QVariant &result) {
            const QJsonObject probe = QJsonDocument::fromJson(
                result.toString().toUtf8()).object();
            qInfo() << "fingerprint-smoke(child): page reports"
                    << result.toString();

            const QString tz = probe.value(QLatin1String("tz")).toString();
            check(tz == QLatin1String("UTC")
                      || tz == QLatin1String("Etc/UTC")
                      || tz == QLatin1String("GMT")
                      || tz == QLatin1String("Etc/GMT"),
                  QStringLiteral("JS timezone is UTC (got %1)")
                      .arg(tz));
            check(probe.value(QLatin1String("offset")).toInt(-1) == 0,
                  QLatin1String("Date offset is 0"));

            QStringList langs;
            const QJsonArray langArray =
                probe.value(QLatin1String("langs")).toArray();
            for (const QJsonValue &v : langArray)
                langs << v.toString();
            check(langs == QStringList{QLatin1String("en-US"),
                                       QLatin1String("en")},
                  QStringLiteral("navigator.languages normalized (got %1)")
                      .arg(langs.join(QLatin1Char(','))));
            check(probe.value(QLatin1String("lang")).toString()
                      == QLatin1String("en-US"),
                  QLatin1String("navigator.language is en-US"));

            const QString ua =
                probe.value(QLatin1String("ua")).toString();
            check(ua == profile->httpUserAgent()
                      && !ua.contains(QLatin1String("QtWebEngine")),
                  QLatin1String("navigator.userAgent matches the wire UA"));
            check(probe.value(QLatin1String("platform")).toString()
                      .contains(QLatin1String("Linux")),
                  QLatin1String("navigator.platform consistent with UA"));
            bool chromeBrand = false;
            const QString presentedMajor = QString::number(
                BrowserProfile::presentedChromeMajor());
            const QJsonArray brandArray =
                probe.value(QLatin1String("brands")).toArray();
            for (const QJsonValue &v : brandArray) {
                const QJsonObject brand = v.toObject();
                const QString name =
                    brand.value(QLatin1String("brand")).toString();
                if (name == QLatin1String("Google Chrome"))
                    chromeBrand = true;
                // UA03: a version-bearing brand must not
                // contradict the presented UA milestone — a
                // UA/brand split is itself a fingerprint.
                if ((name == QLatin1String("Google Chrome")
                     || name == QLatin1String("Chromium"))) {
                    check(brand.value(QLatin1String("version")).toString()
                              == presentedMajor,
                          QStringLiteral("%1 brand presents major %2 "
                                         "(got %3)")
                              .arg(name, presentedMajor,
                                   brand.value(QLatin1String("version"))
                                       .toString()));
                }
            }
            check(chromeBrand,
                  QLatin1String("userAgentData brands carry Google Chrome"));
            check(!probe.value(QLatin1String("webdriver")).toBool(true),
                  QLatin1String("navigator.webdriver off"));

            const QString wireLang =
                QString::fromUtf8(capturedLang->value(
                    QLatin1String("/page")))
                    .remove(QLatin1Char(' '));
            check(wireLang == QLatin1String("en-US,en;q=0.9"),
                  QStringLiteral("wire Accept-Language normalized (got %1)")
                      .arg(QString::fromUtf8(
                          capturedLang->value(QLatin1String("/page")))));

            // The app-side fetch manager must tell the same story —
            // a configured list leaking through NAM headers would
            // defeat the normalization on suggestions/downloads.
            QNetworkReply *reply = networkAccessManager->get(
                QNetworkRequest(QUrl(QStringLiteral(
                    "http://127.0.0.1:%1/nam")
                    .arg(server->serverPort()))));
            QObject::connect(reply, &QNetworkReply::finished,
                             &application,
                             [reply, check, capturedLang, finish]() {
                reply->deleteLater();
                const QString namLang =
                    QString::fromUtf8(capturedLang->value(
                        QLatin1String("/nam")))
                        .remove(QLatin1Char(' '));
                check(reply->error() == QNetworkReply::NoError
                          && namLang == QLatin1String("en-US,en;q=0.9"),
                      QStringLiteral("NAM Accept-Language normalized (got %1)")
                          .arg(namLang));
                finish(true);
            });
        });
    });

    QTimer::singleShot(30000, &application, [finish]() {
        finish(false);
    });
    view->loadUrl(QUrl(QStringLiteral("http://127.0.0.1:%1/page")
                       .arg(server->serverPort())));
    return application.exec();
    return application.exec();
}


int fingerprintInjectSmokeSmoke(const QStringList &args, BrowserApplication &application, WebView *view, QWebEngineProfile *profile)
{
    int failures = 0;
    const auto check = [&failures](bool ok, const QString &what) {
        qInfo() << "fingerprint-inject-smoke:" << what
                << (ok ? "PASS" : "FAIL");
        if (!ok)
            ++failures;
    };

    ProfileSettings settings;
    FingerprintProtector *protector =
        FingerprintProtector::instance();

    // PRIV06: with no stored key the toggle defaults on — the
    // explicit false written for the baseline leg below is a
    // deliberate opt-out and must stay off.
    if (!settings.contains(
            QLatin1String("privacy/fingerprintProtection")))
        check(protector->isEnabled(),
              QLatin1String("protection defaults on (no stored key)"));

    // The seed is process-lifetime — two fresh children must
    // embed different values.
    QStringList seeds;
    for (int i = 0; i < 2; ++i) {
        QProcess child;
        child.start(QCoreApplication::applicationFilePath(),
            QStringList{QStringLiteral("--fingerprint-inject-seed")});
        if (child.waitForFinished(30000)
            && child.exitStatus() == QProcess::NormalExit
            && child.exitCode() == 0)
            seeds << QString::fromUtf8(
                child.readAllStandardOutput()).trimmed();
    }
    check(seeds.count() == 2 && seeds.at(0) != seeds.at(1),
          QStringLiteral("noise seed differs run-to-run (got %1)")
              .arg(seeds.join(QLatin1Char(','))));

    // Exemption bookkeeping — pure C++, no engine needed.
    protector->clearException(QLatin1String("127.0.0.1"));
    check(!protector->isExempt(QLatin1String("127.0.0.1")),
          QLatin1String("exemption list starts clean"));
    protector->addException(QLatin1String("127.0.0.1"), false);
    check(protector->isExempt(QLatin1String("127.0.0.1")),
          QLatin1String("session exemption recorded"));
    protector->clearException(QLatin1String("127.0.0.1"));

    QTcpServer *server = new QTcpServer(&application);
    if (!server->listen(QHostAddress::LocalHost)) {
        qInfo() << "fingerprint-inject-smoke: FAIL (listen)"
                << server->errorString();
        return 1;
    }
    QObject::connect(server, &QTcpServer::newConnection,
                     &application, [server]() {
        QTcpSocket *client = server->nextPendingConnection();
        QObject::connect(client, &QTcpSocket::readyRead, client,
                         [client]() {
            client->readAll();
            const QByteArray body =
                "<html><body>fingerprint</body></html>";
            client->write("HTTP/1.1 200 OK\r\n"
                "Content-Type: text/html\r\n"
                "Content-Length: " + QByteArray::number(body.size())
                + "\r\nConnection: close\r\n\r\n" + body);
            client->disconnectFromHost();
        });
    });
    const QString pageUrl = QStringLiteral(
        "http://127.0.0.1:%1/page").arg(server->serverPort());

    const QString probeSource = QStringLiteral(
        "(function(){"
        "var c=document.createElement('canvas');"
        "c.width=64;c.height=16;"
        "var x=c.getContext('2d');x.fillStyle='#f60';"
        "x.fillRect(0,0,64,16);x.fillStyle='#069';"
        "x.font='12px sans';x.fillText('fp',4,12);"
        "var glv=null,glr=null;"
        "try{var g=document.createElement('canvas')"
        ".getContext('webgl');"
        "if(g){var e=g.getExtension('WEBGL_debug_renderer_info');"
        "if(e){glv=g.getParameter(e.UNMASKED_VENDOR_WEBGL);"
        "glr=g.getParameter(e.UNMASKED_RENDERER_WEBGL);}}}"
        "catch(ignore){}"
        "return JSON.stringify({"
        "canvas:c.toDataURL(),"
        "hwc:navigator.hardwareConcurrency,"
        "devmem:(navigator.deviceMemory||0),"
        "plugins:navigator.plugins.length,"
        "glv:glv,glr:glr,"
        "tostr:CanvasRenderingContext2D.prototype"
        ".getImageData.toString()});})()");

    auto once = [view](std::function<void(bool)> fn) {
        auto conn = std::make_shared<QMetaObject::Connection>();
        *conn = QObject::connect(
            view, &QWebEngineView::loadFinished, view,
            [conn, fn](bool ok) {
                QObject::disconnect(*conn);
                fn(ok);
            });
    };
    auto loadAndProbe = [view, pageUrl, probeSource,
                         once](std::function<void(const QJsonObject &)> cb) {
        once([view, probeSource, cb](bool ok) {
            if (!ok) {
                cb(QJsonObject());
                return;
            }
            view->webPage()->runJavaScript(
                probeSource,
                [cb](const QVariant &result) {
                    cb(QJsonDocument::fromJson(
                           result.toString().toUtf8()).object());
                });
        });
        view->loadUrl(QUrl(pageUrl));
    };

    auto finish = [&application, &failures,
                   protector]() mutable {
        protector->clearException(QLatin1String("127.0.0.1"));
        qInfo() << "fingerprint-inject-smoke:"
                << (failures == 0 ? "PASS" : "FAIL")
                << failures << "failures";
        application.exit(failures == 0 ? 0 : 1);
    };

    auto baseline = std::make_shared<QJsonObject>();
    auto armed = std::make_shared<QJsonObject>();

    // Phase 0: unprotected baseline.
    settings.setValue(
        QLatin1String("privacy/fingerprintProtection"), false);
    BrowserProfile::applySettings(profile);
    loadAndProbe([&application, check, baseline, armed, &settings,
                  profile, protector, finish, loadAndProbe](
                     const QJsonObject &probe) mutable {
        *baseline = probe;
        check(!probe.isEmpty()
                  && !probe.value(QLatin1String("canvas"))
                      .toString().isEmpty(),
              QLatin1String("baseline page loaded + canvas read"));

        // Phase 1: armed — the same fixture under the
        // countermeasures.
        settings.setValue(
            QLatin1String("privacy/fingerprintProtection"), true);
        BrowserProfile::applySettings(profile);
        loadAndProbe([&application, check, baseline, armed,
                      protector, finish, loadAndProbe](
                         const QJsonObject &probe) mutable {
            *armed = probe;
            check(!probe.isEmpty(),
                  QLatin1String("armed page loaded"));
            check(!probe.value(QLatin1String("canvas"))
                      .toString().isEmpty()
                  && probe.value(QLatin1String("canvas"))
                         != baseline->value(QLatin1String("canvas")),
                  QLatin1String("canvas readout differs under protection"));
            check(probe.value(QLatin1String("hwc")).toInt() == 4,
                  QStringLiteral(
                      "navigator.hardwareConcurrency normalized (got %1)")
                      .arg(probe.value(QLatin1String("hwc")).toInt()));
            check(probe.value(QLatin1String("devmem")).toInt() == 8,
                  QStringLiteral(
                      "navigator.deviceMemory normalized (got %1)")
                      .arg(probe.value(QLatin1String("devmem")).toInt()));
            check(probe.value(QLatin1String("plugins")).toInt() == 0,
                  QStringLiteral(
                      "navigator.plugins empty (got %1)")
                      .arg(probe.value(QLatin1String("plugins")).toInt()));
            if (!probe.value(QLatin1String("glv")).isNull()) {
                check(probe.value(QLatin1String("glv")).toString()
                          == QLatin1String("Google Inc. (Intel)"),
                      QStringLiteral(
                          "WebGL vendor masked (got %1)")
                          .arg(probe.value(QLatin1String("glv"))
                                   .toString()));
                check(probe.value(QLatin1String("glr")).toString()
                          .startsWith(QLatin1String("ANGLE (Intel")),
                      QStringLiteral(
                          "WebGL renderer masked (got %1)")
                          .arg(probe.value(QLatin1String("glr"))
                                   .toString()));
            } else {
                qInfo() << "fingerprint-inject-smoke: no WebGL"
                           " context — vendor/renderer checks"
                           " skipped";
            }
            check(probe.value(QLatin1String("tostr")).toString()
                      .contains(QLatin1String("[native code]")),
                  QLatin1String(
                      "patched natives disguise as [native code]"));

            // Phase 2: one seed per session — a reload must
            // reproduce the same spoofed readouts (uniform
            // identity, not a new fingerprint per page).
            loadAndProbe([check, baseline, armed,
                          protector, finish, loadAndProbe](
                             const QJsonObject &probe) mutable {
                check(probe.value(QLatin1String("canvas"))
                          == armed->value(QLatin1String("canvas")),
                      QLatin1String(
                          "canvas readout stable across reload"));

                // Phase 3: a per-site exemption restores the real
                // readouts for that host.
                protector->addException(
                    QLatin1String("127.0.0.1"), false);
                protector->reinstallOnProfiles();
                loadAndProbe([check, baseline,
                              finish](const QJsonObject &probe)
                                 mutable {
                    check(probe.value(QLatin1String("canvas"))
                              == baseline->value(
                                  QLatin1String("canvas")),
                          QLatin1String(
                              "exempt host gets real canvas"));
                    check(probe.value(QLatin1String("plugins"))
                              == baseline->value(
                                  QLatin1String("plugins")),
                          QLatin1String(
                              "exempt host gets real plugins"));
                    finish();
                });
            });
        });
    });
    QTimer::singleShot(90000, &application, [finish]() mutable {
        qInfo() << "fingerprint-inject-smoke: FAIL (timeout)";
        finish();
    });
    return application.exec();
    return application.exec();
}


int fingerprintInjectSeedSmoke(const QStringList &args)
{
    const QString source =
        FingerprintProtector::instance()->scriptSource();
    const QRegularExpressionMatch match = QRegularExpression(
        QStringLiteral("var SEED = (\\d+)")).match(source);
    if (match.hasMatch())
        printf("%s\n", qPrintable(match.captured(1)));
    return match.hasMatch() ? 0 : 1;
}
