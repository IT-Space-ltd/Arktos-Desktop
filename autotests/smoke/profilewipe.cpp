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


int profileWipeChildSmoke(BrowserApplication &application)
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


int profileWipeSmoke(BrowserApplication &application)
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

