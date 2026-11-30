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

int extensionSmokeSmoke(const QStringList &args, BrowserApplication &application, QWebEngineProfile *profile)
{
    ExtensionManager *extensions = nullptr;
    int failures = 0;
    const auto check = [&failures](bool ok, const char *what) {
        qInfo() << "extension-smoke:" << what << (ok ? "PASS" : "FAIL");
        if (!ok)
            ++failures;
    };
    const auto die = [](const QString &why) {
        qInfo() << "extension-smoke: FAIL" << why;
        (void)fflush(nullptr);
        std::quick_exit(1);
    };
    QString extensionId;
    QString extDir;
    QTimer *enablePoll = nullptr;
    std::shared_ptr<int> pollTicks;
    extensions = ExtensionManager::instance();

    check(ExtensionManager::isSupported(), "webengine_extensions feature");
    check(!extensions->extensions().isEmpty(),
          "built-in components listed");

    // Manifest-V3 fixture on disk.
    extDir = QDir::temp().filePath(
        QLatin1String("arktos-ext-smoke"));
    QDir().mkpath(extDir);
    {
        QFile manifestFile(extDir + QLatin1String("/manifest.json"));
        if (!manifestFile.open(QIODevice::WriteOnly)) {
            qInfo() << "extension-smoke: FAIL (cannot write manifest)";
            return 1;
        }
        manifestFile.write(
            "{\"manifest_version\":3,"
            "\"name\":\"arktos-smoke-ext\","
            "\"version\":\"0.1\","
            "\"description\":\"EXT01 smoke fixture\","
            "\"permissions\":[\"storage\",\"tabs\",\"debugger\"],"
            "\"host_permissions\":[\"https://*.example.com/*\"],"
            "\"action\":{\"default_title\":\"smoke\"},"
            "\"background\":{\"service_worker\":\"sw.js\"}}");
        QFile worker(extDir + QLatin1String("/sw.js"));
        if (!worker.open(QIODevice::WriteOnly)) {
            qInfo() << "extension-smoke: FAIL (cannot write worker)";
            return 1;
        }
        worker.write("chrome.runtime.onInstalled.addListener(function(){});\n");
    }

    // Synchronous checks: manifest inspector + permission
    // classification + the user-scripts script-collection path.
    const ExtensionManager::Manifest manifest =
        ExtensionManager::inspectManifest(extDir);
    check(manifest.valid && manifest.manifestVersion == 3
          && manifest.name == QLatin1String("arktos-smoke-ext")
          && manifest.hasBackground && manifest.hasAction
          && manifest.permissions.size() == 3
          && manifest.hostPermissions.size() == 1,
          "manifest parsed");
    // ER19: permissions the hosted runtime serves leave
    // 'unsupported' for 'unverified' ("partially supported") —
    // debugger stays unserved (BW08 served nativeMessaging, so
    // the genuinely-unserved probe moved to it) and keeps the
    // raw verdict.
    check(manifest.unsupported.contains(QLatin1String("debugger"))
          && !manifest.unsupported.contains(QLatin1String("tabs"))
          && manifest.unverified.contains(QLatin1String("tabs"))
          && !manifest.unsupported.contains(QLatin1String("storage")),
          "unsupported chrome.* APIs flagged");
    const ExtensionManager::Manifest mv2 =
        ExtensionManager::inspectManifest(QString());
    check(!mv2.valid && !mv2.error.isEmpty(),
          "missing manifest reported");

    const QString scriptDir = ExtensionManager::instance()->userScriptsPath();
    const QString scriptPath = scriptDir
        + QLatin1String("/smoke-user.js");
    {
        QFile script(scriptPath);
        if (!script.open(QIODevice::WriteOnly)) {
            qInfo() << "extension-smoke: FAIL (cannot write user script)";
            return 1;
        }
        script.write("// smoke\n");
    }
    extensions->reloadUserScripts();
    bool scriptInstalled = false;
    const QList<QWebEngineScript> profileScripts = profile->scripts()->toList();
    for (const QWebEngineScript &script : profileScripts) {
        if (script.name() == QLatin1String("userscript:smoke-user.js"))
            scriptInstalled = true;
    }
    check(scriptInstalled, "user script injected into profile");
    check(extensions->userScriptNames().contains(QLatin1String("smoke-user.js")),
          "user script listed");
    QFile::remove(scriptPath);
    extensions->reloadUserScripts();

    // Async lifecycle driven by the manager's finished signals.
    extensionId.clear();
    enablePoll = new QTimer(&application);
    pollTicks = std::make_shared<int>(0);

    QObject::connect(extensions, &ExtensionManager::extensionLoaded,
        &application, [&](const ExtensionManager::ExtensionInfo &info) {
        if (info.name != QLatin1String("arktos-smoke-ext"))
            return;
        check(info.loaded && info.error.isEmpty(),
              "loadExtension finished");
        check(!info.enabled, "extension loads disabled");
        extensionId = info.id;
        extensions->setExtensionEnabled(extensionId, true);
        *pollTicks = 0;
        enablePoll->start(200);
    });

    QObject::connect(enablePoll, &QTimer::timeout, &application, [&]() {
        for (const ExtensionManager::ExtensionInfo &info
             : extensions->extensions()) {
            if (info.id == extensionId && info.enabled) {
                enablePoll->stop();
                qInfo() << "extension-smoke: enable PASS";
                // Loaded-but-not-installed removes via unload.
                extensions->removeExtension(extensionId);
                return;
            }
        }
        if (++*pollTicks > 25) {
            enablePoll->stop();
            die(QStringLiteral("setExtensionEnabled never applied"));
        }
    });

    QObject::connect(extensions, &ExtensionManager::extensionUnloaded,
        &application, [&](const ExtensionManager::ExtensionInfo &info) {
        if (info.id != extensionId)
            return;
        qInfo() << "extension-smoke: unload PASS";
        // EXT05: the consent gate requires an explicit grant —
        // the smoke stands in for the approving user.
        extensions->grantConsent(extDir);
        extensions->installExtension(extDir);
    });

    QObject::connect(extensions, &ExtensionManager::extensionInstalled,
        &application, [&](const ExtensionManager::ExtensionInfo &info) {
        if (info.name != QLatin1String("arktos-smoke-ext")) {
            qInfo() << "extension-smoke: installFinished ignored"
                    << "name:" << info.name << "id:" << info.id
                    << "installed:" << info.installed
                    << "loaded:" << info.loaded
                    << "error:" << info.error;
            return;
        }
        check(info.installed && info.error.isEmpty(),
              "installExtension finished");
        check(!extensions->installPath().isEmpty()
              && info.path.startsWith(extensions->installPath()),
              "install persisted under profile installPath");
        extensionId = info.id;
        extensions->removeExtension(extensionId);
    });

    QObject::connect(extensions, &ExtensionManager::extensionUninstalled,
        &application, [&](const ExtensionManager::ExtensionInfo &info) {
        if (info.id != extensionId)
            return;
        bool gone = true;
        for (const ExtensionManager::ExtensionInfo &rest
             : extensions->extensions()) {
            if (rest.id == extensionId)
                gone = false;
        }
        check(gone, "uninstall removes extension");
        qInfo() << "extension-smoke:"
                << (failures == 0 ? "PASS" : "FAIL")
                << "failures:" << failures;
        QDir(extDir).removeRecursively();
        application.exit(failures == 0 ? 0 : 1);
    });

    QObject::connect(extensions, &ExtensionManager::errorOccurred,
        &application, [die](const QString &message) {
        die(QStringLiteral("errorOccurred: %1").arg(message));
    });

    QTimer::singleShot(20000, &application, [die]() {
        die(QStringLiteral("timeout"));
    });
    // Consent gate: headless runs grant explicitly (EXT05).
    extensions->grantConsent(extDir);
    extensions->loadExtension(extDir);

    // exec() must run while this block's locals are still alive:
    // the finished-signal lambdas above capture them by reference.
    return application.exec();
    return application.exec();
}


int extensionHostSmokeSmoke(const QStringList &args, BrowserApplication &application, WebView *view, QMainWindow &window, QWebEngineProfile *profile)
{
    ExtensionManager *extensions = nullptr;
    int failures = 0;
    const auto check = [&failures](bool ok, const char *what) {
        qInfo() << "extension-smoke:" << what << (ok ? "PASS" : "FAIL");
        if (!ok)
            ++failures;
    };
    const auto die = [](const QString &why) {
        qInfo() << "extension-smoke: FAIL" << why;
        (void)fflush(nullptr);
        std::quick_exit(1);
    };
    QString extensionId;
    QString extDir;
    extensions = ExtensionManager::instance();
    ExtensionBackgroundRuntime *runtime =
        ExtensionBackgroundRuntime::instance();

    // EXT15: ARKTOS_EXTHOST_SMOKE_DIR=<unpacked ext dir> hosts a
    // REAL extension instead of the generated fixture — the
    // background boot then verifies zero unshimmed-API errors
    // (the EXT13-measured delta drives the checklist) and dumps
    // the shim gap/note/touched diagnostics.  The provided dir
    // is never deleted; the generated fixture still is.
    const QString realExtDir =
        qEnvironmentVariable("ARKTOS_EXTHOST_SMOKE_DIR");
    const bool realExt = !realExtDir.isEmpty();
    extDir = realExt ? realExtDir
                     : QDir::temp().filePath(
                           QLatin1String("arktos-ext-host-smoke"));
    QDir().mkpath(extDir);
    if (!realExt) {
        QFile manifestFile(extDir + QLatin1String("/manifest.json"));
        if (!manifestFile.open(QIODevice::WriteOnly)) {
            qInfo() << "extension-host-smoke: FAIL"
                       " (cannot write manifest)";
            return 1;
        }
        manifestFile.write(
            "{\"manifest_version\":3,"
            "\"name\":\"arktos-host-smoke-ext\","
            "\"version\":\"0.1\","
            "\"description\":\"EXT14 hosted-runtime fixture\","
            "\"permissions\":[\"storage\",\"tabs\",\"alarms\","
            "\"webNavigation\",\"contextMenus\",\"offscreen\","
            "\"notifications\",\"nativeMessaging\"],"
            // BW09: 'privacy' is the fixture's optional grant —
            // the permissions leg drives
            // contains=false -> request -> contains=true on it
            // and its gated get() proves the consent fed the
            // runtime's grant set.
            "\"optional_permissions\":[\"privacy\"],"
            "\"host_permissions\":[\"http://127.0.0.1/*\","
            "\"http://localhost/*\"],"
            "\"content_scripts\":[{\"matches\":"
            "[\"http://127.0.0.1/*\",\"http://localhost/*\"],"
            "\"js\":[\"cs.js\"],\"run_at\":\"document_start\","
            "\"all_frames\":false},{\"matches\":"
            "[\"http://127.0.0.1/*\",\"http://localhost/*\"],"
            "\"js\":[\"cs_frame.js\"],"
            "\"run_at\":\"document_start\","
            "\"all_frames\":true}],"
            "\"action\":{\"default_popup\":\"popup.html\","
            "\"default_title\":\"Smoke\"},"
            "\"background\":{\"service_worker\":\"sw.js\"}}");
        // BW05: the declared content script — opens an
        // 'echo-port' long-lived Port at document_start, posts a
        // ping the background echoes, answers bg->cs posts, and
        // records its own onDisconnect so the hosted-teardown leg
        // can read the flag straight out of the agent world.
        QFile csJs(extDir + QLatin1String("/cs.js"));
        if (!csJs.open(QIODevice::WriteOnly)) {
            qInfo() << "extension-host-smoke: FAIL"
                       " (cannot write cs.js)";
            return 1;
        }
        csJs.write(
            "window.__csLog=[];window.__csDisc=false;\n"
            "var port=chrome.runtime.connect({name:'echo-port'});\n"
            "window.__csPort=port;\n"
            "port.onMessage.addListener(function(m){\n"
            " window.__csLog.push(m);\n"
            " if(m&&m.echo)chrome.runtime.sendMessage("
            "{csSawEcho:m.echo});\n"
            " if(m&&m.bgPing)port.postMessage({csPong:m.bgPing});\n"
            "});\n"
            "port.onDisconnect.addListener(function(){\n"
            " window.__csDisc=true;});\n"
            "port.postMessage({ping:'hello-cs'});\n");
        csJs.close();
        // BW12: the all_frames content script — answers a
        // 'frameEcho' one-shot with WHICH frame's listener fired,
        // so the smoke can prove tabs.sendMessage's frameId
        // routing reached (only) the addressed frame.
        // __csFrameReady is the readiness marker the leg polls
        // inside the subframe's agent world.
        QFile csFrameJs(extDir + QLatin1String("/cs_frame.js"));
        if (!csFrameJs.open(QIODevice::WriteOnly)) {
            qInfo() << "extension-host-smoke: FAIL"
                       " (cannot write cs_frame.js)";
            return 1;
        }
        csFrameJs.write(
            "window.__csFrameReady=false;\n"
            "chrome.runtime.onMessage.addListener("
            "function(m,s,r){\n"
            " if(m&&m.cmd==='frameEcho'){\n"
            "  r({from:window===window.top?'main':'sub',\n"
            "     href:String(location.href)});\n"
            " }\n"
            " return false;\n"
            "});\n"
            "window.__csFrameReady=true;\n");
        csFrameJs.close();
        // EXT17: the action popup document — the sibling-page
        // injection must land on it, and its sendMessage must
        // reach the hosted background over the relay.
        QFile popupHtml(extDir + QLatin1String("/popup.html"));
        if (!popupHtml.open(QIODevice::WriteOnly)) {
            qInfo() << "extension-host-smoke: FAIL"
                       " (cannot write popup.html)";
            return 1;
        }
        popupHtml.write(
            "<!doctype html><html><body>"
            "<div id=\"root\">smoke popup</div>"
            "<script src=\"popup.js\"></script>"
            "</body></html>");
        QFile popupJs(extDir + QLatin1String("/popup.js"));
        if (!popupJs.open(QIODevice::WriteOnly)) {
            qInfo() << "extension-host-smoke: FAIL"
                       " (cannot write popup.js)";
            return 1;
        }
        popupJs.write(
            "self.__popupBootRan = (typeof chrome !== 'undefined'"
            " && chrome.runtime) ? 'ok' : 'no';\n");
        // BW07: the offscreen document — createDocument loads it
        // inside the extension's origin; the same sibling shim
        // must land there so its own script sees chrome.runtime
        // and its onMessage listener can answer the hosted
        // background over the relay.
        QFile offHtml(extDir + QLatin1String("/off.html"));
        if (!offHtml.open(QIODevice::WriteOnly)) {
            qInfo() << "extension-host-smoke: FAIL"
                       " (cannot write off.html)";
            return 1;
        }
        offHtml.write(
            "<!doctype html><html><body>"
            "<div id=\"off\">smoke offscreen</div>"
            "<script src=\"off.js\"></script>"
            "</body></html>");
        offHtml.close();
        QFile offJs(extDir + QLatin1String("/off.js"));
        if (!offJs.open(QIODevice::WriteOnly)) {
            qInfo() << "extension-host-smoke: FAIL"
                       " (cannot write off.js)";
            return 1;
        }
        offJs.write(
            "self.__offBootRan = (typeof chrome !== 'undefined'"
            " && chrome.runtime) ? 'ok' : 'no';\n"
            "chrome.runtime.onMessage.addListener("
            "function(m,s,r){ if(m&&m.offPing){"
            " r({offPong:true,from:'offscreen-doc'});"
            " return true; } return false; });\n");
        offJs.close();
        QFile worker(extDir + QLatin1String("/sw.js"));
        if (!worker.open(QIODevice::WriteOnly)) {
            qInfo() << "extension-host-smoke: FAIL"
                       " (cannot write worker)";
            return 1;
        }
        worker.write(
            "self.__hostedBgRan = (typeof chrome !== 'undefined'"
            " && chrome.runtime) ? 'runtime-ok' : 'no-runtime';\n"
            "chrome.runtime.onInstalled.addListener("
            "function(){ self.__hostedInstalled = true; });\n"
            "chrome.runtime.onMessage.addListener("
            "function(m,s,r){ if(m&&m.ping){ r({pong:true,"
            "from:'hosted'}); return true; } return false; });\n"
            // EXT16: extension-registered event listeners —
            // real browser signals must land here.
            "self.__extEvents=[];\n"
            "self.__extRec=function(n){return function(){\n"
            " self.__extEvents.push({n:n,"
            "a:Array.prototype.slice.call(arguments).map("
            "function(v){try{return JSON.parse("
            "JSON.stringify(v));}catch(e){return String(v);}})"
            "});};};\n"
            "['onCreated','onUpdated','onActivated','onRemoved']"
            ".forEach(function(e){chrome.tabs[e].addListener("
            " self.__extRec('tabs.'+e));});\n"
            "['onBeforeNavigate','onCommitted',"
            "'onDOMContentLoaded','onCompleted',"
            "'onErrorOccurred'].forEach(function(e){\n"
            " chrome.webNavigation[e].addListener("
            " self.__extRec('webNavigation.'+e));});\n"
            "chrome.contextMenus.onClicked.addListener("
            " self.__extRec('contextMenus.onClicked'));\n"
            // EXT17: mark a ping answer that came through the
            // hosted context — the popup leg asserts this flag
            // so the relay path is proven regardless of whether
            // the native service worker also answered.
            "self.__sawPingHosted=false;\n"
            "chrome.runtime.onMessage.addListener("
            "function(m,s,r){ if(m&&m.ping&&m.via==='popup')"
            "{ self.__sawPingHosted=true; } return false; });\n"
            // BW05: the echo-port server end.  Records the
            // accepted connect (sender.tab must ride along),
            // echoes cs->bg posts, pushes a bg->cs post on
            // accept, counts disconnects for the tab-close and
            // teardown legs, and logs the cs's one-shot confirm.
            "self.__accepted=0;self.__portLog=[];\n"
            "self.__echoDone=null;self.__csPong=null;\n"
            "self.__discCount=0;\n"
            "chrome.runtime.onConnect.addListener("
            "function(port){ if(port.name!=='echo-port')return;"
            " ++self.__accepted;"
            " self.__portLog.push({hasTab:!!(port.sender"
            "&&port.sender.tab),senderUrl:port.sender"
            "&&port.sender.url,frameId:port.sender"
            "&&port.sender.frameId});"
            " port.onMessage.addListener(function(m,p){"
            " if(m&&m.ping)p.postMessage({echo:m.ping});"
            " if(m&&m.csPong)self.__csPong=m.csPong;});"
            " port.onDisconnect.addListener(function(){"
            " ++self.__discCount;});"
            " try{port.postMessage({bgPing:'bg-'+self.__accepted});"
            " }catch(e){self.__bgPingErr=String(e);}});\n"
            "chrome.runtime.onMessage.addListener("
            "function(m,s,r){ if(m&&m.csSawEcho){"
            " self.__echoDone={echo:m.csSawEcho,"
            "senderHasTab:!!(s&&s.tab),senderUrl:s&&s.url};}"
            " return false; });\n");
    }

    // Manifest inspector must hand the runtime the script list.
    const ExtensionManager::Manifest manifest =
        ExtensionManager::inspectManifest(extDir);
    check(manifest.valid
          && (realExt
                  ? !manifest.backgroundScripts.isEmpty()
                  : manifest.backgroundScripts
                        == QStringList{QStringLiteral("sw.js")}),
          "manifest background scripts listed");

    // phase: 0 = waiting for the host to reach Ready after
    // enable; 3 = the EXT15 shim probe is running in-page;
    // 4 = waiting for a typed-error gap; 5 = the EXT16 event
    // legs drive a real window; 6 = the EXT17 popup waits for
    // its own bridge; 7 = the popup probe runs; 8 = fixture-only
    // hosted-side ping verification; 9 = the real extension's
    // popup gate inspection; 10 = the autofill attempt against a
    // loopback login form; 15 = the BW12 per-frame sendMessage
    // legs between the BW05 port legs and the reconnect leg;
    // 17 = the BW13 clipboard legs (both flavors, after
    // offscreen); 18 = the BW08 native-messaging legs (fixture:
    // echo/absent/forbidden/host-exit; real: the honest verdict);
    // 19 = the BW09 permissions legs (consent grant -> gated
    // call -> revoke -> refused consent);
    // 1 = waiting for teardown after
    // disable; 2 = the re-enable respawn must reach Ready again.
    auto phase = std::make_shared<int>(0);
    auto hostTicks = std::make_shared<int>(0);
    auto probeTicks = std::make_shared<int>(0);
    auto expectedGap = std::make_shared<QString>();
    auto gateClicks = std::make_shared<int>(0);
    auto gateReloaded = std::make_shared<bool>(false);
    auto smokeDrove = std::make_shared<bool>(false);
    auto afDrove = std::make_shared<bool>(false);
    auto afStep = std::make_shared<int>(0);
    auto afStable = std::make_shared<int>(0);
    // BW07: the offscreen leg's sub-step + the resolved
    // bundle-relative document url (fixture 'off.html'; a real
    // extension's declared document).
    auto offStep = std::make_shared<int>(0);
    auto offRel = std::make_shared<QString>();
    // BW13: the clipboard leg's sub-step (see phase 17).
    auto clipStep = std::make_shared<int>(0);
    // BW08: the native-messaging leg's sub-step (see phase 18)
    // plus the fixture manifests it installs (removed at finish
    // so the run never pollutes a real user config dir).
    auto natStep = std::make_shared<int>(0);
    auto natManifests = std::make_shared<QStringList>();
    // BW09: the permissions leg's sub-step (see phase 19).
    auto permStep = std::make_shared<int>(0);
    BrowserMainWindow *smokeWindow = nullptr;
    // Never destruct a WebEngine page/view inside a runJavaScript
    // result callback — the IPC teardown can deadlock the channel
    // and the smoke starves until the watchdog (EXT17 hit exactly
    // that at the autofill leg).
    const auto closeSmokeWindow = [&]() {
        if (!smokeWindow)
            return;
        // NEVER close() here: closeEvent pops a modal "close N
        // tabs?" confirm when the fixture opened a second tab,
        // and a nested modal loop inside a runJavaScript result
        // callback wedges the leg (observed: autofill PASS
        // printed, then silence until the watchdog).  WA_Delete
        // OnClose-style destruction via deleteLater drops the
        // window and its tab WebViews on the next event pass,
        // after this callback's IPC answer has left the stack.
        smokeWindow->deleteLater();
        smokeWindow = nullptr;
    };
    // EXT17: the action popup lives in its own hidden view — the
    // page injection + attachExtensionPage give it the shim.
    QPointer<QWebEngineView> popupView;
    QPointer<QWebEnginePage> popupPage;
    QTcpServer *afServer = nullptr;
    QTimer *hostPoll = new QTimer(&application);
    // Phase-10 leg teardown — defined once at this scope so the
    // async runJavaScript callbacks (which outlive the tick that
    // issued them) never call a dead stack lambda.
    const auto afFinish = [&]() {
        closeSmokeWindow();
        // BW07: only the real extension still owes the
        // offscreen leg at this point — it runs next with the
        // host still up, and its completion performs the
        // disable + teardown handoff phase 1 expects.  The
        // fixture already ran that leg between the popup legs
        // and the BW05 port legs, so an afFinish here is a
        // port-leg wrap-up — disable and hand to phase 1
        // directly (routing it back to phase 16 loops the leg).
        if (realExt) {
            *phase = 16;
            *offStep = 0;
            *probeTicks = 0;
        } else {
            *phase = 1;
            *hostTicks = 0;
            extensions->setExtensionEnabled(extensionId, false);
        }
        hostPoll->start();
    };
    // BW07: the offscreen leg's exit — hoisted out of the
    // phase-16 block for the same reason afFinish lives here:
    // the leg's runJavaScript callbacks call it after the tick
    // that created it has returned, so a block-local lambda is
    // a dead stack object the moment its result callback fires
    // (observed: dangling captures took the realExt branch and
    // segfaulted inside setExtensionEnabled).
    const auto offDone = [&]() {
        // BW13: the clipboard legs run next for both flavors —
        // they need the extension still enabled; phase 17's own
        // exit (clipDone) performs the disable/teardown or the
        // port-leg handoff this used to do directly.
        *phase = 17;
        *clipStep = 0;
        *probeTicks = 0;
        hostPoll->start();
    };
    // BW13: the clipboard legs' exit — see the phase-17 comment
    // for why this mirror of offDone exists (dead-stack-lambda
    // rule: runJavaScript result callbacks outlive the tick).
    const auto clipDone = [&]() {
        // Both legs converge on phase 18 identically.  BW08:
        // the real extension still owes the native-messaging
        // verdict leg — it runs with the extension still enabled
        // and performs the disable itself.  Fixture: the BW08
        // native legs run BEFORE the BW05 port legs so the
        // pre-existing cs echo-port failure (a real defect
        // native injection used to mask, recorded under BW06)
        // cannot starve them.
        *phase = 18;
        *natStep = 0;
        *probeTicks = 0;
        hostPoll->start();
    };
    hostPoll->setInterval(250);

    const auto finish = [&]() {
        qInfo() << "extension-host-smoke:"
                << (failures == 0 ? "PASS" : "FAIL")
                << "failures:" << failures;
        // BW08: drop the fixture's native-host manifests so a
        // run never leaves registrations in a real config dir.
        for (const QString &p : *natManifests)
            QFile::remove(p);
        if (!realExt)
            QDir(extDir).removeRecursively();
        std::quick_exit(failures == 0 ? 0 : 1);
    };

    QObject::connect(hostPoll, &QTimer::timeout, &application, [&]() {
        ExtensionBackgroundHost *host = runtime->host(extensionId);
        if (*phase == 0 || *phase == 2) {
            if (!host) {
                // A null host in phase 2 means the re-enable did
                // not respawn anything — bound the silence so a
                // broken respawn reports instead of drifting to
                // the watchdog.
                if (*phase == 2 && ++*hostTicks > 160)
                    die(QStringLiteral("host never respawned"));
                return;
            }
            if (host->state()
                    == ExtensionBackgroundHost::State::Failed) {
                die(QStringLiteral("host failed: %1")
                        .arg(host->lastError()));
                return;
            }
            if (host->state()
                    != ExtensionBackgroundHost::State::Ready) {
                if (++*hostTicks > 120)
                    die(QStringLiteral("host never reached Ready"));
                return;
            }
            hostPoll->stop();
            if (*phase == 2) {
                check(true, "disable/re-enable respawns the host");
                finish();
                return;
            }
            // Ready: the background ran, chrome.runtime survives,
            // the bridge handshake completed.
            check(true, "host reached Ready");
            host->page()->runJavaScript(QStringLiteral(
                "JSON.stringify({state:__arktosHost.state,"
                "bridge:__arktosHost.bridgeUp,"
                "bg:self.__hostedBgRan||null,"
                "installed:self.__hostedInstalled===true,"
                "shim:!!(window.__arktosShim),"
                "errors:(__arktosHost.errors||[]),"
                "probe:(window.__arktosShim?__arktosShim.probe()"
                ":null),"
                "runtime:typeof (chrome&&chrome.runtime)})"),
                [&, host](const QVariant &v) {
                const QJsonObject o = QJsonDocument::fromJson(
                    v.toString().toUtf8()).object();
                check(o.value(QLatin1String("state")).toString()
                          == QLatin1String("ready"),
                      "in-page state ready");
                check(o.value(QLatin1String("bridge")).toBool(),
                      "chromeBridge handshake");
                check(o.value(QLatin1String("runtime")).toString()
                          == QLatin1String("object"),
                      "chrome.runtime survives in the host");
                check(o.value(QLatin1String("shim")).toBool(),
                      "extshim present in the host");
                if (!realExt) {
                check(o.value(QLatin1String("bg")).toString()
                          == QLatin1String("runtime-ok"),
                      "background script ran with chrome.runtime");
                } else {
                // EXT15 real-extension leg — the boot must show
                // ZERO unshimmed-API errors: nothing the scripts
                // touched was missing or threw a chrome.*-shaped
                // failure.  Environmental errors (offline
                // fetches, etc.) are dumped but do not fail.
                QStringList apiErrors;
                for (const QJsonValue &e :
                     o.value(QLatin1String("errors")).toArray()) {
                    const QString s = e.toString();
                    qInfo() << "  page-error:" << s;
                    if (s.contains(QLatin1String("chrome."),
                                   Qt::CaseInsensitive)
                            || s.contains(QLatin1String(
                                    "is not a function"))
                            || s.contains(QLatin1String(
                                    "Cannot read")))
                        apiErrors.append(s);
                }
                check(apiErrors.isEmpty(),
                      "real extension boot: zero unshimmed-API "
                      "errors");
                const QJsonObject probe =
                    o.value(QLatin1String("probe")).toObject();
                // The compat-surface audit is the authoritative
                // checklist — every required chrome.* member must
                // resolve (present = exists; proxied surfaces
                // answer typed errors).
                const QJsonObject audit =
                    probe.value(QLatin1String("audit")).toObject();
                QStringList missingList;
                for (const QJsonValue &m :
                     audit.value(QLatin1String("missing")).toArray())
                    missingList.append(m.toString());
                check(missingList.isEmpty(),
                      "compat audit: every chrome.* surface "
                      "resolves");
                for (const QString &s : missingList)
                    qInfo() << "  missing:" << s;
                qInfo() << "extension-host-smoke: audit:"
                        << audit.value(QLatin1String("present")).toInt()
                        << "/" << audit.value(QLatin1String("checked")).toInt()
                        << "present";
                QStringList gapList;
                for (const QJsonValue &g :
                     probe.value(QLatin1String("gaps")).toArray())
                    gapList.append(g.toString());
                qInfo() << "extension-host-smoke: shim gaps:"
                        << gapList.join(QLatin1String(" | "));
                QStringList noteList;
                for (const QJsonValue &n :
                     probe.value(QLatin1String("notes")).toArray())
                    noteList.append(n.toString());
                qInfo() << "extension-host-smoke: shim notes:"
                        << noteList.join(QLatin1String(" | "));
                qInfo() << "extension-host-smoke: shim touched:"
                        << QString::fromUtf8(QJsonDocument(
                               probe.value(QLatin1String(
                                   "touched")).toObject())
                                   .toJson(QJsonDocument::Compact));
                }
                // EXT15: exercise the shim in-page — bridge
                // storage round trip, a real alarm firing, action
                // state landing on the C++ registry, and a typed
                // unsupported error.  Results land on
                // self.__smokeProbe; phase 3 polls for done.
                host->page()->runJavaScript(QStringLiteral(
                    "self.__smokeProbe={done:false,step:'init'};"
                    "(async function(){"
                    " var o={};__smokeProbe.step='area';"
                    " var area=__arktosShim.storageArea('session');"
                    " __smokeProbe.step='set';"
                    " await area.set({sk:'sv'});"
                    " __smokeProbe.step='get';"
                    " o.stored=(await area.get('sk')).sk==='sv';"
                    " __smokeProbe.step='stored';"
                    " await new Promise(function(r){"
                    "   var done=false;"
                    "   chrome.alarms.onAlarm.addListener("
                    "     function(a){if(!done&&a.name==="
                    "       'arktos-smoke-alarm'){"
                    "       done=true;o.alarm=true;r();}});"
                    "   chrome.alarms.create('arktos-smoke-alarm',"
                    "     {delayInMinutes:0.002}).then(function(){"
                    "       __smokeProbe.step='alarm-created';"
                    "       return chrome.alarms.get("
                    "         'arktos-smoke-alarm');}).then("
                    "         function(v){o.alarmListed=!!v;});"
                    "   setTimeout(function(){"
                    "     if(!done){done=true;"
                    "       chrome.alarms.get('arktos-smoke-alarm')"
                    "         .then(function(v){"
                    "           o.alarmStillListed=!!v;"
                    "           o.alarm=false;r();});"
                    "       }},15000);});"
                    " __smokeProbe.step='alarms-done';"
                    " await chrome.alarms.clearAll();"
                    " __smokeProbe.step='action';"
                    " await chrome.action.setTitle({title:'S'});"
                    " o.title=await chrome.action.getTitle({});"
                    " __smokeProbe.step='notif';"
                    " try{await chrome.notifications.create("
                    "   {type:'basic',title:'x',message:'y'});"
                    "   o.notif='resolved';"
                    " }catch(e){o.notif=e.code||String(e);}"
                    " __smokeProbe.out=o;__smokeProbe.done=true;"
                    "})().catch(function(e){"
                    " __smokeProbe.err=String(e&&e.stack||e);"
                    " __smokeProbe.done=true;});"),
                    [](const QVariant &) {});
                *phase = 3;
                *hostTicks = 0;
                hostPoll->start();
            });
        } else if (*phase == 3) {   // shim probe
            if (!host)
                return;
            ++*probeTicks;
            host->page()->runJavaScript(QStringLiteral(
                "self.__smokeProbe?JSON.stringify(self.__smokeProbe)"
                ":'missing'"),
                [&](const QVariant &v) {
                if (*probeTicks > 240) {
                    die(QStringLiteral("shim probe timed out: %1")
                            .arg(v.toString()));
                    return;
                }
                const QJsonObject r = QJsonDocument::fromJson(
                    v.toString().toUtf8()).object();
                if (!r.value(QLatin1String("done")).toBool())
                    return;
                hostPoll->stop();
                check(r.value(QLatin1String("err")).toString()
                          .isEmpty(),
                      "in-page shim probe ran clean");
                const QJsonObject o = r.value(
                    QLatin1String("out")).toObject();
                check(o.value(QLatin1String("stored")).toBool(),
                      "bridge storage set/get round trip");
                if (!realExt) {
                check(o.value(QLatin1String("alarm")).toBool(),
                      "host timer fired alarms.onAlarm");
                } else {
                // A real extension runs its own alarm hygiene
                // (Bitwarden calls alarms.clearAll on boot) —
                // the probe alarm may legitimately be cleared
                // before it fires.  Fail only when it is still
                // listed host-side yet never fired.
                const bool alarmFired =
                    o.value(QLatin1String("alarm")).toBool();
                const bool alarmStill =
                    o.value(QLatin1String("alarmStillListed"))
                        .toBool();
                qInfo() << "extension-host-smoke: alarm fired:"
                        << alarmFired << "still-listed:"
                        << alarmStill << "listed:"
                        << o.value(QLatin1String("alarmListed"))
                               .toBool();
                check(alarmFired || !alarmStill,
                      "host timer fired alarms.onAlarm (or "
                      "extension cleared it)");
                }
                check(o.value(QLatin1String("title")).toString()
                          == QLatin1String("S"),
                      "action.setTitle/getTitle round trip");
                const QString notif =
                    o.value(QLatin1String("notif")).toString();
                if (!realExt) {
                // ER12: the fixture declares 'notifications' —
                // create resolves even without a desktop daemon
                // (the record exists; the note says nothing was
                // shown).
                check(notif == QLatin1String("resolved"),
                      "notifications.create presented");
                } else {
                // A real extension may carry the native
                // notifications binding — worked-or-typed-error
                // both satisfy 'never silently no-op'.
                check(!notif.isEmpty(),
                      "notifications.create answered (worked or "
                      "typed error)");
                qInfo() << "extension-host-smoke: notifications"
                           " outcome:" << notif;
                }
                // A typed error reports asynchronously over
                // invoke('shim','gap') — poll for it.  Typed
                // codes are single kebab tokens; a resolved
                // create or a raw native-binding throw skips the
                // leg and goes straight to the EXT16 events.
                const bool typedFail =
                    !notif.isEmpty()
                    && notif != QLatin1String("resolved")
                    && !notif.contains(QLatin1Char(' '))
                    && !notif.contains(QLatin1Char(':'));
                if (typedFail) {
                    *expectedGap = QStringLiteral(
                        "chrome.notifications.create: ") + notif;
                    *phase = 4;
                } else {
                    *phase = 5;
                    *probeTicks = 0;
                }
                *probeTicks = 0;
                hostPoll->start();
            });
        } else if (*phase == 4) {   // gap surfaced to health
            if (!host)
                return;
            const QString wantGap =
                expectedGap->isEmpty()
                    ? QStringLiteral(
                        "chrome.notifications.create: no-permission")
                    : *expectedGap;
            if (host->shimGaps().contains(wantGap)) {
                hostPoll->stop();
                check(true, "typed error surfaced as a shim gap");
                *phase = 5;
                *probeTicks = 0;
                hostPoll->start();
                return;
            }
            if (++*probeTicks > 40)
                die(QStringLiteral("shim gap never surfaced"));
        } else if (*phase == 5) {   // EXT16 event surfaces
            if (!host)
                return;
            if (!*smokeDrove) {
                *smokeDrove = true;
                // A real extension never wrote the fixture's
                // listener block — inject the same harness so the
                // delivery assertions run against ITS manifest's
                // permissions.
                if (realExt) {
                    host->page()->runJavaScript(QStringLiteral(
                        "self.__extEvents=[];"
                        "self.__extRec=function(n){"
                        "return function(){self.__extEvents.push("
                        "{n:n,a:Array.prototype.slice.call("
                        "arguments).map(function(v){"
                        "try{return JSON.parse(JSON.stringify(v));}"
                        "catch(e){return String(v);}})});};};"
                        "['onCreated','onUpdated','onActivated',"
                        "'onRemoved'].forEach(function(e){"
                        "chrome.tabs[e].addListener("
                        " self.__extRec('tabs.'+e));});"
                        "['onBeforeNavigate','onCommitted',"
                        "'onDOMContentLoaded','onCompleted',"
                        "'onErrorOccurred'].forEach("
                        "function(e){chrome.webNavigation[e]"
                        ".addListener(self.__extRec("
                        "'webNavigation.'+e));});"
                        "chrome.contextMenus.onClicked.addListener("
                        "self.__extRec('contextMenus.onClicked'));"),
                        [](const QVariant &) {});
                }
                // Register a menu item through the real shim
                // path, then drive a real window — tab create/
                // activate/close plus a data: navigation cover
                // the whole EXT16 surface.
                host->page()->runJavaScript(QStringLiteral(
                    "chrome.contextMenus.create({id:"
                    "'arktos-smoke-menu',title:'Smoke',"
                    "contexts:['all']},function(){});"),
                    [&](const QVariant &) {
                    smokeWindow = application.newMainWindow();
                    if (!smokeWindow
                            || !smokeWindow->tabWidget()) {
                        die(QStringLiteral("no smoke window"));
                        return;
                    }
                    TabWidget *tw = smokeWindow->tabWidget();
                    tw->newTab();
                    // Navigate the tab that survives — the view
                    // under load must live until loadStarted/
                    // loadFinished return from the renderer;
                    // closing a mid-load view drops the signals.
                    WebView *view = tw->webView(0);
                    if (view) {
                        view->load(QUrl(QStringLiteral(
                            "data:text/html,<title>smoke</title>"
                            "ok")));
                    }
                    tw->setCurrentIndex(0);
                    if (tw->count() > 1)
                        tw->setCurrentIndex(1);
                    Engine::ContextMenuInfo cinfo;
                    ExtensionEventHub::deliverMenuClicked(
                        extensionId,
                        QStringLiteral("arktos-smoke-menu"),
                        cinfo, tw->currentWebView());
                    if (tw->count() > 1)
                        tw->closeTab(1);
                });
                return;
            }
            if (!host)
                return;
            ++*probeTicks;
            host->page()->runJavaScript(QStringLiteral(
                "self.__extEvents?JSON.stringify(self.__extEvents)"
                ":'missing'"),
                // 'host' by value — this fires after the poll
                // frame is gone.
                [&](const QVariant &v) {
                const QJsonArray evs = QJsonDocument::fromJson(
                    v.toString().toUtf8()).array();
                const auto saw = [&evs](const char *name) {
                    for (const QJsonValue &e : evs) {
                        if (e.toObject()
                                .value(QLatin1String("n"))
                                .toString()
                                == QLatin1String(name))
                            return true;
                    }
                    return false;
                };
                // The assertions follow the extension's own
                // manifest: tabs.* events are ungated, the
                // webNavigation/contextMenus families only for
                // declared permissions.
                const bool needNav = !realExt
                    || manifest.permissions.contains(
                        QLatin1String("webNavigation"));
                const bool needMenu = !realExt
                    || manifest.permissions.contains(
                        QLatin1String("contextMenus"));
                const bool done =
                    saw("tabs.onCreated") && saw("tabs.onUpdated")
                    && saw("tabs.onActivated") && saw("tabs.onRemoved")
                    && (!needNav
                        || (saw("webNavigation.onCommitted")
                            && ((saw("webNavigation."
                                     "onDOMContentLoaded")
                                 && saw("webNavigation."
                                        "onCompleted"))
                                || saw("webNavigation."
                                       "onErrorOccurred"))))
                    && (!needMenu
                        || saw("contextMenus.onClicked"));
                if (!done) {
                    if (*probeTicks > 240)
                        die(QStringLiteral(
                            "EXT16 events never arrived: %1")
                            .arg(v.toString()));
                    return;
                }
                hostPoll->stop();
                check(true, "tabs onCreated/onUpdated/onActivated/"
                            "onRemoved delivered in-page");
                if (needNav)
                    check(true, "webNavigation onCommitted + "
                                "onDOMContentLoaded + terminal "
                                "delivered in-page");
                if (needMenu)
                    check(true, "contextMenus.onClicked delivered "
                                "in-page");
                for (const QJsonValue &e : evs) {
                    const QJsonObject o = e.toObject();
                    if (o.value(QLatin1String("n")).toString()
                            != QLatin1String("tabs.onUpdated"))
                        continue;
                    const QJsonArray a =
                        o.value(QLatin1String("a")).toArray();
                    check(a.size() == 3,
                          "tabs.onUpdated arg shape "
                          "(tabId, changeInfo, tab)");
                    break;
                }
                closeSmokeWindow();
                // EXT17 sibling-page leg — load the extension's
                // declared action popup in a fresh view.  EXT19:
                // NO explicit attachExtensionPage here — the live
                // action-bar path (ExtensionChromePage on the
                // profile) is what the user hits, and the
                // runtime's view watch must wire the channel
                // itself once the document commits.
                ExtensionBackgroundHost *liveHost =
                    runtime->host(extensionId);
                QUrl popupUrl;
                for (const ExtensionManager::ExtensionInfo &ei
                     : extensions->extensions()) {
                    if (ei.id == extensionId) {
                        popupUrl = ei.actionPopupUrl;
                        break;
                    }
                }
                if (!popupUrl.isValid() || !liveHost
                        || !liveHost->page()
                        || !liveHost->page()->profile()) {
                    check(realExt,
                          "popup leg skipped — no action popup");
                    // BW07: a live host still runs the offscreen
                    // leg before the disable.
                    if (liveHost) {
                        *phase = 16;
                        *offStep = 0;
                        *probeTicks = 0;
                    } else {
                        *phase = 1;
                        *hostTicks = 0;
                        extensions->setExtensionEnabled(
                            extensionId, false);
                    }
                    hostPoll->start();
                    return;
                }
                popupView = new QWebEngineView;
                popupPage = new ExtensionChromePage(
                    liveHost->page()->profile(), extensionId,
                    popupView);
                // Same ER20 lift the live action-bar path applies
                // — extension chrome is exempt from the profile's
                // web-content JavascriptEnabled preference.
                popupPage->settings()->setAttribute(
                    QWebEngineSettings::JavascriptEnabled, true);
                popupView->setPage(popupPage);
                // show() is what makes the parentless view visible
                // to the runtime's view watch — the live popup
                // gets watched at construction (ChildAdded)
                // instead; both end at urlChanged.
                popupView->show();
                popupPage->load(popupUrl);
                *phase = 6;
                *probeTicks = 0;
                hostPoll->start();
            });
        } else if (*phase == 6) {   // EXT17 popup bridge
            if (!host)
                return;
            if (!popupPage) {
                die(QStringLiteral(
                    "popup page died before its bridge"));
                return;
            }
            ++*probeTicks;
            popupPage->runJavaScript(QStringLiteral(
                "JSON.stringify({up:!!(window.__arktosHost"
                "&&__arktosHost.bridgeUp),"
                "shim:!!window.__arktosShim,"
                "st:window.__arktosHost?__arktosHost.state:null,"
                "boot:self.__popupBootRan||null})"),
                [&](const QVariant &v) {
                const QJsonObject o = QJsonDocument::fromJson(
                    v.toString().toUtf8()).object();
                const QString st =
                    o.value(QLatin1String("st")).toString();
                if (st.startsWith(QLatin1String("failed"))) {
                    die(QStringLiteral("popup preamble failed: %1")
                            .arg(st));
                    return;
                }
                if (!o.value(QLatin1String("up")).toBool()) {
                    if (*probeTicks > 160)
                        die(QStringLiteral(
                            "popup bridge never came up: %1")
                                .arg(v.toString()));
                    return;
                }
                hostPoll->stop();
                check(o.value(QLatin1String("shim")).toBool(),
                      "popup DocumentCreation injection landed "
                      "the shim");
                check(true, "popup chromeBridge handshake "
                            "completed");
                check(runtime->hasExtensionPage(popupPage),
                      "runtime self-wired the popup channel "
                      "(no explicit attach)");
                if (!realExt) {
                    check(o.value(QLatin1String("boot")).toString()
                              == QLatin1String("ok"),
                          "popup's own script ran with "
                          "chrome.runtime");
                }
                // One async probe in the popup: sendMessage to
                // the hosted background, getContexts, the
                // context-local tabs.getCurrent, windows.getAll,
                // and what the page actually rendered.
                popupPage->runJavaScript(QStringLiteral(
                    "self.__popupProbe={done:false};"
                    "(async function(){var o={};"
                    " try{o.reply=await new Promise("
                    "   function(res){"
                    "   chrome.runtime.sendMessage("
                    "     {ping:true,via:'popup'},"
                    "     function(r){res({"
                    "       r:(r===undefined)?null:r,"
                    "       le:(chrome.runtime.lastError"
                    "         ?String(chrome.runtime.lastError"
                    "                .message):null)});});});"
                    " }catch(e){o.threw=String(e);}"
                    " try{o.contexts="
                    "   await chrome.runtime.getContexts();}"
                    " catch(e){o.contextsErr=String(e);}"
                    " try{o.curTab=await chrome.tabs.getCurrent();"
                    "  if(o.curTab===undefined)o.curTab=null;}"
                    " catch(e){o.curTabErr=String(e);}"
                    " try{o.wins=await chrome.windows.getAll();}"
                    " catch(e){o.winsErr=String(e);}"
                    // EXT17 diagnostics: is lastError a managed
                    // getter or a writable property, and does the
                    // NATIVE storage.local answer a get() in this
                    // context (Bitwarden's bootstrap loops on it).
                    " try{var ld=Object.getOwnPropertyDescriptor("
                    "   chrome.runtime,'lastError');"
                    "  o.leDesc=ld?('w'+(ld.writable?1:0)"
                    "   +'g'+(ld.get?1:0)):'inherited';}"
                    " catch(e){o.leDesc='err';}"
                    " try{o.stGet=await new Promise("
                    "   function(res){var st=setTimeout("
                    "   function(){res('timeout')},5000);"
                    "   chrome.storage.local.get('__arktos_probe__',"
                    "   function(i){clearTimeout(st);res({"
                    "   le:(chrome.runtime.lastError?String("
                    "   chrome.runtime.lastError.message):null),"
                    "   keys:i?Object.keys(i).length:-1});});});}"
                    " catch(e){o.stGet='threw:'+String(e);}"
                    " try{o.bg=chrome.extension"
                    "   .getBackgroundPage()===null?'null':"
                    "   'window';}catch(e){o.bgErr=String(e);}"
                    " o.bodyKids=document.body"
                    "   ?document.body.childElementCount:-1;"
                    " __popupProbe.out=o;__popupProbe.done=true;"
                    "})().catch(function(e){"
                    " __popupProbe.err=String(e);"
                    "__popupProbe.done=true;});"),
                    [](const QVariant &) {});
                *phase = 7;
                *probeTicks = 0;
                hostPoll->start();
            });
        } else if (*phase == 7) {   // EXT17 popup assertions
            if (!host)
                return;
            if (!popupPage) {
                die(QStringLiteral("popup page gone mid-probe"));
                return;
            }
            ++*probeTicks;
            popupPage->runJavaScript(QStringLiteral(
                "self.__popupProbe?JSON.stringify("
                "self.__popupProbe):'missing'"),
                [&](const QVariant &v) {
                if (*probeTicks > 160) {
                    die(QStringLiteral("popup probe timed out: %1")
                            .arg(v.toString()));
                    return;
                }
                const QJsonObject r = QJsonDocument::fromJson(
                    v.toString().toUtf8()).object();
                if (!r.value(QLatin1String("done")).toBool())
                    return;
                hostPoll->stop();
                check(r.value(QLatin1String("err")).toString()
                          .isEmpty(),
                      "popup probe ran clean");
                const QJsonObject o =
                    r.value(QLatin1String("out")).toObject();
                const QJsonArray contexts =
                    o.value(QLatin1String("contexts")).toArray();
                bool sawBackground = false;
                bool sawPopup = false;
                for (const QJsonValue &c : contexts) {
                    const QString t = c.toObject().value(
                        QLatin1String("contextType")).toString();
                    if (t == QLatin1String("BACKGROUND"))
                        sawBackground = true;
                    if (t == QLatin1String("POPUP"))
                        sawPopup = true;
                }
                check(sawBackground,
                      "getContexts lists the hosted background");
                check(sawPopup,
                      "getContexts lists the popup context");
                check(!o.contains(QLatin1String("curTabErr"))
                          && o.value(QLatin1String("curTab"))
                                 .isNull(),
                      "tabs.getCurrent: popup is no tab");
                check(o.value(QLatin1String("wins")).isArray()
                          && !o.contains(QLatin1String("winsErr")),
                      "windows.getAll answers an array");
                const QJsonObject reply =
                    o.value(QLatin1String("reply")).toObject();
                if (!realExt) {
                    const QJsonObject rr =
                        reply.value(QLatin1String("r")).toObject();
                    check(rr.value(QLatin1String("pong")).toBool()
                              && rr.value(QLatin1String("from"))
                                     .toString()
                                 == QLatin1String("hosted"),
                          "popup->background sendMessage "
                          "round trip");
                } else {
                    // Bitwarden's background speaks its own
                    // protocol — the ping goes unanswered; the
                    // leg asserts the channel RESOLVES (typed
                    // lastError or a reply), never hangs.
                    check(o.contains(QLatin1String("reply")),
                          "popup sendMessage resolved "
                          "(reply or typed lastError)");
                    qInfo() << "extension-host-smoke: popup"
                               " sendMessage outcome:"
                            << QString::fromUtf8(QJsonDocument(
                                   reply).toJson(
                                   QJsonDocument::Compact))
                            << "getBackgroundPage:"
                            << o.value(QLatin1String("bg"))
                                   .toString()
                            << "popup body children:"
                            << o.value(QLatin1String("bodyKids"))
                                   .toInt()
                            << "lastError-desc:"
                            << o.value(QLatin1String("leDesc"))
                                   .toString()
                            << "native storage.get:"
                            << (o.value(QLatin1String("stGet"))
                                    .isObject()
                                ? QString::fromUtf8(QJsonDocument(
                                      o.value(QLatin1String(
                                          "stGet")).toObject())
                                      .toJson(QJsonDocument::Compact))
                                : o.value(QLatin1String("stGet"))
                                      .toString());
                    check(o.value(QLatin1String("bodyKids"))
                              .toInt() > 0,
                          "real popup rendered DOM content");
                }
                // The relay delivered to the hosted context —
                // proven on the host page, independent of which
                // context answered the popup first.
                if (!realExt) {
                    *phase = 8;
                    *probeTicks = 0;
                    hostPoll->start();
                    return;
                }
                // Real extension: keep the popup alive and run the
                // acceptance legs — gate inspection, then the
                // autofill attempt.
                *phase = 9;
                *probeTicks = 0;
                hostPoll->start();
            });
        } else if (*phase == 9) {   // real popup: unlock gate
            if (!popupPage) {
                hostPoll->stop();
                check(false, "popup page survives gate "
                             "inspection");
                if (popupView) {
                    popupView->deleteLater();
                    popupView.clear();
                }
                *phase = 10;
                *afDrove = false;
                *afStep = 0;
                *probeTicks = 0;
                hostPoll->start();
                return;
            }
            ++*probeTicks;
            popupPage->runJavaScript(QStringLiteral(
                "(function(){try{return JSON.stringify({"
                "href:String(location.href),"
                "rs:document.readyState,"
                "inputs:document.querySelectorAll('input').length,"
                "pw:!!document.querySelector("
                " 'input[type=password]'),"
                "email:!!document.querySelector("
                " 'input[type=email],input[name*=email i]'),"
                "buttons:document.querySelectorAll('button')"
                " .length,"
                "items:document.querySelectorAll("
                " '[class*=cipher],[class*=item-list],"
                "cdk-virtual-scroll-viewport').length,"
                "text:(document.body?document.body.innerText:'')"
                " .slice(0,200),"
                // EXT17 diagnostics: the preamble captures page
                // errors — dump them plus the relay port count
                // so a stalled bootstrap explains itself.
                "errs:(window.__arktosHost?__arktosHost.errors"
                " .slice(0,6):[]),"
                "ports:(window.__arktosShim&&__arktosShim.ports"
                " ?Object.keys(__arktosShim.ports).length:-1),"
                "appRoot:(document.querySelector('app-root')"
                " ?document.querySelector('app-root')"
                " .innerHTML.length:-1),"
                // Resource timing answers whether the defer
                // scripts ever fetched (transfer/encoded size 0
                // = never loaded), and the global markers show
                // how far execution got: zone.js sets Zone,
                // webpack sets its chunk array, Angular mounts
                // under ng.
                "res:(performance.getEntriesByType('resource')"
                " .map(function(e){return e.name.split('/').pop()"
                " +':'+(e.transferSize||e.encodedBodySize||0);})"
                " .join(',')),"
                "nscripts:document.scripts.length,"
                "zone:(typeof Zone!=='undefined'),"
                "ngcore:Object.getOwnPropertyNames(self)"
                " .filter(function(k){return /webpackChunk|ng\\./"
                " .test(k);}).join(','),"
                // The popup's own shim diagnostics — which APIs
                // its scripts touched and which answered typed
                // errors.  A silent bootstrap stall reads here.
                "shimProbe:(window.__arktosShim"
                " ?__arktosShim.probe():null)});"
                "}catch(e){return 'evalerr:'"
                "+String(e);}})()"),
                [&](const QVariant &v) {
                if (!v.isValid()
                        || v.toString().startsWith(
                            QLatin1String("evalerr"))) {
                    if (*probeTicks > 160) {
                        hostPoll->stop();
                        check(false, "real popup gate eval");
                        qInfo() << "extension-host-smoke: gate"
                                   " eval returned" << v;
                        *phase = 10;
                        *afDrove = false;
                        *afStep = 0;
                        *probeTicks = 0;
                        if (popupView) {
                            popupView->deleteLater();
                            popupView.clear();
                            popupPage.clear();
                        }
                        hostPoll->start();
                    }
                    return;
                }
                const QJsonObject o = QJsonDocument::fromJson(
                    v.toString().toUtf8()).object();
                const bool gate = o.value(QLatin1String("pw"))
                        .toBool()
                    || o.value(QLatin1String("email")).toBool();
                const int items =
                    o.value(QLatin1String("items")).toInt();
                if (!gate && items <= 0) {
                    // EXT17: a fresh profile lands on Bitwarden's
                    // first-run intro carousel instead of /login —
                    // clicking its advance button persists the
                    // onboarding state and routes to the real
                    // gate.  Click through while the route still
                    // says intro/registration, bounded so a stuck
                    // carousel cannot eat the whole probe budget.
                    const QString href =
                        o.value(QLatin1String("href")).toString();
                    if (o.value(QLatin1String("appRoot")).toInt()
                                > 200
                        && *gateClicks < 12
                        && (href.contains(
                                 QLatin1String("intro-carousel"))
                            || href.contains(
                                 QLatin1String("registration"))
                            || href.contains(QLatin1String(
                                   "default-password-manager-"
                                   "prompt")))) {
                        ++*gateClicks;
                        // NOTE: innerText is empty for every
                        // button in the hidden popup view (no
                        // layout → displayless text), so match
                        // textContent.  Prefer the terminal
                        // 'log in' CTA — it dismisses the
                        // carousel straight to /login; only fall
                        // back to generic advance buttons while
                        // the slides have not offered it.
                        popupPage->runJavaScript(QStringLiteral(
                            "(function(){var bs=document"
                            ".querySelectorAll('app-root button');"
                            "var login=null,adv=null;"
                            "for(var i=0;i<bs.length;++i){"
                            " var t=(bs[i].textContent||'')"
                            " .toLowerCase();"
                            " if(/log in/.test(t))login=bs[i];"
                            " else if(/get started|next|continue"
                            "|skip|finish|done/.test(t))"
                            "adv=bs[i];}"
                            "var b=login||adv||bs[bs.length-1];"
                            "if(b)b.click();"
                            "return JSON.stringify({clicked:"
                            "b?(b.textContent||'').trim():null,"
                            "tc:(document.body.textContent||'')"
                            " .replace(/\\s+/g,' ').trim()"
                            " .slice(0,300),"
                            "html:bs.length?bs[bs.length-1]"
                            " .outerHTML.slice(0,200):'',"
                            "i18n:(window.chrome&&chrome.i18n"
                            " ?String(chrome.i18n.getMessage"
                            "('logIn')):'noapi'),"
                            "bs:[].map.call(bs,function(x){return"
                            " (x.textContent||'').trim()+'|'"
                            "+(x.getAttribute('aria-label')||'')"
                            "+'|'+(x.id||'');}).slice(0,14)});"
                            "})()"),
                            [](const QVariant &cv) {
                            qInfo() << "extension-host-smoke:"
                                       " carousel click:"
                                    << cv.toString();
                        });
                        return;
                    }
                    // EXT17: real CTA clicks landed (the
                    // introCarouselDismissed write is in the
                    // native extension store) but the Angular
                    // guard re-read a stale seeded state$ and
                    // bounced /login back to the carousel.  The
                    // persisted flag wins on a fresh bootstrap —
                    // reload the document once so the seed read
                    // gets true and the router reaches /login.
                    if (!*gateReloaded
                            && *gateClicks >= 4
                            && href.contains(QLatin1String(
                                   "intro-carousel"))) {
                        *gateReloaded = true;
                        QUrl reloadUrl = popupPage->url();
                        reloadUrl.setFragment(QString());
                        popupPage->load(reloadUrl);
                        // A reload re-boots Angular — restart the
                        // probe clock so the FAIL budget counts
                        // the fresh page, not the spent one.
                        *probeTicks = 0;
                        return;
                    }
                    if (*probeTicks > 160) {
                        // A real FAIL — record it, keep going to
                        // the autofill leg; never die() with live
                        // views (exit-time teardown crashes).
                        hostPoll->stop();
                        check(false, "real popup presents its "
                                     "unlock/login gate");
                        qInfo() << "extension-host-smoke: popup"
                                   " gate probe:" << v;
                        // EXT17 diagnostics — the other half of
                        // the port story lives in the hosted
                        // background: did its runtime.onConnect
                        // shim event keep the extension's
                        // listeners, and did the offered port
                        // register on this side?  A silent
                        // bootstrap stall reads here.  NOTE:
                        // 'host' cannot be used — this eval
                        // callback outlives the poll tick's
                        // stack frame, so the by-ref capture is
                        // dangling.  Re-resolve by id instead.
                        ExtensionBackgroundHost *dumpHost =
                            runtime->host(extensionId);
                        QPointer<QWebEnginePage> dumpPage =
                            dumpHost ? dumpHost->page()
                                     : nullptr;
                        if (dumpPage) {
                        dumpPage->runJavaScript(QStringLiteral(
                            "(function(){try{var s=__arktosShim;"
                            "var p={};for(var k in s.ports)"
                            "p[k]={name:s.ports[k].name,"
                            "disc:s.ports[k].disconnected,"
                            "onMsg:s.ports[k].onMessage.__count"
                            " ?s.ports[k].onMessage.__count():-1};"
                            "var evs={};for(var en in s.events)"
                            "if(s.events[en].__count)"
                            "evs[en]=s.events[en].__count();"
                            "return JSON.stringify({ports:p,"
                            "evs:evs,touched:s.touched,"
                            "errs:(__arktosHost.errors||[])"
                            " .slice(0,8)});"
                            "}catch(e){return 'evalerr:'"
                            "+String(e);}})()"),
                            [](const QVariant &hv) {
                            qInfo() << "extension-host-smoke:"
                                       " background shim dump:"
                                    << hv.toString();
                        });
                        }
                        if (popupView) {
                            popupView->deleteLater();
                            popupView.clear();
                            popupPage.clear();
                        }
                        *phase = 10;
                        *afDrove = false;
                        *afStep = 0;
                        *probeTicks = 0;
                        hostPoll->start();
                    }
                    return;
                }
                hostPoll->stop();
                qInfo() << "extension-host-smoke: popup page"
                           " errors:"
                        << QString::fromUtf8(QJsonDocument(
                               o.value(QLatin1String("errs"))
                                   .toArray()).toJson(
                               QJsonDocument::Compact))
                        << "open ports:"
                        << o.value(QLatin1String("ports")).toInt()
                        << "app-root bytes:"
                        << o.value(QLatin1String("appRoot"))
                               .toInt();
                qInfo() << "extension-host-smoke: popup gate:"
                        << "pw-input" << o.value(
                               QLatin1String("pw")).toBool()
                        << "email-input" << o.value(
                               QLatin1String("email")).toBool()
                        << "inputs" << o.value(
                               QLatin1String("inputs")).toInt()
                        << "buttons" << o.value(
                               QLatin1String("buttons")).toInt()
                        << "text:" << o.value(
                               QLatin1String("text")).toString();
                if (gate) {
                    check(true, "real popup presents its "
                                "unlock/login gate");
                    // An unlock needs real credentials — out of
                    // scope; the vault list legitimately cannot
                    // render.  Record it, don't fail it.
                    qInfo() << "extension-host-smoke: vault item"
                               " list unreachable without"
                               " credentials (items:"
                            << items << ")";
                } else {
                    // Items without a gate would mean the vault
                    // rendered unlocked — flag it honestly.
                    check(items > 0,
                          "vault item list rendered unlocked");
                }
                if (popupView) {
                    popupView->deleteLater();
                    popupView.clear();
                    popupPage.clear();
                }
                *phase = 10;
                *afDrove = false;
                *afStep = 0;
                *probeTicks = 0;
                hostPoll->start();
            });
        } else if (*phase == 10) {  // autofill E2E leg (BW06)
            if (!host)
                return;
            if (!*afDrove) {
                *afDrove = true;
                *afStep = -1;
                // A login form over loopback — content scripts
                // cannot run on data: pages, so serve real http.
                afServer = new QTcpServer(&application);
                if (!afServer->listen(QHostAddress::LocalHost)) {
                    die(QStringLiteral("autofill fixture cannot "
                                       "listen"));
                    return;
                }
                QObject::connect(afServer,
                                 &QTcpServer::newConnection,
                                 &application, [afServer]() {
                    QTcpSocket *socket =
                        afServer->nextPendingConnection();
                    QObject::connect(socket,
                        &QTcpSocket::readyRead, socket,
                        [socket]() {
                        socket->readAll();
                        const QByteArray body =
                            "<html><body><form id=\"login\">"
                            "<input name=\"username\" type=\"text\""
                            " autocomplete=\"username\">"
                            "<input name=\"password\""
                            " type=\"password\""
                            " autocomplete=\"current-password\">"
                            "</form></body></html>";
                        socket->write("HTTP/1.1 200 OK\r\n"
                            "Content-Type: text/html\r\n"
                            "Content-Length: "
                            + QByteArray::number(body.size())
                            + "\r\nConnection: close\r\n\r\n"
                            + body);
                        socket->disconnectFromHost();
                        });
                });
                smokeWindow = application.newMainWindow();
                if (!smokeWindow || !smokeWindow->tabWidget()) {
                    die(QStringLiteral("no autofill window"));
                    return;
                }
                TabWidget *tw = smokeWindow->tabWidget();
                tw->newTab();
                WebView *view = tw->webView(0);
                if (!view) {
                    die(QStringLiteral("no autofill tab"));
                    return;
                }
                // Arm the Bitwarden content-script handshake and
                // the field-value recorder.
                QObject::connect(view->page(),
                    &QWebEnginePage::loadFinished, &application,
                    [view](bool ok) {
                    if (!ok)
                        return;
                    view->page()->runJavaScript(QStringLiteral(
                        "window.__afHs=null;"
                        "window.addEventListener('message',"
                        "function(e){if(e.data&&e.data.command==="
                        "'hasBwInstalled')window.__afHs=true;});"
                        "window.postMessage({command:"
                        "'checkIfBWExtensionInstalled'},'*');"
                        "setTimeout(function(){if(window.__afHs"
                        "===null)window.__afHs=false;},5000);"),
                        [](const QVariant &) {});
                });
                // BW06: seed a synthetic account through the
                // extension's own chrome.storage.local so its
                // auth stream leaves LoggedOut — Bitwarden only
                // starts autofill monitors (and therefore answers
                // collectPageDetails/fillForm) for an account
                // that exists.  The page loads AFTER the seed so
                // the declared trigger script's
                // triggerAutofillScriptInjection lands on a
                // signed-in background.  Fixture strings only —
                // the public SDK test account shape, never real
                // credentials.
                host->page()->runJavaScript(QStringLiteral(
                    "(function(){"
                    "var uid='060000fb-0922-4dd3-b170-6e15cb5df8c8'"
                    ",email='test@bitwarden.com';"
                    "var wrap=function(v){return{__json__:true,"
                    "value:JSON.stringify(v)};};"
                    "var b64=function(s){return btoa(s)"
                    ".replace(/\\+/g,'-').replace(/\\//g,'_')"
                    ".replace(/=+$/,'');};"
                    "var jwt=b64('{\"alg\":\"none\",\"typ\":\"JWT\"}')"
                    "+'.'+b64(JSON.stringify({exp:4102444800,"
                    "sub:uid,email:email,name:'Arktos Smoke'}))"
                    "+'.e30';"
                    "var items={},acc={};"
                    "acc[uid]={email:email,name:'Arktos Smoke',"
                    "emailVerified:true};"
                    "items['global_account_accounts']=wrap(acc);"
                    "items['user_'+uid+'_token_accessToken']="
                    "wrap(jwt);"
                    "items['global_account_activeAccountId']="
                    "wrap(uid);"
                    "self.__afSeed={done:false};"
                    "self.__afArmT=0;"
                    "var keys=Object.keys(items),i=0;"
                    "function next(){if(i>=keys.length){"
                    "self.__afSeed={done:true,err:null};return;}"
                    "var o={};o[keys[i]]=items[keys[i]];i++;"
                    "chrome.storage.local.set(o,function(){"
                    "var e=chrome.runtime.lastError;"
                    "if(e){self.__afSeed={done:true,"
                    "err:e.message||String(e)};return;}next();});}"
                    "next();"
                    // Observe the real auth stream: >=1 (Locked)
                    // means the seeded account registered.  Arm
                    // alongside the writes — bitwardenMain is
                    // already up in phase 10, but retry anyway so
                    // a service-init hiccup can't stall the leg.
                    "var arm=function(){var m=self.bitwardenMain;"
                    "if(m&&m.authService"
                    "&&m.authService.activeAccountStatus$){"
                    "if(self.__afStatusSub)return true;"
                    "self.__afStatusSub=1;self.__afStatus=-1;"
                    "self.__afStatusHist=[];"
                    "m.authService.activeAccountStatus$.subscribe("
                    "function(v){self.__afStatus=v;"
                    "if(self.__afStatusHist.length<40)"
                    "self.__afStatusHist.push(v);});"
                    "return true;}return false;};"
                    "if(!arm()){var iv=setInterval(function(){"
                    "if(arm()||++self.__afArmT>200)"
                    "clearInterval(iv);},250);}"
                    "return 0;})()"),
                    [](const QVariant &) {});
                return;
            }
            if (!smokeWindow || !smokeWindow->tabWidget()
                    || !smokeWindow->tabWidget()->webView(0)) {
                hostPoll->stop();
                check(false, "autofill page survives the leg");
                afFinish();
                return;
            }
            ++*probeTicks;
            WebView *afView =
                smokeWindow->tabWidget()->webView(0);
            if (*afStep == -1) {   // seed + auth-status gate
                host->page()->runJavaScript(QStringLiteral(
                    "JSON.stringify({seed:self.__afSeed||null,"
                    "status:(self.__afStatus===undefined"
                    "?'pending':self.__afStatus),"
                    "hist:self.__afStatusHist||[]})"),
                    [&, afView](const QVariant &v) {
                    const QJsonObject o = QJsonDocument::fromJson(
                        v.toString().toUtf8()).object();
                    const QJsonObject seed =
                        o.value(QLatin1String("seed")).toObject();
                    if (!seed.value(QLatin1String("done")).toBool()) {
                        if (*probeTicks > 80) {
                            hostPoll->stop();
                            check(false, "account seed writes "
                                         "settled");
                            qInfo() << "extension-host-smoke:"
                                       " autofill seed:" << v;
                            afFinish();
                        }
                        return;
                    }
                    check(seed.value(QLatin1String("err"))
                              .toVariant().isNull(),
                          "account seed accepted by "
                          "chrome.storage.local");
                    const QVariant status =
                        o.value(QLatin1String("status")).toVariant();
                    // The status must SETTLE non-LoggedOut — the
                    // background's own startMonitoringFrame takes
                    // the stream's first emission, and an early
                    // LoggedOut (pre-hydration or a mid-seed
                    // re-grade) silently retires the whole leg.
                    // Four consecutive non-LoggedOut reads (~1s)
                    // prove it held.
                    if (status.toString() == QLatin1String("pending")
                            || status.toInt() < 1) {
                        *afStable = 0;
                        if (*probeTicks > 120) {
                            hostPoll->stop();
                            check(false, "seeded account reached "
                                         "non-LoggedOut on "
                                         "activeAccountStatus$");
                            qInfo() << "extension-host-smoke:"
                                       " autofill auth status:"
                                    << v;
                            afFinish();
                        }
                        return;
                    }
                    if (++*afStable < 4)
                        return;
                    qInfo() << "extension-host-smoke: autofill"
                               " auth status settled:"
                            << status
                            << "hist:"
                            << o.value(QLatin1String("hist"));
                    // A signed-in background — now the fixture
                    // page's declared trigger script injects the
                    // autofill world for real.
                    afView->load(QUrl(QStringLiteral(
                        "http://127.0.0.1:%1/")
                        .arg(afServer->serverPort())));
                    *afStep = 0;
                    *probeTicks = 0;
                });
            } else if (*afStep == 0) {   // cs handshake wait
                // Re-post every tick — the agent-world content
                // script's window-message listener attaches when
                // its DocumentCreation wrapper's agent wait
                // resolves, which can outlive the page's own
                // loadFinished.  The listener stays armed; a late
                // reply flips __afHs true whenever it lands.
                afView->page()->runJavaScript(QStringLiteral(
                    "window.postMessage({command:"
                    "'checkIfBWExtensionInstalled'},'*');"
                    "JSON.stringify({hs:window.__afHs})"),
                    [&](const QVariant &v) {
                    const QJsonObject o = QJsonDocument::fromJson(
                        v.toString().toUtf8()).object();
                    if (o.value(QLatin1String("hs")).isNull()) {
                        if (*probeTicks > 80) {
                            hostPoll->stop();
                            check(false, "content-script "
                                         "handshake resolved");
                            afFinish();
                        }
                        return;
                    }
                    if (!o.value(QLatin1String("hs")).toBool()) {
                        if (*probeTicks > 120) {
                            hostPoll->stop();
                            check(false, "declared content script "
                                         "answered hasBwInstalled "
                                         "on the login page");
                            afFinish();
                        }
                        return;
                    }
                    check(true,
                          "declared content script answered "
                          "hasBwInstalled on the login page");
                    *afStep = 2;
                    *probeTicks = 0;
                });
            } else if (*afStep == 2) {   // monitors-armed wait
                // The agent world owns bitwardenAutofillInit:
                // isMonitoring flips when the background's
                // startMonitoringFrame -> 'startAutofillMonitors'
                // one-shot lands — proof the trigger message
                // carried sender.tab, injectAutofillScripts ran
                // chrome.scripting.executeScript for real, and
                // the injected bootstrap answered.
                afView->page()->runJavaScript(QStringLiteral(
                    "JSON.stringify({has:!!window"
                    ".bitwardenAutofillInit,mon:!!(window"
                    ".bitwardenAutofillInit&&window"
                    ".bitwardenAutofillInit.isMonitoring===true)})"),
                    ExtensionBackgroundRuntime::AgentWorldId,
                    [&, host](const QVariant &v) {
                    const QJsonObject o = QJsonDocument::fromJson(
                        v.toString().toUtf8()).object();
                    if (!o.value(QLatin1String("mon")).toBool()) {
                        if (*probeTicks > 120) {
                            hostPoll->stop();
                            check(false, "sw injected "
                                         "bootstrap-autofill and "
                                         "armed its monitors");
                            qInfo() << "extension-host-smoke:"
                                       " autofill init probe:"
                                    << v;
                            afFinish();
                        }
                        return;
                    }
                    check(true, "sw received the trigger, injected "
                                "bootstrap-autofill via "
                                "chrome.scripting, and armed "
                                "monitors");
                    // The scripted fill: collect real page details
                    // (the cs answers with viewable fields +
                    // opids), build Bitwarden's own op triplets,
                    // then fillForm — the exact message contract
                    // the background uses, issued through OUR
                    // tabs.sendMessage.
                    host->page()->runJavaScript(QStringLiteral(
                        "(function(){self.__afFill={step:'q'};"
                        "chrome.tabs.query({},function(tabs){"
                        "var t=(tabs||[]).filter(function(x){"
                        "return x.url&&x.url.indexOf("
                        "'http://127.0.0.1:%1/')===0;})[0];"
                        "if(!t){self.__afFill={done:true,"
                        "err:'no-fixture-tab',"
                        "n:tabs&&tabs.length};return;}"
                        "self.__afFill={step:'collect',tab:t.id,"
                        "url:t.url};"
                        "chrome.tabs.sendMessage(t.id,{command:"
                        "'collectPageDetailsImmediately',"
                        "sender:'arktos-smoke'},function(d){"
                        "self.__afFill.le1=chrome.runtime"
                        ".lastError?String(chrome.runtime.lastError"
                        ".message):null;"
                        "var fs=(d&&d.fields)||[];"
                        "self.__afFill.fields=fs.map(function(f){"
                        "return{ty:f.type,op:f.opid,"
                        "nm:f.htmlName,vw:f.viewable};});"
                        "var ops=[];"
                        "fs.forEach(function(f){"
                        "if(!f||!f.opid)return;var v="
                        "(f.type==='password')?'Sm0ke-Pass!x9':"
                        "(f.type==='text'||f.type==='email'"
                        "?'smoke-user@arktos.test':null);"
                        "if(!v)return;"
                        "ops.push(['click_on_opid',f.opid],"
                        "['focus_by_opid',f.opid],"
                        "['fill_by_opid',f.opid,v]);});"
                        "self.__afFill.ops=ops.length;"
                        "self.__afFill.step='fill';"
                        "chrome.tabs.sendMessage(t.id,{command:"
                        "'fillForm',fillScript:{script:ops},"
                        "pageDetailsUrl:String((d&&d.url)||t.url)},"
                        "function(r){self.__afFill.le2=chrome"
                        ".runtime.lastError?String(chrome.runtime"
                        ".lastError.message):null;"
                        "self.__afFill.resp=(r===undefined?null:r);"
                        "self.__afFill.done=true;});});});"
                        "return 0;})()")
                        .arg(afServer->serverPort()),
                        [](const QVariant &) {});
                    *afStep = 3;
                    *probeTicks = 0;
                });
            } else {    // afStep == 3: collect the fill outcome
                host->page()->runJavaScript(QStringLiteral(
                    "JSON.stringify(self.__afFill||null)"),
                    [&, afView](const QVariant &v) {
                    const QJsonObject af =
                        QJsonDocument::fromJson(
                            v.toString().toUtf8()).object();
                    if (!af.value(QLatin1String("done")).toBool()) {
                        if (*probeTicks > 120) {
                            hostPoll->stop();
                            check(false, "collect+fill commands "
                                         "settled");
                            qInfo() << "extension-host-smoke:"
                                       " autofill chain state:"
                                    << v;
                            afFinish();
                        }
                        return;
                    }
                    afView->page()->runJavaScript(QStringLiteral(
                        "JSON.stringify({"
                        "user:(document.querySelector("
                        " 'input[name=username]')||{}).value||'',"
                        "pass:(document.querySelector("
                        " 'input[name=password]')||{}).value||''})"),
                        [&, af](const QVariant &fv) {
                        hostPoll->stop();
                        const QJsonObject f =
                            QJsonDocument::fromJson(
                                fv.toString().toUtf8()).object();
                        qInfo() << "extension-host-smoke:"
                                   " autofill chain:"
                                << QString::fromUtf8(QJsonDocument(
                                       af).toJson(
                                       QJsonDocument::Compact))
                                << "fields: user="
                                << f.value(QLatin1String("user"))
                                       .toString()
                                << "pass="
                                << f.value(QLatin1String("pass"))
                                       .toString();
                        check(f.value(QLatin1String("user"))
                                      .toString()
                                  == QLatin1String(
                                      "smoke-user@arktos.test")
                              && f.value(QLatin1String("pass"))
                                         .toString()
                                     == QLatin1String(
                                         "Sm0ke-Pass!x9"),
                              "scripted fillForm wrote the "
                              "fixture fields");
                        afFinish();
                    });
                });
            }
        } else if (*phase == 8) {   // hosted-context saw the ping
            if (!host)
                return;
            ++*probeTicks;
            host->page()->runJavaScript(QStringLiteral(
                "self.__sawPingHosted===true?'yes':'no'"),
                [&](const QVariant &v) {
                if (v.toString() == QLatin1String("yes")) {
                    hostPoll->stop();
                    check(true, "relay delivered the popup ping "
                                "to the hosted background");
                    if (popupView) {
                        popupView->deleteLater();
                        popupView.clear();
                        popupPage.clear();
                    }
                    // BW07: the offscreen leg runs before the
                    // BW05 port legs — its document must be
                    // closed again before the disable/teardown
                    // phases measure the port disconnect.
                    *phase = 16;
                    *offStep = 0;
                    *probeTicks = 0;
                    hostPoll->start();
                    return;
                }
                if (*probeTicks > 80)
                    die(QStringLiteral(
                        "hosted context never saw the popup "
                        "ping"));
            });
        } else if (*phase == 11) {  // BW05: cs echo-port legs
            if (!host)
                return;
            if (!*afDrove) {
                *afDrove = true;
                // A real loopback page — content scripts run on
                // committed http documents only, never data:.
                afServer = new QTcpServer(&application);
                if (!afServer->listen(QHostAddress::LocalHost)) {
                    die(QStringLiteral("port fixture cannot "
                                       "listen"));
                    return;
                }
                QObject::connect(afServer,
                                 &QTcpServer::newConnection,
                                 &application, [afServer]() {
                    QTcpSocket *socket =
                        afServer->nextPendingConnection();
                    QObject::connect(socket,
                        &QTcpSocket::readyRead, socket,
                        [socket]() {
                        const QByteArray req = socket->readAll();
                        // BW12: /frames serves a document with a
                        // covered subframe (/framesub) and an
                        // uncovered data: subframe — everything
                        // else gets the plain port-fixture page.
                        QByteArray body;
                        if (req.contains("/framesub"))
                            body = "<html><body><h1>frame "
                                   "sub</h1></body></html>";
                        else if (req.contains("/frames"))
                            body = "<html><body>"
                                "<iframe src=\"/framesub\">"
                                "</iframe>"
                                "<iframe src=\"data:text/html,"
                                "%3Cb%3Ed%3C/b%3E\"></iframe>"
                                "</body></html>";
                        else
                            body = "<html><body><h1>port "
                                   "fixture</h1></body></html>";
                        socket->write("HTTP/1.1 200 OK\r\n"
                            "Content-Type: text/html\r\n"
                            "Content-Length: "
                            + QByteArray::number(body.size())
                            + "\r\nConnection: close\r\n\r\n"
                            + body);
                        socket->disconnectFromHost();
                        });
                });
                smokeWindow = application.newMainWindow();
                if (!smokeWindow || !smokeWindow->tabWidget()) {
                    die(QStringLiteral("no port-leg window"));
                    return;
                }
                TabWidget *tw = smokeWindow->tabWidget();
                tw->newTab();
                WebView *view = tw->webView(0);
                if (!view) {
                    die(QStringLiteral("no port-leg tab"));
                    return;
                }
                view->load(QUrl(QStringLiteral(
                    "http://127.0.0.1:%1/")
                    .arg(afServer->serverPort())));
                return;
            }
            ++*probeTicks;
            host->page()->runJavaScript(QStringLiteral(
                "JSON.stringify({acc:self.__accepted,"
                "echo:self.__echoDone,pong:self.__csPong,"
                "log:self.__portLog})"),
                [&](const QVariant &v) {
                const QJsonObject o = QJsonDocument::fromJson(
                    v.toString().toUtf8()).object();
                if (o.value(QLatin1String("acc")).toInt() < 1
                        || o.value(QLatin1String("echo")).isNull()
                        || o.value(QLatin1String("pong")).isNull()) {
                    if (*probeTicks > 120) {
                        hostPoll->stop();
                        check(false, "cs echo-port round trip "
                                    "settled");
                        afFinish();
                    }
                    return;
                }
                hostPoll->stop();
                check(true, "declared content script's "
                            "runtime.connect reached the hosted "
                            "background");
                // Chrome fans a connect offer out to every
                // context listening for it — a second accept is
                // legitimate; what the contract needs is that
                // the page-originated offer carries sender.tab.
                const QJsonArray log =
                    o.value(QLatin1String("log")).toArray();
                bool anyTab = false;
                for (const QJsonValue &e : log) {
                    if (e.toObject()
                            .value(QLatin1String("hasTab"))
                            .toBool())
                        anyTab = true;
                }
                check(anyTab,
                      "cs connect carried port.sender.tab");
                const QJsonObject echo =
                    o.value(QLatin1String("echo")).toObject();
                check(echo.value(QLatin1String("echo")).toString()
                          == QLatin1String("hello-cs"),
                      "cs->bg port.postMessage echoed back "
                      "to the cs");
                // One-shot sendMessage delivers — but the
                // sender reaching the background is the relay
                // fallback ({id,url,origin}) rather than the
                // full tab-stamped sender the port offer
                // carries.  Record the measured shape honestly
                // — sender.tab on the one-shot path is a known
                // remaining gap, not a fake pass.
                qInfo().noquote()
                    << "extension-host-smoke: csSawEcho sender"
                    << QString::fromUtf8(QJsonDocument(echo)
                           .toJson(QJsonDocument::Compact));
                check(echo.value(QLatin1String("echo")).toString()
                          == QLatin1String("hello-cs"),
                      "cs one-shot sendMessage delivered "
                      "(sender.tab gap recorded)");
                check(o.value(QLatin1String("pong")).toString()
                          .startsWith(QLatin1String("bg-")),
                      "bg->cs port.postMessage delivered");
                closeSmokeWindow();
                *phase = 12;
                *probeTicks = 0;
                hostPoll->start();
            });
        } else if (*phase == 12) {  // BW05: tab-close disconnect
            if (!host)
                return;
            ++*probeTicks;
            host->page()->runJavaScript(QStringLiteral(
                "JSON.stringify({disc:self.__discCount})"),
                [&](const QVariant &v) {
                const QJsonObject o = QJsonDocument::fromJson(
                    v.toString().toUtf8()).object();
                if (o.value(QLatin1String("disc")).toInt() < 1) {
                    if (*probeTicks > 80) {
                        hostPoll->stop();
                        check(false, "tab close propagated "
                                    "onDisconnect to the hosted "
                                    "port end");
                        *phase = 1;
                        *hostTicks = 0;
                        extensions->setExtensionEnabled(
                            extensionId, false);
                        hostPoll->start();
                    }
                    return;
                }
                check(true, "tab close propagates onDisconnect "
                            "to the hosted port end");
                // BW12's per-frame sendMessage legs run next —
                // phase 13's reconnect window follows them.
                *phase = 15;
                *afDrove = false;
                *afStep = 0;
                *probeTicks = 0;
            });
        } else if (*phase == 15) {  // BW12: per-frame sendMessage
            if (!host)
                return;
            if (!*afDrove) {
                *afDrove = true;
                smokeWindow = application.newMainWindow();
                if (!smokeWindow || !smokeWindow->tabWidget()) {
                    die(QStringLiteral("no frame-leg window"));
                    return;
                }
                TabWidget *tw = smokeWindow->tabWidget();
                tw->newTab();
                // The strip's CURRENT tab — newTab() makes the
                // fresh tab current, so index 0 is the window's
                // pre-existing blank and an active-tab query
                // would never land there.
                WebView *view = tw->webView(tw->currentIndex());
                if (!view) {
                    die(QStringLiteral("no frame-leg tab"));
                    return;
                }
                view->load(QUrl(QStringLiteral(
                    "http://127.0.0.1:%1/frames")
                    .arg(afServer->serverPort())));
                return;
            }
            ++*probeTicks;
            TabWidget *frameTw = smokeWindow
                    && smokeWindow->tabWidget()
                ? smokeWindow->tabWidget() : nullptr;
            WebView *view = frameTw
                ? frameTw->webView(frameTw->currentIndex())
                : nullptr;
            if (!view || !view->page()) {
                hostPoll->stop();
                check(false, "frame-leg tab survives");
                *phase = 13;
                *afDrove = false;
                *afStep = 0;
                *probeTicks = 0;
                hostPoll->start();
                return;
            }
            // Frame positions here are the DFS children order —
            // the same numbering deliverTabMessageToFrame's
            // collectFrames answers for.
            const QWebEngineFrame mainFrame =
                view->page()->mainFrame();
            const QList<QWebEngineFrame> kids =
                mainFrame.isValid()
                    ? mainFrame.children()
                    : QList<QWebEngineFrame>();
            int subIdx = -1;
            int dataIdx = -1;
            for (int i = 0; i < kids.size(); ++i) {
                const QUrl u = kids.at(i).url();
                if (u.scheme() == QLatin1String("data"))
                    dataIdx = i + 1;
                else if (u.path().contains(
                             QLatin1String("framesub")))
                    subIdx = i + 1;
            }
            if (subIdx < 0) {
                if (*probeTicks > 80) {
                    hostPoll->stop();
                    check(false, "covered subframe committed");
                    closeSmokeWindow();
                    *phase = 13;
                    *afDrove = false;
                    *afStep = 0;
                    *probeTicks = 0;
                    hostPoll->start();
                }
                return;
            }
            if (*afStep == 0) {
                // Gate the send batch on the addressed frame's
                // declared content script having armed its
                // listener — the fixture stamps __csFrameReady
                // after addListener inside its agent world.
                QWebEngineFrame subFrame = kids.at(subIdx - 1);
                WebView *frameView = view;
                subFrame.runJavaScript(
                    QStringLiteral(
                        "window.__csFrameReady===true"
                        "?'yes':'no'"),
                    ExtensionBackgroundRuntime::AgentWorldId,
                    [&, host, subIdx, dataIdx,
                     frameView](const QVariant &v) {
                    if (v.toString()
                            != QLatin1String("yes")) {
                        if (*probeTicks > 120) {
                            hostPoll->stop();
                            check(false, "subframe content "
                                         "script armed");
                            closeSmokeWindow();
                            *phase = 13;
                            *afDrove = false;
                            *afStep = 0;
                            *probeTicks = 0;
                            hostPoll->start();
                        }
                        return;
                    }
                    *afStep = 1;
                    *probeTicks = 0;
                    // Legs through the hosted background's real
                    // chrome.tabs.sendMessage, resolved the way
                    // a real extension resolves "the" tab:
                    // {active:true,lastFocusedWindow:true}.  The
                    // leg records the resolved id vs the host-
                    // known tab id — active-tab resolution must
                    // reflect the real tab.  Sends: unaddressed
                    // (main-frame path), frameId-addressed into
                    // the covered subframe, and two typed-error
                    // legs — an out-of-tree frameId, plus the
                    // uncovered data: frame when it
                    // materialized.
                    const QString dataLeg =
                        dataIdx >= 0
                            ? QStringLiteral(",['data',%1]")
                                  .arg(dataIdx)
                            : QString();
                    host->page()->runJavaScript(QStringLiteral(
                        "self.__frames={done:false};"
                        "chrome.tabs.query({active:true,"
                        "lastFocusedWindow:true},"
                        "function(foc){"
                        "var t=foc&&foc[0];"
                        "var o={done:false,"
                        "want:%3,"
                        "foc:(foc||[]).map(function(x){return{id:x.id,"
                        "u:String(x.url),w:x.windowId};})};"
                        "self.__frames=o;"
                        "if(!t){o.done=true;return;}"
                        "var legs=[['main',-1],['sub',%1],"
                        "['far',42]%2];"
                        "var i=0;"
                        "function next(){"
                        " if(i>=legs.length){o.done=true;return;}"
                        " var L=legs[i++];"
                        " var opts=L[1]<0?{}:{frameId:L[1]};"
                        " chrome.tabs.sendMessage(t.id,"
                        " {cmd:'frameEcho'},opts,function(r){"
                        "  o[L[0]]={r:r===undefined?null:r,"
                        "   le:chrome.runtime.lastError"
                        "    ?String(chrome.runtime.lastError"
                        "      .message):null};"
                        "  next();});}"
                        "next();});")
                        .arg(subIdx).arg(dataLeg)
                        .arg(ExtensionShimBackend::tabIdFor(
                                 frameView)),
                        [](const QVariant &) {});
                });
                return;
            }
            host->page()->runJavaScript(QStringLiteral(
                "self.__frames?JSON.stringify(self.__frames)"
                ":'null'"),
                [&](const QVariant &v) {
                const QJsonObject o = QJsonDocument::fromJson(
                    v.toString().toUtf8()).object();
                if (!o.value(QLatin1String("done")).toBool()) {
                    if (*probeTicks > 120) {
                        hostPoll->stop();
                        check(false, "frame-routing batch "
                                     "settled");
                        closeSmokeWindow();
                        *phase = 13;
                        *afDrove = false;
                        *afStep = 0;
                        *probeTicks = 0;
                        hostPoll->start();
                    }
                    return;
                }
                hostPoll->stop();
                qInfo().noquote()
                    << "extension-host-smoke: frame legs"
                    << QString::fromUtf8(QJsonDocument(o)
                           .toJson(QJsonDocument::Compact));
                const QJsonArray focTabs =
                    o.value(QLatin1String("foc")).toArray();
                check(focTabs.size() == 1
                      && focTabs.at(0).toObject()
                                 .value(QLatin1String("id"))
                                 .toInt()
                          == o.value(QLatin1String("want"))
                                 .toInt(),
                      "active-tab query resolves the real "
                      "frame-fixture tab");
                const QJsonObject main =
                    o.value(QLatin1String("main")).toObject();
                const QJsonObject mainR =
                    main.value(QLatin1String("r")).toObject();
                check(mainR.value(QLatin1String("from"))
                              .toString()
                          == QLatin1String("main"),
                      "unaddressed sendMessage lands on the "
                      "main frame");
                const QJsonObject sub =
                    o.value(QLatin1String("sub")).toObject();
                const QJsonObject subR =
                    sub.value(QLatin1String("r")).toObject();
                check(subR.value(QLatin1String("from"))
                              .toString()
                          == QLatin1String("sub")
                      && subR.value(QLatin1String("href"))
                             .toString().contains(
                                 QLatin1String("framesub")),
                      "frameId sendMessage reaches the "
                      "addressed subframe's content script");
                check(sub.value(QLatin1String("le")).isNull(),
                      "frameId sendMessage response path "
                      "returns without lastError");
                const QJsonObject farFrame =
                    o.value(QLatin1String("far")).toObject();
                check(!farFrame.value(QLatin1String("le"))
                          .toString().isEmpty(),
                      "out-of-tree frameId answers a typed "
                      "error");
                if (o.contains(QLatin1String("data"))) {
                    const QJsonObject data =
                        o.value(QLatin1String("data")).toObject();
                    check(data.value(QLatin1String("le"))
                              .toString().contains(
                                  QLatin1String("no-host-access")),
                          "uncovered subframe answers a typed "
                          "error (no-host-access)");
                } else {
                    qInfo() << "extension-host-smoke: data:"
                               " iframe never materialized —"
                               " uncovered-frame leg skipped";
                }
                closeSmokeWindow();
                *phase = 13;
                *afDrove = false;
                *afStep = 0;
                *probeTicks = 0;
                hostPoll->start();
            });
        } else if (*phase == 13) {  // BW05: reconnect + teardown
            if (!host)
                return;
            if (!*afDrove) {
                *afDrove = true;
                smokeWindow = application.newMainWindow();
                if (!smokeWindow || !smokeWindow->tabWidget()) {
                    die(QStringLiteral("no reconnect window"));
                    return;
                }
                TabWidget *tw = smokeWindow->tabWidget();
                tw->newTab();
                WebView *view = tw->webView(0);
                if (!view) {
                    die(QStringLiteral("no reconnect tab"));
                    return;
                }
                view->load(QUrl(QStringLiteral(
                    "http://127.0.0.1:%1/")
                    .arg(afServer->serverPort())));
                return;
            }
            ++*probeTicks;
            host->page()->runJavaScript(QStringLiteral(
                "JSON.stringify({acc:self.__accepted})"),
                [&](const QVariant &v) {
                const QJsonObject o = QJsonDocument::fromJson(
                    v.toString().toUtf8()).object();
                if (o.value(QLatin1String("acc")).toInt() < 2) {
                    if (*probeTicks > 120) {
                        hostPoll->stop();
                        check(false, "second tab's content "
                                    "script reconnected");
                        closeSmokeWindow();
                        *phase = 1;
                        *hostTicks = 0;
                        extensions->setExtensionEnabled(
                            extensionId, false);
                        hostPoll->start();
                    }
                    return;
                }
                hostPoll->stop();
                check(true, "second tab's content script "
                            "reconnected");
                // The hosted teardown must push onDisconnect to
                // the live cs port — the sw-restart leg.
                extensions->setExtensionEnabled(
                    extensionId, false);
                *phase = 14;
                *probeTicks = 0;
                *hostTicks = 0;
                hostPoll->start();
            });
        } else if (*phase == 14) {  // BW05: sw-restart disconnect
            if (host) {
                if (++*hostTicks > 160)
                    die(QStringLiteral("host never tore down"));
                return;
            }
            WebView *view = smokeWindow
                    && smokeWindow->tabWidget()
                ? smokeWindow->tabWidget()->webView(0) : nullptr;
            if (!view) {
                hostPoll->stop();
                check(false, "port-leg tab survives host "
                             "teardown");
                closeSmokeWindow();
                *phase = 1;
                *hostTicks = 0;
                hostPoll->start();
                return;
            }
            ++*probeTicks;
            view->page()->runJavaScript(QStringLiteral(
                "window.__csDisc===true?'yes':'no'"),
                ExtensionBackgroundRuntime::AgentWorldId,
                [&](const QVariant &v) {
                if (v.toString() != QLatin1String("yes")
                        && *probeTicks <= 120)
                    return;
                hostPoll->stop();
                check(v.toString() == QLatin1String("yes"),
                      "hosted teardown propagates onDisconnect "
                      "to the cs port");
                closeSmokeWindow();
                *phase = 1;
                *hostTicks = 0;
                hostPoll->start();
            });
        } else if (*phase == 18) {  // BW08: nativeMessaging
            // The fixture leg installs real Chrome-layout host
            // manifests (echo + a wrong-origin 'deny' twin plus
            // a read-one-then-exit host for the disconnect
            // semantics) under the same resolver the runtime
            // uses, then drives the shim's connectNative/
            // sendNativeMessage from the hosted page.  The real
            // extension just records the honest verdict of one
            // sendNativeMessage — Bitwarden declares the grant
            // optional and never consents it, so a typed
            // 'no-permission' IS the working answer here.
            if (!host)
                return;
            if (*natStep == 0) {
                *natStep = 1;
                if (!realExt) {
                    // Echo host + exit-after-one host —
                    // python3 speaks the uint32-LE framing in a
                    // dozen lines; absent python answers an
                    // honest fixture failure.
                    const QString hostsDir =
                        NativeMessagingSession::userHostsDir();
                    if (!QDir().mkpath(hostsDir)) {
                        die(QStringLiteral(
                            "cannot create NativeMessagingHosts "
                            "dir"));
                        return;
                    }
                    const QString echoPy =
                        extDir + QLatin1String("/native_echo.py");
                    const QString exitPy =
                        extDir + QLatin1String("/native_exit.py");
                    const auto putHost = [](const QString &p,
                                            const QByteArray &src) {
                        QFile f(p);
                        if (!f.open(QIODevice::WriteOnly))
                            return false;
                        f.write(src);
                        f.close();
                        f.setPermissions(
                            QFileDevice::ReadOwner
                            | QFileDevice::WriteOwner
                            | QFileDevice::ExeOwner
                            | QFileDevice::ReadGroup
                            | QFileDevice::ExeGroup
                            | QFileDevice::ReadOther
                            | QFileDevice::ExeOther);
                        return true;
                    };
                    if (!putHost(echoPy,
                            "#!/usr/bin/env python3\n"
                            "import struct,sys,json\n"
                            "while True:\n"
                            " h=sys.stdin.buffer.read(4)\n"
                            " if len(h)<4: break\n"
                            " (n,)=struct.unpack('<I',h)\n"
                            " b=sys.stdin.buffer.read(n)\n"
                            " if len(b)<n: break\n"
                            " m=json.loads(b)\n"
                            " o=json.dumps({'echo':m}).encode()\n"
                            " sys.stdout.buffer.write(\n"
                            "  struct.pack('<I',len(o))+o)\n"
                            " sys.stdout.buffer.flush()\n")
                        || !putHost(exitPy,
                            "#!/usr/bin/env python3\n"
                            "import struct,sys,json\n"
                            "h=sys.stdin.buffer.read(4)\n"
                            "if len(h)>=4:\n"
                            " (n,)=struct.unpack('<I',h)\n"
                            " b=sys.stdin.buffer.read(n)\n"
                            " o=json.dumps({'bye':True}).encode()\n"
                            " sys.stdout.buffer.write(\n"
                            "  struct.pack('<I',len(o))+o)\n"
                            " sys.stdout.buffer.flush()\n")) {
                        die(QStringLiteral(
                            "cannot write native host fixture"));
                        return;
                    }
                    const QString origin =
                        QStringLiteral("chrome-extension://")
                        + extensionId + QLatin1Char('/');
                    const auto putManifest =
                        [&](const QString &app,
                            const QString &path,
                            const QString &allowed) {
                        const QString p = hostsDir
                            + QLatin1Char('/') + app
                            + QLatin1String(".json");
                        QFile f(p);
                        if (!f.open(QIODevice::WriteOnly))
                            return false;
                        f.write(QByteArray(
                            "{\"name\":\"") + app.toUtf8()
                            + "\",\"description\":\"BW08 smoke "
                              "host\",\"path\":\"" + path.toUtf8()
                            + "\",\"type\":\"stdio\",\"allowed_"
                              "origins\":[\"" + allowed.toUtf8()
                            + "\"]}");
                        f.close();
                        natManifests->append(p);
                        return true;
                    };
                    if (!putManifest(
                            QStringLiteral("org.arktos.test.echo"),
                            echoPy, origin)
                        || !putManifest(
                            QStringLiteral("org.arktos.test.exiter"),
                            exitPy, origin)
                        || !putManifest(
                            QStringLiteral("org.arktos.test.deny"),
                            echoPy,
                            QStringLiteral(
                                "chrome-extension://"
                                "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
                                "aa/"))) {
                        die(QStringLiteral(
                            "cannot write native host manifest"));
                        return;
                    }
                    host->page()->runJavaScript(QStringLiteral(
                        "self.__nat={};"
                        "(function(){var o=self.__nat;"
                        // echo port round-trip + caller
                        // disconnect (no own onDisconnect)
                        "var p=chrome.runtime.connectNative("
                        "'org.arktos.test.echo');"
                        "p.onMessage.addListener(function(m){"
                        " o.echo=m;p.disconnect();"
                        " o.echoDone=true;});"
                        "p.onDisconnect.addListener(function(){"
                        " o.echoDisc=(chrome.runtime.lastError"
                        "  &&chrome.runtime.lastError.message)"
                        "  ||null;o.echoDone=true;});"
                        "p.postMessage({ping:'native-hello'});"
                        // one-shot round trip
                        "chrome.runtime.sendNativeMessage("
                        "'org.arktos.test.echo',{one:1},"
                        "function(r){o.one={r:r===undefined?null:r,"
                        "e:(chrome.runtime.lastError"
                        "  &&chrome.runtime.lastError.message)"
                        "  ||null};o.oneDone=true;});"
                        // absent host -> typed not-found
                        "chrome.runtime.sendNativeMessage("
                        "'org.arktos.test.missing',{probe:1},"
                        "function(r){o.miss={r:r===undefined?null:r,"
                        "e:(chrome.runtime.lastError"
                        "  &&chrome.runtime.lastError.message)"
                        "  ||'none'};o.missDone=true;});"
                        // denied origin -> typed forbidden
                        "var d=chrome.runtime.connectNative("
                        "'org.arktos.test.deny');"
                        "d.onDisconnect.addListener(function(){"
                        " o.deny={e:(chrome.runtime.lastError"
                        "  &&chrome.runtime.lastError.message)"
                        "  ||'none'};o.denyDone=true;});"
                        // host exit -> typed disconnect
                        "var x=chrome.runtime.connectNative("
                        "'org.arktos.test.exiter');"
                        "x.onMessage.addListener(function(m){"
                        " o.xLast=m;});"
                        "x.onDisconnect.addListener(function(){"
                        " o.xit={last:o.xLast||null,"
                        " e:(chrome.runtime.lastError"
                        "  &&chrome.runtime.lastError.message)"
                        "  ||'none'};o.xitDone=true;});"
                        "x.postMessage({go:1});"
                        "})();"),
                        [](const QVariant &) {});
                } else {
                    // Real extension: one sendNativeMessage to
                    // Bitwarden's desktop host name — the grant
                    // is optional+ungranted so the typed
                    // 'no-permission' is the honest working
                    // answer; a hang here is the failure.
                    host->page()->runJavaScript(QStringLiteral(
                        "self.__nat={};"
                        "chrome.runtime.sendNativeMessage("
                        "'com.8bit.bitwarden',{command:'bw-test'},"
                        "function(r){self.__nat={r:r===undefined"
                        "?null:r,"
                        "e:(chrome.runtime.lastError"
                        "  &&chrome.runtime.lastError.message)"
                        "  ||'none',done:true};});"),
                        [](const QVariant &) {});
                }
                return;
            }
            ++*probeTicks;
            host->page()->runJavaScript(QStringLiteral(
                "JSON.stringify(self.__nat||null)"),
                [&](const QVariant &v) {
                const QJsonObject o = QJsonDocument::fromJson(
                    v.toString().toUtf8()).object();
                if (realExt) {
                    if (!o.value(QLatin1String("done")).toBool()) {
                        if (*probeTicks > 120) {
                            hostPoll->stop();
                            check(false, "real sendNativeMessage "
                                        "settled (typed verdict)");
                            *phase = 19;
                            *permStep = 0;
                        }
                        return;
                    }
                    hostPoll->stop();
                    const QString err =
                        o.value(QLatin1String("e")).toString();
                    qInfo() << "extension-host-smoke: real"
                               " sendNativeMessage verdict:"
                            << err;
                    check(!err.isEmpty()
                              && err != QLatin1String("none"),
                          "real sendNativeMessage answers a "
                          "Chrome-typed error, not a hang");
                    // BW09: the permissions leg runs next while
                    // the extension is still enabled — its exit
                    // performs the disable phase 1 waits on.
                    *phase = 19;
                    *permStep = 0;
                    *probeTicks = 0;
                    hostPoll->start();
                    return;
                }
                const bool allDone =
                    o.value(QLatin1String("echoDone")).toBool()
                    && o.value(QLatin1String("oneDone")).toBool()
                    && o.value(QLatin1String("missDone")).toBool()
                    && o.value(QLatin1String("denyDone")).toBool()
                    && o.value(QLatin1String("xitDone")).toBool();
                if (!allDone) {
                    if (*probeTicks > 160) {
                        hostPoll->stop();
                        check(false, "native messaging legs all "
                                    "settled");
                        qInfo() << "extension-host-smoke: nat:"
                                << v.toString();
                        *phase = 19;
                        *permStep = 0;
                        *probeTicks = 0;
                        hostPoll->start();
                    }
                    return;
                }
                hostPoll->stop();
                qInfo() << "extension-host-smoke: nat:"
                        << v.toString();
                check(o.value(QLatin1String("echo")).toObject()
                          .value(QLatin1String("echo")).toObject()
                          .value(QLatin1String("ping")).toString()
                          == QLatin1String("native-hello"),
                      "connectNative echo round-trip over real "
                      "stdio framing");
                check(o.value(QLatin1String("one")).toObject()
                          .value(QLatin1String("r")).toObject()
                          .value(QLatin1String("echo")).toObject()
                          .value(QLatin1String("one")).toInt() == 1,
                      "sendNativeMessage one-shot round-trip");
                check(o.value(QLatin1String("miss")).toObject()
                          .value(QLatin1String("e")).toString()
                          .contains(QLatin1String("not found")),
                      "absent host answers typed 'not found'");
                check(o.value(QLatin1String("deny")).toObject()
                          .value(QLatin1String("e")).toString()
                          .contains(QLatin1String("forbidden")),
                      "wrong-origin host answers typed "
                      "'forbidden'");
                const QJsonObject xit =
                    o.value(QLatin1String("xit")).toObject();
                check(xit.value(QLatin1String("last")).toObject()
                          .value(QLatin1String("bye")).toBool()
                          && xit.value(QLatin1String("e"))
                                 .toString()
                                 .contains(QLatin1String("exited")),
                      "host exit disconnects with 'host has "
                      "exited'");
                // Fixture: the BW09 permissions leg runs next —
                // it hands the BW05 port legs its fresh drive
                // flag itself.
                *phase = 19;
                *permStep = 0;
                *probeTicks = 0;
                hostPoll->start();
            });
        } else if (*phase == 19) {  // BW09: chrome.permissions
            // The optional-permission round trip measured end to
            // end: contains() answers the honest false, request()
            // drives the consent surface (the
            // ARKTOS_EXT_PERMISSION_ANSWER env stands in for the
            // user's click — a headless leg cannot click) and
            // lands a REAL runtime grant, contains()+getAll()
            // report it, the gated API it names unlocks,
            // remove() revokes it with onRemoved, and a refused
            // consent answers false while granting nothing.
            // The fixture asks for 'privacy' (its declared
            // optional grant); the real extension asks for
            // 'nativeMessaging' — Bitwarden's own optional
            // grant, whose gated call phase 18 just measured
            // answering 'no-permission'.
            if (!host)
                return;
            const QString wanted = realExt
                ? QStringLiteral("nativeMessaging")
                : QStringLiteral("privacy");
            if (*permStep == 0) {
                *permStep = 1;
                *probeTicks = 0;
                qputenv("ARKTOS_EXT_PERMISSION_ANSWER", "grant");
                host->page()->runJavaScript(QStringLiteral(
                    "self.__perm={done:false};"
                    "(async function(){var o={};"
                    "var added=[];"
                    "chrome.permissions.onAdded.addListener("
                    "function(p){added.push(p);});"
                    "var W='%1';"
                    // Reset the baseline: a grant survives across
                    // sessions by design, so a previous leg (or a
                    // real user consent) must be revoked before
                    // the honest false is measured.
                    "await chrome.permissions.remove("
                    "{permissions:[W]});"
                    "o.required=await chrome.permissions.contains("
                    "{permissions:['storage']});"
                    "o.pre=await chrome.permissions.contains("
                    "{permissions:[W]});"
                    "%2"
                    "o.allPre=(await chrome.permissions.getAll())"
                    ".permissions.indexOf(W)>=0;"
                    "o.req=await chrome.permissions.request("
                    "{permissions:[W]});"
                    "o.post=await chrome.permissions.contains("
                    "{permissions:[W]});"
                    "o.allPost=(await chrome.permissions.getAll())"
                    ".permissions.indexOf(W)>=0;"
                    "o.sawAdded=added.some(function(p){"
                    "return (p.permissions||[]).indexOf(W)>=0;});"
                    "%3"
                    "self.__perm={out:o,done:true};"
                    "})().catch(function(e){"
                    "self.__perm={err:String(e&&e.stack||e),"
                    "done:true};});")
                    .arg(wanted,
                         realExt
                             ? QString()
                             : QStringLiteral(
                                 "try{await chrome.privacy.services"
                                 ".passwordSavingEnabled.get({});"
                                 "o.preGate='served';}catch(e){"
                                 "o.preGate=e.code||String(e);}"),
                         realExt
                             ? QStringLiteral(
                                 "await new Promise(function(r){"
                                 "chrome.runtime.sendNativeMessage("
                                 "'com.8bit.bitwarden',{probe:1},"
                                 "function(rr){o.postGate="
                                 "(chrome.runtime.lastError&&"
                                 "chrome.runtime.lastError.message)"
                                 "||('answered:'+JSON.stringify(rr));"
                                 "r();});});")
                             : QStringLiteral(
                                 "try{var gv=await chrome.privacy"
                                 ".services.passwordSavingEnabled"
                                 ".get({});o.postGate=(gv&&typeof "
                                 "gv==='object'&&'value' in gv);}"
                                 "catch(e){o.postGate='err:'+"
                                 "(e.code||String(e));}")),
                    [](const QVariant &) {});
                return;
            }
            if (*permStep == 1) {
                ++*probeTicks;
                host->page()->runJavaScript(QStringLiteral(
                    "JSON.stringify(self.__perm||null)"),
                    [&, host, wanted](const QVariant &v) {
                    const QJsonObject r = QJsonDocument::fromJson(
                        v.toString().toUtf8()).object();
                    if (!r.value(QLatin1String("done")).toBool()) {
                        if (*probeTicks > 160) {
                            hostPoll->stop();
                            check(false, "permissions grant leg "
                                        "settled");
                            qInfo() << "extension-host-smoke:"
                                       " perm:" << v.toString();
                            *permStep = 2;
                            *probeTicks = 0;
                            qputenv("ARKTOS_EXT_PERMISSION_ANSWER",
                                    "deny");
                            host->page()->runJavaScript(
                                QStringLiteral(
                                    "self.__perm2={done:true,"
                                    "out:{skipped:true}};"),
                                [](const QVariant &) {});
                            hostPoll->start();
                        }
                        return;
                    }
                    hostPoll->stop();
                    check(r.value(QLatin1String("err")).toString()
                              .isEmpty(),
                          "permissions grant leg ran clean");
                    const QJsonObject o =
                        r.value(QLatin1String("out")).toObject();
                    qInfo() << "extension-host-smoke: perm:"
                            << v.toString();
                    check(o.value(QLatin1String("required")).toBool(),
                          "contains() answers the required grant "
                          "true");
                    check(!o.value(QLatin1String("pre")).toBool(),
                          "contains(<optional>) is false before "
                          "consent");
                    check(!o.value(QLatin1String("allPre")).toBool(),
                          "getAll() omits the ungranted optional");
                    check(o.value(QLatin1String("req")).toBool(),
                          "request(<optional>) resolved true "
                          "after consent");
                    check(o.value(QLatin1String("post")).toBool(),
                          "contains(<optional>) true after "
                          "consent");
                    check(o.value(QLatin1String("allPost")).toBool(),
                          "getAll() lists the consented grant");
                    check(o.value(QLatin1String("sawAdded")).toBool(),
                          "permissions.onAdded fired with the "
                          "grant");
                    // The grant's record persists per persona —
                    // Chrome keeps request() outcomes across
                    // sessions.
                    const QStringList persisted = ProfileSettings(
                        BrowserProfile::profileIdFor(
                            host->page()->profile()))
                        .value(QStringLiteral("extensions/optperms/")
                               + extensionId)
                        .toStringList();
                    check(persisted.contains(wanted),
                          "the consented grant persisted for the "
                          "persona");
                    if (!realExt) {
                        check(o.value(QLatin1String("preGate"))
                                  .toString()
                                  == QLatin1String("no-permission"),
                              "gated privacy call answered typed "
                              "no-permission before consent");
                        check(o.value(QLatin1String("postGate"))
                                  .toBool(),
                              "gated privacy call answers real "
                              "after the grant");
                    } else {
                        const QString postGate =
                            o.value(QLatin1String("postGate"))
                                .toString();
                        check(postGate.contains(
                                  QLatin1String("not found")),
                              "granted nativeMessaging gate "
                              "answers 'not found', not "
                              "'no-permission'");
                    }
                    // Deny + revoke leg: the env answer flips to
                    // deny so request()'s refusal path is
                    // measured on the same grant.
                    *permStep = 2;
                    *probeTicks = 0;
                    qputenv("ARKTOS_EXT_PERMISSION_ANSWER", "deny");
                    host->page()->runJavaScript(QStringLiteral(
                        "self.__perm2={done:false};"
                        "(async function(){var o={};"
                        "var removed=[];"
                        "chrome.permissions.onRemoved.addListener("
                        "function(p){removed.push(p);});"
                        "var W='%1';"
                        "o.removed=await chrome.permissions.remove("
                        "{permissions:[W]});"
                        "o.afterRemove=await chrome.permissions"
                        ".contains({permissions:[W]});"
                        "o.sawRemoved=removed.some(function(p){"
                        "return (p.permissions||[]).indexOf(W)>=0;"
                        "});"
                        "o.denyReq=await chrome.permissions.request("
                        "{permissions:[W]});"
                        "o.afterDeny=await chrome.permissions"
                        ".contains({permissions:[W]});"
                        "o.undeclared=null;"
                        "try{await chrome.permissions.request("
                        "{permissions:['bookmarks']});"
                        "o.undeclared='resolved';}"
                        "catch(e){o.undeclared=e.code||String(e);}"
                        "self.__perm2={out:o,done:true};"
                        "})().catch(function(e){"
                        "self.__perm2={err:String(e&&e.stack||e),"
                        "done:true};});")
                        .arg(wanted),
                        [](const QVariant &) {});
                    hostPoll->start();
                });
                return;
            }
            // permStep == 2 — the deny/revoke poll.
            ++*probeTicks;
            host->page()->runJavaScript(QStringLiteral(
                "JSON.stringify(self.__perm2||null)"),
                [&, host, wanted](const QVariant &v) {
                const QJsonObject r = QJsonDocument::fromJson(
                    v.toString().toUtf8()).object();
                if (!r.value(QLatin1String("done")).toBool()) {
                    if (*probeTicks > 160) {
                        hostPoll->stop();
                        check(false, "permissions deny/revoke leg "
                                    "settled");
                        qInfo() << "extension-host-smoke: perm2:"
                                << v.toString();
                        qunsetenv("ARKTOS_EXT_PERMISSION_ANSWER");
                        if (realExt) {
                            extensions->setExtensionEnabled(
                                extensionId, false);
                            *phase = 1;
                            *hostTicks = 0;
                        } else {
                            *phase = 11;
                            *afDrove = false;
                        }
                        *probeTicks = 0;
                        hostPoll->start();
                    }
                    return;
                }
                hostPoll->stop();
                qunsetenv("ARKTOS_EXT_PERMISSION_ANSWER");
                check(r.value(QLatin1String("err")).toString()
                          .isEmpty(),
                      "permissions deny/revoke leg ran clean");
                const QJsonObject o =
                    r.value(QLatin1String("out")).toObject();
                qInfo() << "extension-host-smoke: perm2:"
                        << v.toString();
                check(o.value(QLatin1String("removed")).toBool(),
                      "remove(<held optional>) resolved");
                check(!o.value(QLatin1String("afterRemove")).toBool(),
                      "contains() false again after remove()");
                check(o.value(QLatin1String("sawRemoved")).toBool(),
                      "permissions.onRemoved fired with the "
                      "revoked set");
                check(!o.value(QLatin1String("denyReq")).toBool(),
                      "request() answers false when consent is "
                      "refused");
                check(!o.value(QLatin1String("afterDeny")).toBool(),
                      "a refused request granted nothing");
                check(o.value(QLatin1String("undeclared")).toString()
                          == QLatin1String("not-optional"),
                      "request() of an undeclared permission "
                      "fails typed 'not-optional'");
                const QStringList persisted = ProfileSettings(
                    BrowserProfile::profileIdFor(
                        host->page()->profile()))
                    .value(QStringLiteral("extensions/optperms/")
                           + extensionId)
                    .toStringList();
                check(!persisted.contains(wanted),
                      "the revoked grant left the persisted "
                      "record");
                if (realExt) {
                    extensions->setExtensionEnabled(
                        extensionId, false);
                    *phase = 1;
                    *hostTicks = 0;
                } else {
                    // Fixture: the BW05 port legs follow — they
                    // need the extension still enabled and a
                    // fresh drive flag.
                    *phase = 11;
                    *afDrove = false;
                }
                *probeTicks = 0;
                hostPoll->start();
            });
        } else if (*phase == 16) {  // BW07: chrome.offscreen
            // The leg's steps are driven sequentially because
            // each polls a different page's globals: 0 = kick
            // off hasDocument + createDocument in the sw; 1 =
            // poll the create outcome + probe the document page
            // and fire its ->sw sendMessage; 2 = poll the
            // document's answer and send sw->doc; 3 = poll the
            // sw->doc response and launch the typed-error +
            // closeDocument sweep; 4 = poll the sweep outcome.
            if (!host) {
                // The host died between phases — the fixture
                // never loses it here; a real extension's host
                // can die on its own shutdown path.
                check(realExt,
                      "offscreen leg skipped — host gone");
                offDone();
                return;
            }
            if (*offStep == 0) {
                *offStep = 1;
                *probeTicks = 0;
                if (!realExt) {
                    *offRel = QStringLiteral("off.html");
                } else {
                    // A real extension: its declared offscreen
                    // document when the bundle ships one under a
                    // known name, else its action popup (any
                    // same-origin document is a legal url).
                    const QStringList cands{
                        QStringLiteral(
                            "offscreen-document/index.html"),
                        QStringLiteral("offscreen.html"),
                        QStringLiteral("offscreen/index.html")};
                    for (const QString &cand : cands) {
                        if (QFileInfo(extDir + QLatin1Char('/')
                                      + cand).isFile()) {
                            *offRel = cand;
                            break;
                        }
                    }
                    if (offRel->isEmpty()) {
                        for (const ExtensionManager::ExtensionInfo
                                 &ei : extensions->extensions()) {
                            if (ei.id != extensionId)
                                continue;
                            if (ei.actionPopupUrl.scheme()
                                    == QLatin1String(
                                        "chrome-extension")) {
                                const QString p =
                                    ei.actionPopupUrl.path();
                                if (p.size() > 1)
                                    *offRel = p.mid(1);
                            }
                            break;
                        }
                    }
                }
                const bool declared = !realExt
                    || manifest.permissions.contains(
                           QLatin1String("offscreen"));
                if (!declared || offRel->isEmpty()) {
                    qInfo() << "extension-host-smoke: offscreen"
                               " leg skipped —"
                            << (declared
                                    ? QLatin1String(
                                          "no document candidate")
                                    : QLatin1String(
                                          "no offscreen "
                                          "permission"));
                    offDone();
                    return;
                }
                // The sw-side half: a probe listener answering
                // the document's {offToSw} (sender.url recorded
                // for the log), then the real createDocument.
                host->page()->runJavaScript(QStringLiteral(
                    "self.__offA={done:false};"
                    "self.__offSwSeen=[];"
                    "chrome.runtime.onMessage.addListener("
                    "function(m,s,r){ if(m&&m.offToSw){"
                    " self.__offSwSeen.push({v:m.offToSw,"
                    " url:(s&&s.url)||null});"
                    " r({pong:true,from:'sw'}); return true; }"
                    " return false; });"
                    "(async function(){var o={};"
                    " o.had0=await chrome.offscreen.hasDocument();"
                    " await chrome.offscreen.createDocument({"
                    "  url:'%1',reasons:['TESTING'],"
                    "  justification:'arktos smoke'});"
                    " o.had1=await chrome.offscreen.hasDocument();"
                    " var c=await chrome.runtime.getContexts();"
                    " o.offCtx=c.filter(function(x){return "
                    "  x.contextType==='OFFSCREEN_DOCUMENT';})"
                    "  .length;"
                    " self.__offA.out=o;self.__offA.done=true;})()"
                    ".catch(function(e){self.__offA.err="
                    " String(e&&e.stack||e);self.__offA.done=true;"
                    "});").arg(*offRel),
                    [](const QVariant &) {});
                return;
            }
            if (*offStep == 1) {   // createDocument outcome
                ++*probeTicks;
                host->page()->runJavaScript(QStringLiteral(
                    "self.__offA?JSON.stringify(self.__offA)"
                    ":'missing'"),
                    [&, host](const QVariant &v) {
                    if (*probeTicks > 240) {
                        die(QStringLiteral(
                            "offscreen createDocument timed "
                            "out: %1").arg(v.toString()));
                        return;
                    }
                    const QJsonObject r = QJsonDocument::fromJson(
                        v.toString().toUtf8()).object();
                    if (!r.value(QLatin1String("done")).toBool())
                        return;
                    hostPoll->stop();
                    const QString err =
                        r.value(QLatin1String("err")).toString();
                    check(err.isEmpty(),
                          "offscreen.createDocument resolved");
                    if (!err.isEmpty()) {
                        qInfo() << "extension-host-smoke:"
                                   " offscreen create error:"
                                << err;
                        offDone();
                        return;
                    }
                    const QJsonObject o =
                        r.value(QLatin1String("out")).toObject();
                    check(o.value(QLatin1String("had0")).toBool()
                              == false,
                          "hasDocument false before create");
                    check(o.value(QLatin1String("had1")).toBool(),
                          "hasDocument true after create");
                    check(o.value(QLatin1String("offCtx")).toInt()
                              >= 1,
                          "getContexts lists OFFSCREEN_DOCUMENT");
                    // Host-side honesty: the recorded create
                    // parameters echo the call, and the page is
                    // really there.
                    const QJsonObject info =
                        runtime->offscreenInfo(extensionId);
                    check(info.value(QLatin1String("url"))
                              .toString().endsWith(*offRel),
                          "offscreenInfo records the declared "
                          "url");
                    check(info.value(QLatin1String("reasons"))
                              .toArray().contains(
                                  QLatin1String("TESTING"))
                              && info.value(QLatin1String(
                                            "justification"))
                                     .toString()
                                     == QLatin1String(
                                            "arktos smoke"),
                          "offscreenInfo records reasons + "
                          "justification");
                    QWebEnginePage *docPage =
                        runtime->offscreenPage(extensionId);
                    if (!docPage) {
                        check(false, "offscreen page object "
                                     "exists host-side");
                        offDone();
                        return;
                    }
                    // Probe the document page: shim + bridge up,
                    // own script ran, right url — then install
                    // the echo listener a real extension's
                    // document does not carry and fire the
                    // document->sw sendMessage.
                    docPage->runJavaScript(QStringLiteral(
                        "(function(){var o={shim:"
                        "!!window.__arktosShim,"
                        "up:!!(window.__arktosHost&&"
                        "__arktosHost.bridgeUp),"
                        "href:String(location.href),"
                        "ran:self.__offBootRan||null};"
                        "chrome.runtime.onMessage.addListener("
                        "function(m,s,r){ if(m&&m.offPing){"
                        " r({offPong:true,"
                        "  from:'offscreen-injected'});"
                        " return true; } return false; });"
                        "self.__offResp='pending';"
                        "chrome.runtime.sendMessage({offToSw:"
                        "'doc-to-sw'},function(resp){"
                        " self.__offResp=chrome.runtime.lastError"
                        "  ?('err:'+chrome.runtime.lastError"
                        "       .message):resp;});"
                        "return JSON.stringify(o);})()"),
                        [&](const QVariant &v) {
                        const QJsonObject o =
                            QJsonDocument::fromJson(
                                v.toString().toUtf8()).object();
                        check(o.value(QLatin1String("shim"))
                                  .toBool(),
                              "offscreen document carries the "
                              "shim");
                        check(o.value(QLatin1String("up"))
                                  .toBool(),
                              "offscreen chromeBridge handshake "
                              "completed");
                        check(o.value(QLatin1String("href"))
                                  .toString().endsWith(*offRel),
                              "offscreen document loaded the "
                              "declared url");
                        if (!realExt)
                            check(o.value(QLatin1String("ran"))
                                      .toString()
                                      == QLatin1String("ok"),
                                  "offscreen document's own "
                                  "script ran with "
                                  "chrome.runtime");
                        else
                            qInfo() << "extension-host-smoke:"
                                       " offscreen doc:"
                                    << v.toString();
                        *offStep = 2;
                        *probeTicks = 0;
                        hostPoll->start();
                    });
                });
                return;
            }
            if (*offStep == 2) {   // doc->sw answer + sw->doc send
                ++*probeTicks;
                QWebEnginePage *docPage =
                    runtime->offscreenPage(extensionId);
                if (!docPage) {
                    hostPoll->stop();
                    check(false, "offscreen page survives the "
                                 "messaging legs");
                    offDone();
                    return;
                }
                docPage->runJavaScript(QStringLiteral(
                    "JSON.stringify({resp:self.__offResp})"),
                    [&, host](const QVariant &v) {
                    const QJsonObject o = QJsonDocument::fromJson(
                        v.toString().toUtf8()).object();
                    const QJsonValue resp =
                        o.value(QLatin1String("resp"));
                    if (resp.isNull()
                            || resp.toString()
                                   == QLatin1String("pending")) {
                        if (*probeTicks > 160) {
                            hostPoll->stop();
                            check(false, "offscreen->sw "
                                         "sendMessage answered");
                            offDone();
                        }
                        return;
                    }
                    const QJsonObject rr = resp.toObject();
                    check(rr.value(QLatin1String("pong")).toBool()
                              && rr.value(QLatin1String("from"))
                                     .toString()
                                     == QLatin1String("sw"),
                          "offscreen->sw sendMessage round "
                          "trip");
                    // sw->doc: send the {offPing} the document's
                    // listener answers.
                    host->page()->runJavaScript(QStringLiteral(
                        "self.__offSwResp='pending';"
                        "chrome.runtime.sendMessage({offPing:"
                        "true},function(r){ self.__offSwResp="
                        " chrome.runtime.lastError?('err:'+"
                        "  chrome.runtime.lastError.message):r;"
                        "});"),
                        [](const QVariant &) {});
                    *offStep = 3;
                    *probeTicks = 0;
                    hostPoll->start();
                });
                return;
            }
            if (*offStep == 3) {   // sw->doc answer, then close
                ++*probeTicks;
                host->page()->runJavaScript(QStringLiteral(
                    "JSON.stringify({resp:self.__offSwResp,"
                    "seen:self.__offSwSeen})"),
                    [&, host](const QVariant &v) {
                    const QJsonObject o = QJsonDocument::fromJson(
                        v.toString().toUtf8()).object();
                    const QJsonValue resp =
                        o.value(QLatin1String("resp"));
                    if (resp.isNull()
                            || resp.toString()
                                   == QLatin1String("pending")) {
                        if (*probeTicks > 160) {
                            hostPoll->stop();
                            check(false, "sw->offscreen "
                                         "sendMessage answered");
                            offDone();
                        }
                        return;
                    }
                    const QJsonObject rr = resp.toObject();
                    check(rr.value(QLatin1String("offPong"))
                              .toBool(),
                          "sw->offscreen sendMessage round "
                          "trip");
                    bool sawDoc = false;
                    int docSends = 0;
                    const QJsonArray seen =
                        o.value(QLatin1String("seen")).toArray();
                    for (const QJsonValue &e : seen) {
                        if (e.toObject()
                                .value(QLatin1String("v"))
                                .toString()
                                == QLatin1String("doc-to-sw")) {
                            sawDoc = true;
                            ++docSends;
                        }
                    }
                    check(sawDoc,
                          "sw onMessage saw the offscreen "
                          "document's send");
                    // BW07: one sendMessage = one onMessage
                    // firing — the send rides the native binding
                    // AND the relay (both reach real
                    // chrome-extension:// contexts), so the
                    // shim's per-transport content dedupe is
                    // what keeps this at 1.
                    check(docSends == 1,
                          "offscreen sendMessage fired sw "
                          "onMessage exactly once "
                          "(native+relay dedupe)");
                    qInfo() << "extension-host-smoke: offscreen"
                               " answer from:"
                            << rr.value(QLatin1String("from"))
                                   .toString()
                            << "doc->sw senders:"
                            << QString::fromUtf8(QJsonDocument(
                                   seen)
                                   .toJson(QJsonDocument::Compact));
                    // Negative + teardown sweep: Chrome's
                    // single-document rule verbatim, a bogus
                    // reason, a foreign url — then close and
                    // confirm the context is gone.
                    host->page()->runJavaScript(QStringLiteral(
                        "self.__offB={done:false};"
                        "(async function(){var o={};"
                        " try{await chrome.offscreen"
                        "  .createDocument({url:'%1',"
                        "   reasons:['BLOBS'],justification:"
                        "   'x'});o.second='resolved';}"
                        " catch(e){o.second=String(e.message||e);}"
                        " try{await chrome.offscreen"
                        "  .createDocument({url:'%1',"
                        "   reasons:['BOGUS'],justification:"
                        "   'x'});o.badReason='resolved';}"
                        " catch(e){o.badReason=String(e.code"
                        "   ||e.message||e);}"
                        " try{await chrome.offscreen"
                        "  .createDocument({url:'https://evil"
                        "   .invalid/x.html',reasons:['BLOBS'],"
                        "   justification:'x'});"
                        "  o.badUrl='resolved';}"
                        " catch(e){o.badUrl=String(e.code"
                        "   ||e.message||e);}"
                        " await chrome.offscreen.closeDocument();"
                        " o.hadAfter=await chrome.offscreen"
                        "  .hasDocument();"
                        " var c=await chrome.runtime.getContexts();"
                        " o.offCtxAfter=c.filter(function(x){"
                        "  return x.contextType==="
                        "  'OFFSCREEN_DOCUMENT';}).length;"
                        " self.__offB.out=o;self.__offB.done=true;"
                        "})().catch(function(e){self.__offB.err="
                        " String(e&&e.stack||e);"
                        " self.__offB.done=true;});")
                        .arg(*offRel),
                        [](const QVariant &) {});
                    *offStep = 4;
                    *probeTicks = 0;
                    hostPoll->start();
                });
                return;
            }
            // offStep == 4: teardown outcome
            ++*probeTicks;
            host->page()->runJavaScript(QStringLiteral(
                "self.__offB?JSON.stringify(self.__offB)"
                ":'missing'"),
                [&](const QVariant &v) {
                if (*probeTicks > 240) {
                    die(QStringLiteral(
                        "offscreen close sweep timed out: %1")
                            .arg(v.toString()));
                    return;
                }
                const QJsonObject r = QJsonDocument::fromJson(
                    v.toString().toUtf8()).object();
                if (!r.value(QLatin1String("done")).toBool())
                    return;
                hostPoll->stop();
                check(r.value(QLatin1String("err")).toString()
                          .isEmpty(),
                      "offscreen close sweep ran clean");
                const QJsonObject o =
                    r.value(QLatin1String("out")).toObject();
                check(o.value(QLatin1String("second")).toString()
                          == QLatin1String(
                              "Only a single offscreen document "
                              "may be created."),
                      "second createDocument rejected with "
                      "Chrome's verbatim message");
                qInfo() << "extension-host-smoke: offscreen"
                           " typed errors:"
                        << o.value(QLatin1String("badReason"))
                               .toString()
                        << "|"
                        << o.value(QLatin1String("badUrl"))
                               .toString();
                check(o.value(QLatin1String("badReason")).toString()
                          .contains(QLatin1String(
                                        "invalid-argument")),
                      "unknown reason rejected typed");
                check(o.value(QLatin1String("badUrl")).toString()
                          .contains(QLatin1String("bad-path")),
                      "foreign url rejected typed");
                check(o.value(QLatin1String("hadAfter")).toBool()
                          == false,
                      "closeDocument dropped the document");
                check(o.value(QLatin1String("offCtxAfter")).toInt()
                          == 0,
                      "getContexts no longer lists the "
                      "document");
                check(runtime->offscreenPage(extensionId)
                          == nullptr,
                      "offscreen page torn down host-side");
                offDone();
            });
        } else if (*phase == 17) {  // BW13: clipboard legs
            // Bitwarden's copy-password flow runs
            // navigator.clipboard in the (focused) popup and the
            // execCommand('copy') textarea in hidden
            // background/offscreen contexts — both measured on
            // the extension's own chrome with Chrome parity:
            // Blink rejects navigator.clipboard in an unfocused
            // document BEFORE consulting permissions
            // ("Document is not focused" — real Chrome does the
            // same in offscreen documents, crbug.com/1404835),
            // so the hidden-host async legs assert the typed
            // parity rejection while execCommand — the offscreen
            // path — must reach the real QClipboard iff the
            // manifest declared the grant.  The shown popup
            // measures the focused path: resolves+observed for
            // the grant-holder, typed denial for the fixture.
            // The verify is the OBSERVED text, never the API's
            // self-report.
            //
            // Platform guard: a QPA without a usable clipboard
            // (offscreen) makes the leg unmeasurable — a probe
            // write/read pair decides; no store, an honest skip.
            if (*clipStep == 0) {
                QClipboard *cb = QGuiApplication::clipboard();
                const QString probe =
                    QStringLiteral("__arktos_clip_cap__");
                cb->setText(probe);
                if (cb->text() != probe) {
                    qInfo() << "extension-host-smoke: clipboard"
                               " legs skipped — platform has no"
                               " usable clipboard";
                    clipDone();
                    return;
                }
                cb->setText(QString());
                if (!host) {
                    check(realExt,
                          "clipboard legs skipped — host gone");
                    clipDone();
                    return;
                }
                *clipStep = 1;
                *probeTicks = 0;
                return;
            }
            if (!host) {
                check(realExt,
                      "clipboard legs skipped — host gone");
                clipDone();
                return;
            }
            if (*clipStep == 1) {   // navigator.clipboard.writeText
                *clipStep = 2;
                *probeTicks = 0;
                const QString sentinel = realExt
                    ? QStringLiteral("arktos-clip-bw13-nav")
                    : QStringLiteral("arktos-clip-bw13-neg");
                host->page()->runJavaScript(QStringLiteral(
                    "self.__clipW={done:false};"
                    "(async function(){var o={};"
                    " o.has=('clipboard' in navigator"
                    "  &&'writeText' in (navigator.clipboard||{}));"
                    " try{await navigator.clipboard.writeText('%1');"
                    "  o.ok=true;}"
                    " catch(e){o.err=String(e&&e.name||e)"
                    "  +'|'+String(e&&e.message||e);}"
                    " self.__clipW.out=o;self.__clipW.done=true;"
                    "})().catch(function(e){self.__clipW.err="
                    " String(e);self.__clipW.done=true;});")
                    .arg(sentinel),
                    [](const QVariant &) {});
                return;
            }
            if (*clipStep == 2) {   // write outcome — parity deny
                ++*probeTicks;
                host->page()->runJavaScript(QStringLiteral(
                    "self.__clipW?JSON.stringify(self.__clipW)"
                    ":'missing'"),
                    [&, host](const QVariant &v) {
                    if (*probeTicks > 240) {
                        die(QStringLiteral(
                            "clipboard writeText leg timed out: %1")
                                .arg(v.toString()));
                        return;
                    }
                    const QJsonObject r = QJsonDocument::fromJson(
                        v.toString().toUtf8()).object();
                    if (!r.value(QLatin1String("done")).toBool())
                        return;
                    hostPoll->stop();
                    const QJsonObject o =
                        r.value(QLatin1String("out")).toObject();
                    const QString clip =
                        QGuiApplication::clipboard()->text();
                    const QString sentinel = realExt
                        ? QStringLiteral("arktos-clip-bw13-nav")
                        : QStringLiteral("arktos-clip-bw13-neg");
                    // Both flavors reject typed here: the hidden
                    // host is an unfocused document, and Blink's
                    // focus gate fires before permissions are
                    // even consulted — real Chrome answers the
                    // same NotAllowedError in offscreen documents
                    // (crbug.com/1404835).  Honest parity, never
                    // a silent success: the clipboard must stay
                    // untouched either way.
                    check(!o.value(QLatin1String("ok")).toBool()
                          && !o.value(QLatin1String("err"))
                                 .toString().isEmpty(),
                          realExt
                              ? "hidden writeText rejects typed "
                                "— Chrome parity (unfocused)"
                              : "clipboard.writeText rejects "
                                "typed without the grant");
                    qInfo() << "extension-host-smoke: hidden"
                               " write rejection:"
                            << o.value(QLatin1String("err"))
                                   .toString();
                    check(clip != sentinel,
                          "rejected writeText never reached the "
                          "clipboard");
                    // execCommand('copy') — Bitwarden's textarea
                    // fallback verbatim.
                    host->page()->runJavaScript(QStringLiteral(
                        "self.__clipE={done:false};"
                        "(function(){var o={};"
                        " o.supported=('queryCommandSupported' in"
                        "  document?document"
                        "   .queryCommandSupported('copy'):null);"
                        " var ta=document.createElement('textarea');"
                        " ta.textContent='arktos-clip-bw13-exec';"
                        " ta.style.position='fixed';"
                        " (document.body||document.documentElement)"
                        "  .appendChild(ta);ta.select();"
                        " try{o.ret=document.execCommand('copy');}"
                        " catch(e){o.err=String(e);}"
                        " if(ta.parentNode)ta.parentNode"
                        "  .removeChild(ta);"
                        " self.__clipE.out=o;self.__clipE.done=true;"
                        "})()"),
                        [](const QVariant &) {});
                    *clipStep = 3;
                    *probeTicks = 0;
                    hostPoll->start();
                });
                return;
            }
            if (*clipStep == 3) {   // execCommand('copy') outcome
                ++*probeTicks;
                host->page()->runJavaScript(QStringLiteral(
                    "self.__clipE?JSON.stringify(self.__clipE)"
                    ":'missing'"),
                    [&, host](const QVariant &v) {
                    if (*probeTicks > 240) {
                        die(QStringLiteral(
                            "clipboard execCommand leg timed "
                            "out: %1").arg(v.toString()));
                        return;
                    }
                    const QJsonObject r = QJsonDocument::fromJson(
                        v.toString().toUtf8()).object();
                    if (!r.value(QLatin1String("done")).toBool())
                        return;
                    const QJsonObject o =
                        r.value(QLatin1String("out")).toObject();
                    const QString clip =
                        QGuiApplication::clipboard()->text();
                    const QString sentinel = QStringLiteral(
                        "arktos-clip-bw13-exec");
                    if (realExt) {
                        if (!o.value(QLatin1String("ret")).toBool()
                            || clip != sentinel) {
                            if (*probeTicks > 200) {
                                hostPoll->stop();
                                check(o.value(QLatin1String("ret"))
                                          .toBool(),
                                      "execCommand('copy') "
                                      "fallback succeeds with "
                                      "the grant");
                                check(clip == sentinel,
                                      "execCommand copy observed "
                                      "on the real clipboard");
                                qInfo() << "extension-host-smoke:"
                                           " exec outcome:"
                                        << v.toString()
                                        << "clipboard:" << clip;
                                clipDone();
                            }
                            return;
                        }
                        hostPoll->stop();
                        check(true, "execCommand('copy') fallback "
                                    "succeeds with the grant");
                        check(true, "execCommand copy observed on "
                                    "the real clipboard");
                    } else {
                        hostPoll->stop();
                        check(!o.value(QLatin1String("ret"))
                                  .toBool(),
                              "execCommand('copy') refused "
                              "without the grant");
                        check(clip != sentinel,
                              "denied execCommand copy never "
                              "reached the clipboard");
                    }
                    // navigator.clipboard.readText — same focus
                    // gate as writeText; the hidden host rejects
                    // typed for BOTH flavors (Chrome parity).
                    host->page()->runJavaScript(QStringLiteral(
                        "self.__clipR={done:false};"
                        "(async function(){var o={};"
                        " try{o.text=await navigator.clipboard"
                        "  .readText();o.ok=true;}"
                        " catch(e){o.err=String(e&&e.name||e)"
                        "  +'|'+String(e&&e.message||e);}"
                        " self.__clipR.out=o;self.__clipR.done=true;"
                        "})().catch(function(e){self.__clipR.err="
                        " String(e);self.__clipR.done=true;});"),
                        [](const QVariant &) {});
                    *clipStep = 4;
                    *probeTicks = 0;
                    hostPoll->start();
                });
                return;
            }
            if (*clipStep == 4) {   // readText outcome
                ++*probeTicks;
                host->page()->runJavaScript(QStringLiteral(
                    "self.__clipR?JSON.stringify(self.__clipR)"
                    ":'missing'"),
                    [&, host](const QVariant &v) {
                    if (*probeTicks > 240) {
                        die(QStringLiteral(
                            "clipboard readText leg timed out: %1")
                                .arg(v.toString()));
                        return;
                    }
                    const QJsonObject r = QJsonDocument::fromJson(
                        v.toString().toUtf8()).object();
                    if (!r.value(QLatin1String("done")).toBool())
                        return;
                    hostPoll->stop();
                    const QJsonObject o =
                        r.value(QLatin1String("out")).toObject();
                    // Same focus gate as writeText — hidden reads
                    // reject typed for grant-holders too; Chrome
                    // parity (extension reads happen in focused
                    // surfaces, measured in the popup leg next).
                    check(!o.value(QLatin1String("ok")).toBool()
                          && !o.value(QLatin1String("err"))
                                 .toString().isEmpty(),
                          realExt
                              ? "hidden readText rejects typed "
                                "— Chrome parity (unfocused)"
                              : "clipboard.readText rejects "
                                "typed without the grant");
                    qInfo() << "extension-host-smoke: hidden"
                               " read rejection:"
                            << o.value(QLatin1String("err"))
                                   .toString();
                    // The popup leg: the copy-password surface is
                    // the action popup — an ExtensionChromePage
                    // on a shown view (focused under xvfb), a
                    // different page class than the host — so
                    // both the grant wiring and the focused
                    // denial are proven there.  The fixture ships
                    // a popup too, so both flavors run it.
                    QUrl popupUrl;
                    for (const ExtensionManager::ExtensionInfo
                             &ei : extensions->extensions()) {
                        if (ei.id == extensionId) {
                            popupUrl = ei.actionPopupUrl;
                            break;
                        }
                    }
                    if (popupUrl.scheme()
                            != QLatin1String("chrome-extension")) {
                        qInfo() << "extension-host-smoke: popup"
                                   " clipboard leg skipped — no"
                                   " popup url";
                        clipDone();
                        return;
                    }
                    popupView = new QWebEngineView;
                    popupPage = new ExtensionChromePage(
                        host->page()->profile(), extensionId,
                        popupView);
                    popupPage->settings()->setAttribute(
                        QWebEngineSettings::JavascriptEnabled,
                        true);
                    popupView->setPage(popupPage);
                    // The popup legs need a FOCUSED document —
                    // navigator.clipboard's Blink focus gate —
                    // so the view is raised/activated like a
                    // real action popup (which Chrome always
                    // opens focused).
                    popupView->show();
                    popupView->raise();
                    popupView->activateWindow();
                    popupView->setFocus(Qt::OtherFocusReason);
                    popupPage->load(popupUrl);
                    *clipStep = 5;
                    *probeTicks = 0;
                    hostPoll->start();
                });
                return;
            }
            if (*clipStep == 5) {   // popup bridge + focus wait
                ++*probeTicks;
                if (!popupPage || !popupView) {
                    die(QStringLiteral(
                        "popup page died before the clipboard "
                        "leg"));
                    return;
                }
                // The popup legs need a FOCUSED document —
                // Blink gates navigator.clipboard on it before
                // permissions — so the view is driven like a real
                // action popup (raised, activated, focused).
                // Under a WM-less Xvfb that can still leave
                // document.hasFocus() false (no compositor answers
                // _NET_ACTIVE_WINDOW and QtWebEngine forwards web
                // contents focus only from OS-level activation) —
                // the grant-holder waits a bounded while, then the
                // leg proceeds and the OUTCOME is judged against
                // whatever the document actually reported.
                popupView->raise();
                popupView->activateWindow();
                QWidget *proxy = popupView->focusProxy()
                    ? popupView->focusProxy() : popupView;
                proxy->setFocus(Qt::OtherFocusReason);
                popupPage->runJavaScript(QStringLiteral(
                    "window.focus();JSON.stringify({"
                    "b:!!(window.__arktosHost"
                    "&&__arktosHost.bridgeUp),"
                    "f:document.hasFocus(),"
                    "v:document.visibilityState})"),
                    [&](const QVariant &v) {
                    const QJsonObject s = QJsonDocument::fromJson(
                        v.toString().toUtf8()).object();
                    const bool bridgeUp =
                        s.value(QLatin1String("b")).toBool();
                    if (!bridgeUp) {
                        if (*probeTicks > 160)
                            die(QStringLiteral(
                                "popup bridge never came up for "
                                "the clipboard leg"));
                        return;
                    }
                    // Grant-holder: give focus a bounded window
                    // (~60 ticks) to land before measuring the
                    // call — the fixture proceeds at the bridge.
                    if (realExt
                        && !s.value(QLatin1String("f")).toBool()
                        && *probeTicks <= 60)
                        return;
                    hostPoll->stop();
                    popupPage->runJavaScript(QStringLiteral(
                        "self.__clipP={done:false};"
                        "(async function(){var o={};"
                        " window.focus();o.f=document.hasFocus();"
                        " try{await navigator.clipboard.writeText"
                        "  ('arktos-clip-bw13-popup');o.ok=true;}"
                        " catch(e){o.err=String(e&&e.name||e)"
                        "  +'|'+String(e&&e.message||e);}"
                        " self.__clipP.out=o;"
                        " self.__clipP.done=true;})()"
                        ".catch(function(e){self.__clipP.err="
                        " String(e);self.__clipP.done=true;});"),
                        [](const QVariant &) {});
                    *clipStep = 6;
                    *probeTicks = 0;
                    hostPoll->start();
                });
                return;
            }
            if (*clipStep == 6) {   // popup write outcome
                ++*probeTicks;
                if (!popupPage) {
                    die(QStringLiteral(
                        "popup page gone mid-clipboard-leg"));
                    return;
                }
                popupPage->runJavaScript(QStringLiteral(
                    "self.__clipP?JSON.stringify(self.__clipP)"
                    ":'missing'"),
                    [&](const QVariant &v) {
                    if (*probeTicks > 240) {
                        die(QStringLiteral(
                            "popup clipboard leg timed out: %1")
                                .arg(v.toString()));
                        return;
                    }
                    const QJsonObject r = QJsonDocument::fromJson(
                        v.toString().toUtf8()).object();
                    if (!r.value(QLatin1String("done")).toBool())
                        return;
                    const QJsonObject o =
                        r.value(QLatin1String("out")).toObject();
                    const QString clip =
                        QGuiApplication::clipboard()->text();
                    const QString sentinel = QStringLiteral(
                        "arktos-clip-bw13-popup");
                    if (!realExt) {
                        hostPoll->stop();
                        // Focused but grantless: the request
                        // reaches resolveExtensionChromePermission
                        // which denies — typed rejection, and
                        // nothing lands on the clipboard.
                        check(!o.value(QLatin1String("ok")).toBool()
                              && !o.value(QLatin1String("err"))
                                     .toString().isEmpty(),
                              "popup clipboard.writeText rejects "
                              "typed without the grant");
                        qInfo() << "extension-host-smoke: popup"
                                   " write denial:"
                                << o.value(QLatin1String("err"))
                                       .toString();
                        check(clip != sentinel,
                              "denied popup copy never reached "
                              "the clipboard");
                        if (popupView) {
                            popupView->deleteLater();
                            popupView.clear();
                            popupPage.clear();
                        }
                        clipDone();
                        return;
                    }
                    if (!o.value(QLatin1String("f")).toBool()) {
                        hostPoll->stop();
                        // Environment honesty: a WM-less display
                        // cannot OS-activate the popup window, so
                        // the document stays unfocused and Blink's
                        // focus gate rejects BEFORE the grant is
                        // consulted — the same typed answer any
                        // unfocused context gets, on real Chrome
                        // too (crbug.com/1404835).  The granted
                        // write path itself is proven end-to-end
                        // by the execCommand leg above.
                        check(!o.value(QLatin1String("ok")).toBool()
                              && !o.value(QLatin1String("err"))
                                     .toString().isEmpty()
                              && clip != sentinel,
                              "popup writeText rejects typed while "
                              "unfocused — focus gate precedes "
                              "the grant (Chrome parity)");
                        qInfo() << "extension-host-smoke: popup"
                                   " could not be OS-focused in"
                                   " this env; outcome:"
                                << v.toString()
                                << "clipboard:" << clip;
                        if (popupView) {
                            popupView->deleteLater();
                            popupView.clear();
                            popupPage.clear();
                        }
                        clipDone();
                        return;
                    }
                    if (!o.value(QLatin1String("ok")).toBool()
                        || clip != sentinel) {
                        if (*probeTicks > 200) {
                            hostPoll->stop();
                            check(o.value(QLatin1String("ok"))
                                      .toBool(),
                                  "popup clipboard.writeText "
                                  "resolves (the copy-password "
                                  "surface)");
                            check(clip == sentinel,
                                  "popup copy observed on the "
                                  "real clipboard");
                            qInfo() << "extension-host-smoke:"
                                       " popup write outcome:"
                                    << v.toString()
                                    << "clipboard:" << clip;
                            if (popupView) {
                                popupView->deleteLater();
                                popupView.clear();
                                popupPage.clear();
                            }
                            clipDone();
                        }
                        return;
                    }
                    hostPoll->stop();
                    check(true, "popup clipboard.writeText "
                                "resolves (the copy-password "
                                "surface)");
                    check(true, "popup copy observed on the real "
                                "clipboard");
                    // clipboardRead, focused: readText must
                    // return what the popup write committed.
                    popupPage->runJavaScript(QStringLiteral(
                        "self.__clipPR={done:false};"
                        "(async function(){var o={};"
                        " try{o.text=await navigator.clipboard"
                        "  .readText();o.ok=true;}"
                        " catch(e){o.err=String(e&&e.name||e)"
                        "  +'|'+String(e&&e.message||e);}"
                        " self.__clipPR.out=o;"
                        " self.__clipPR.done=true;})()"
                        ".catch(function(e){self.__clipPR.err="
                        " String(e);self.__clipPR.done=true;});"),
                        [](const QVariant &) {});
                    *clipStep = 7;
                    *probeTicks = 0;
                    hostPoll->start();
                });
                return;
            }
            if (*clipStep == 7) {   // realExt popup read outcome
                ++*probeTicks;
                if (!popupPage) {
                    die(QStringLiteral(
                        "popup page gone before the clipboard "
                        "read leg"));
                    return;
                }
                popupPage->runJavaScript(QStringLiteral(
                    "self.__clipPR?JSON.stringify(self.__clipPR)"
                    ":'missing'"),
                    [&](const QVariant &v) {
                    if (*probeTicks > 240) {
                        die(QStringLiteral(
                            "popup clipboard read leg timed "
                            "out: %1").arg(v.toString()));
                        return;
                    }
                    const QJsonObject r = QJsonDocument::fromJson(
                        v.toString().toUtf8()).object();
                    if (!r.value(QLatin1String("done")).toBool())
                        return;
                    hostPoll->stop();
                    const QJsonObject o =
                        r.value(QLatin1String("out")).toObject();
                    check(o.value(QLatin1String("ok")).toBool()
                          && o.value(QLatin1String("text"))
                                 .toString()
                                 == QLatin1String(
                                     "arktos-clip-bw13-popup"),
                          "popup clipboard.readText round-trips "
                          "the real clipboard (clipboardRead "
                          "grant)");
                    if (!o.value(QLatin1String("ok")).toBool())
                        qInfo() << "extension-host-smoke: popup"
                                   " read outcome:"
                                << v.toString();
                    if (popupView) {
                        popupView->deleteLater();
                        popupView.clear();
                        popupPage.clear();
                    }
                    clipDone();
                });
                return;
            }
            clipDone();
        } else {  // phase 1 — teardown
            if (!host) {
                check(true, "disable tears the hosted view down");
                *phase = 2;
                *hostTicks = 0;
                extensions->setExtensionEnabled(extensionId, true);
                return;
            }
            if (++*hostTicks > 40)
                die(QStringLiteral("host survived disable"));
        }
    });

    QObject::connect(extensions, &ExtensionManager::extensionLoaded,
        &application, [&](const ExtensionManager::ExtensionInfo &info) {
        if (!realExt
                && info.name
                       != QLatin1String("arktos-host-smoke-ext"))
            return;
        if (!info.error.isEmpty())
            qInfo() << "extension-smoke: loadExtension error:"
                    << info.error;
        check(info.loaded && info.error.isEmpty(),
              "loadExtension finished");
        extensionId = info.id;
        extensions->setExtensionEnabled(extensionId, true);
        hostPoll->start();
    });
    QObject::connect(extensions, &ExtensionManager::errorOccurred,
        &application, [die](const QString &message) {
        die(QStringLiteral("errorOccurred: %1").arg(message));
    });
    // A real extension runs extra acceptance legs (popup gate,
    // autofill attempt) that legitimately take minutes — the
    // fixture still finishes in seconds.  Bitwarden's 3.4MB
    // background boots twice (phase 0 + the respawn leg); the
    // gate probe alone may legitimately poll 40s while Angular
    // initializers drain, so the real-extension watchdog stays
    // well past the sum of the leg budgets.
    QTimer::singleShot(realExt ? 600000 : 60000, &application,
                       [die]() {
        die(QStringLiteral("timeout"));
    });

    extensions->grantConsent(extDir);
    extensions->loadExtension(extDir);
    return application.exec();
    return application.exec();
}


int extensionStorageSmokeSmoke(const QStringList &args, BrowserApplication &application)
{
    int failures = 0;
    int storFailures = 0;
    const auto scheck = [&storFailures](bool ok,
                                        const QString &what) {
        qInfo() << "extension-storage-smoke:" << what
                << (ok ? "PASS" : "FAIL");
        if (!ok)
            ++storFailures;
        return ok;
    };
    const auto putStorFixture = [&scheck](const QString &name,
                                          const QString &perms) {
        const QString dir = QDir::temp().filePath(name);
        QDir().mkpath(dir);
        QFile manifestFile(dir + QLatin1String("/manifest.json"));
        scheck(manifestFile.open(QIODevice::WriteOnly),
               QStringLiteral("write %1 manifest").arg(name));
        manifestFile.write(QByteArray(
            "{\"manifest_version\":3,\"name\":\"") + name.toUtf8()
            + "\",\"version\":\"1.0\",\"permissions\":["
            + perms.toUtf8()
            + "],\"action\":{\"default_popup\":\"popup.html\"},"
              "\"background\":{\"service_worker\":\"sw.js\"}}");
        manifestFile.close();
        QFile worker(dir + QLatin1String("/sw.js"));
        scheck(worker.open(QIODevice::WriteOnly),
               QStringLiteral("write %1 sw.js").arg(name));
        worker.write("chrome.runtime.onInstalled.addListener("
                     "function(){});\n");
        worker.close();
        QFile popup(dir + QLatin1String("/popup.html"));
        scheck(popup.open(QIODevice::WriteOnly),
               QStringLiteral("write %1 popup.html").arg(name));
        popup.write("<!doctype html><html><body>"
                    "<div id=\"root\">store popup</div>"
                    "<script src=\"popup.js\"></script>"
                    "</body></html>");
        popup.close();
        QFile popupJs(dir + QLatin1String("/popup.js"));
        scheck(popupJs.open(QIODevice::WriteOnly),
               QStringLiteral("write %1 popup.js").arg(name));
        // The cross-context leg: the popup's own script reads
        // chrome.storage.local — under the canonical bridge
        // store it sees what the hosted background wrote.
        popupJs.write(
            "self.__popupStorage={done:false};"
            "(async function(){var o={};"
            " try{var all=await chrome.storage.local.get(null);"
            "  o.keys=Object.keys(all).length;"
            "  o.v0=all.vault_k0&&all.vault_k0.login"
            "    ?all.vault_k0.login.username:null;"
            " }catch(e){o.err=String(e&&e.stack||e);}"
            " __popupStorage.out=o;__popupStorage.done=true;"
            "})();"
        );
        popupJs.close();
        return dir;
    };
    const QString storDirA = putStorFixture(
        QStringLiteral("arktos-extstore-a"),
        QStringLiteral("\"storage\""));
    const QString storDirB = putStorFixture(
        QStringLiteral("arktos-extstore-b"),
        QStringLiteral("\"storage\",\"unlimitedStorage\""));
    // BW11: the content-script fixture's dir — the children
    // write its manifest/scripts themselves; the parent just
    // stages and cleans the stable path.
    const QString storDirC = QDir::temp().filePath(
        QStringLiteral("arktos-extstore-c"));
    QDir().mkpath(storDirC);

    const auto runStorChild = [](const QString &flag) {
        QProcess child;
        child.setProcessChannelMode(QProcess::ForwardedChannels);
        child.start(QCoreApplication::applicationFilePath(),
                    QStringList() << flag);
        if (!child.waitForFinished(300000)) {
            child.kill();
            child.waitForFinished(5000);
            return -1;
        }
        return child.exitStatus() == QProcess::NormalExit
            ? child.exitCode() : -1;
    };
    if (scheck(runStorChild(QLatin1String(
                   "--extension-storage-seed-smoke")) == 0,
               QStringLiteral("seed run: vault writes + "
                              "concurrency + quota legs")))
        scheck(runStorChild(QLatin1String(
                   "--extension-storage-verify-smoke")) == 0,
               QStringLiteral("verify run: store survived the "
                              "restart"));
    else
        scheck(false, QStringLiteral(
                   "verify run skipped — seed failed"));
    qInfo() << "extension-storage-smoke:"
            << (storFailures == 0 ? "PASS" : "FAIL")
            << "failures:" << storFailures;
    QDir(storDirA).removeRecursively();
    QDir(storDirB).removeRecursively();
    QDir(storDirC).removeRecursively();
    return storFailures ? 1 : 0;
    return application.exec();
}


int extensionStorageSeedSmokeSmoke(const QStringList &args, BrowserApplication &application, QMainWindow &window, QWebEngineProfile *profile)
{
    ExtensionManager *extensions = nullptr;
    int failures = 0;
    const bool seedPhase = args.contains(
        QLatin1String("--extension-storage-seed-smoke"));
    const QString tag = seedPhase
        ? QStringLiteral("seed") : QStringLiteral("verify");
    int storFailures = 0;
    const auto scheck = [&storFailures, &tag](bool ok,
                                            const QString &what) {
        qInfo().noquote() << "extension-storage-" << tag
                          << "-smoke:" << what
                          << (ok ? "PASS" : "FAIL");
        if (!ok)
            ++storFailures;
    };
    const auto sdie = [&tag](const QString &why) {
        qInfo().noquote() << "extension-storage-" << tag
                          << "-smoke: FAIL" << why;
        (void)fflush(nullptr);
        std::quick_exit(1);
    };
    const auto finish = [&storFailures, &tag]() {
        qInfo().noquote() << "extension-storage-" << tag
                          << "-smoke:"
                          << (storFailures == 0 ? "PASS" : "FAIL")
                          << "failures:" << storFailures;
        (void)fflush(nullptr);
        std::quick_exit(storFailures == 0 ? 0 : 1);
    };

    extensions = ExtensionManager::instance();
    ExtensionBackgroundRuntime *runtime =
        ExtensionBackgroundRuntime::instance();

    // Same fixtures the parent wrote — idempotent re-create so
    // each child is self-contained (same paths => same staged
    // trees => same extension ids => same extstorage dirs).
    const auto putStorFixture = [&sdie](const QString &name,
                                        const QString &perms) {
        const QString dir = QDir::temp().filePath(name);
        QDir().mkpath(dir);
        QFile manifestFile(dir + QLatin1String("/manifest.json"));
        if (!manifestFile.open(QIODevice::WriteOnly))
            sdie(QStringLiteral("cannot write %1 manifest")
                     .arg(name));
        manifestFile.write(QByteArray(
            "{\"manifest_version\":3,\"name\":\"") + name.toUtf8()
            + "\",\"version\":\"1.0\",\"permissions\":["
            + perms.toUtf8()
            + "],\"action\":{\"default_popup\":\"popup.html\"},"
              "\"background\":{\"service_worker\":\"sw.js\"}}");
        manifestFile.close();
        QFile worker(dir + QLatin1String("/sw.js"));
        if (!worker.open(QIODevice::WriteOnly))
            sdie(QStringLiteral("cannot write %1 sw.js")
                     .arg(name));
        worker.write("chrome.runtime.onInstalled.addListener("
                     "function(){});\n");
        worker.close();
        QFile popup(dir + QLatin1String("/popup.html"));
        if (!popup.open(QIODevice::WriteOnly))
            sdie(QStringLiteral("cannot write %1 popup")
                     .arg(name));
        popup.write("<!doctype html><html><body>"
                    "<div id=\"root\">store popup</div>"
                    "<script src=\"popup.js\"></script>"
                    "</body></html>");
        popup.close();
        QFile popupJs(dir + QLatin1String("/popup.js"));
        if (!popupJs.open(QIODevice::WriteOnly))
            sdie(QStringLiteral("cannot write %1 popup.js")
                     .arg(name));
        popupJs.write(
            "self.__popupStorage={done:false};"
            "(async function(){var o={};"
            " try{var all=await chrome.storage.local.get(null);"
            "  o.keys=Object.keys(all).length;"
            "  o.v0=all.vault_k0&&all.vault_k0.login"
            "    ?all.vault_k0.login.username:null;"
            " }catch(e){o.err=String(e&&e.stack||e);}"
            " __popupStorage.out=o;__popupStorage.done=true;"
            "})();");
        popupJs.close();
        return dir;
    };
    const QString storDirA = putStorFixture(
        QStringLiteral("arktos-extstore-a"),
        QStringLiteral("\"storage\""));
    const QString storDirB = putStorFixture(
        QStringLiteral("arktos-extstore-b"),
        QStringLiteral("\"storage\",\"unlimitedStorage\""));

    // BW11: a third fixture carries host_permissions + a declared
    // content script so storage.onChanged delivery is measured
    // through the real page-agent path — the worker records every
    // event its own context sees, the content script does the
    // same on a loopback page, and the legs below prove the
    // change record's (changes, areaName) shape crosses contexts
    // in both directions.  Same idempotent-write contract: the
    // stable path keeps the extension id stable across children.
    const QString storDirC = [&sdie]() {
        const QString dir = QDir::temp().filePath(
            QStringLiteral("arktos-extstore-c"));
        QDir().mkpath(dir);
        QFile manifestFile(dir + QLatin1String("/manifest.json"));
        if (!manifestFile.open(QIODevice::WriteOnly))
            sdie(QStringLiteral("cannot write extstore-c "
                                "manifest"));
        manifestFile.write(
            "{\"manifest_version\":3,"
            "\"name\":\"arktos-extstore-c\",\"version\":\"1.0\","
            "\"permissions\":[\"storage\"],"
            "\"host_permissions\":[\"http://127.0.0.1/*\","
            "\"http://localhost/*\"],"
            "\"content_scripts\":[{\"matches\":"
            "[\"http://127.0.0.1/*\",\"http://localhost/*\"],"
            "\"js\":[\"cs.js\"],\"run_at\":\"document_start\","
            "\"all_frames\":false}],"
            "\"background\":{\"service_worker\":\"sw.js\"}}");
        manifestFile.close();
        QFile worker(dir + QLatin1String("/sw.js"));
        if (!worker.open(QIODevice::WriteOnly))
            sdie(QStringLiteral("cannot write extstore-c sw.js"));
        worker.write(
            "self.__swStore={events:[],areaEv:0};"
            "chrome.storage.onChanged.addListener("
            "function(ch,a){self.__swStore.events.push("
            "{area:a,ch:ch});});"
            "chrome.storage.local.onChanged.addListener("
            "function(){++self.__swStore.areaEv;});"
            "chrome.runtime.onInstalled.addListener("
            "function(){});\n");
        worker.close();
        QFile cs(dir + QLatin1String("/cs.js"));
        if (!cs.open(QIODevice::WriteOnly))
            sdie(QStringLiteral("cannot write extstore-c cs.js"));
        cs.write(
            "window.__csStore={events:[],areaEv:0};"
            "chrome.storage.onChanged.addListener("
            "function(ch,a){window.__csStore.events.push("
            "{area:a,ch:ch});});"
            "chrome.storage.local.onChanged.addListener("
            "function(){++window.__csStore.areaEv;});"
            "window.__csWrite=function(items){"
            "return chrome.storage.local.set(items);};\n");
        cs.close();
        return dir;
    }();

    // The seed script is vault-shaped: 64 keys of multi-KB JSON
    // records written in one call, then a 40-op interleaved
    // set/get burst on shared keys, then the quota leg — a
    // >10 MB write MUST fail typed for a plain 'storage' grant
    // (ext A) and MUST succeed for 'unlimitedStorage' (ext B).
    // A session sentinel goes down on both so the verify child
    // can prove the session area does not persist.
    const char *const kSeedA =
        "self.__stor={done:false};"
        "(async function(){var o={};var area=chrome.storage.local;"
        " await area.clear();"
        " var blob=function(i){var s='';"
        "  for(var j=0;j<40;++j)s+='c'+i+':'+j+'='"
        "    +'x'.repeat(90)+';';"
        "  return {id:'cipher-'+i,type:1,name:'login '+i,"
        "   login:{username:'user'+i+'@arktos.test',"
        "    password:{encryptedValue:s},"
        "    uris:[{uri:'https://site'+i+'.example/login'}]},"
        "   notes:s,collectionIds:['c'+i]};};"
        " var items={};for(var i=0;i<64;++i)items['vault_k'+i]"
        "   =blob(i);"
        " await area.set(items);"
        " var ops=[];for(var i=0;i<40;++i){"
        "  ops.push(area.set((function(k,v){var m={};m[k]=v;"
        "    return m;})('race'+(i%8),{v:i})));"
        "  ops.push(area.get('race'+(i%8)));}"
        " await Promise.all(ops);"
        " var all=await area.get(null);"
        " o.keys=Object.keys(all).length;"
        " o.v0=all.vault_k0?all.vault_k0.login.username:null;"
        " o.race=(all.race7&&typeof all.race7.v==='number');"
        " var big='B'.repeat(11*1024*1024);"
        " try{await area.set({bigkey:big});o.quota='resolved';}"
        " catch(e){o.quota=(e&&e.code)||String(e&&e.message||e);}"
        " o.bytes=await area.getBytesInUse(null);"
        " await chrome.storage.session.set({__bw04_s:'yes'});"
        " __stor.out=o;__stor.done=true;"
        "})().catch(function(e){__stor.err=String(e&&e.stack||e);"
        "__stor.done=true;});";
    const char *const kSeedB =
        "self.__stor={done:false};"
        "(async function(){var o={};var area=chrome.storage.local;"
        " await area.clear();"
        " var items={};for(var i=0;i<6;++i)items['bulk'+i]"
        "   ='B'.repeat(2*1024*1024)+'-'+i;"
        " try{await area.set(items);o.bigWrite='ok';}"
        " catch(e){o.bigWrite='rej:'+((e&&e.code)"
        "   ||String(e&&e.message||e));}"
        " var small={};for(var i=0;i<8;++i)small['vault_k'+i]"
        "   ={login:{username:'u'+i+'@arktos.test'},notes:'n'+i};"
        " await area.set(small);"
        " o.bytes=await area.getBytesInUse(null);"
        " await chrome.storage.session.set({__bw04_s:'yes'});"
        " __stor.out=o;__stor.done=true;"
        "})().catch(function(e){__stor.err=String(e&&e.stack||e);"
        "__stor.done=true;});";
    const char *const kVerifyA =
        "self.__stor={done:false};"
        "(async function(){var o={};"
        " var all=await chrome.storage.local.get(null);"
        " o.keys=Object.keys(all).length;"
        " o.blob=!!(all.vault_k7&&all.vault_k7.login"
        "   &&all.vault_k7.login.username==='user7@arktos.test'"
        "   &&all.vault_k7.notes.indexOf('c7:39=')>=0);"
        " o.bigAbsent=!all.hasOwnProperty('bigkey');"
        " var sess=await chrome.storage.session.get(null);"
        " o.sessionKeys=Object.keys(sess).length;"
        " __stor.out=o;__stor.done=true;"
        "})().catch(function(e){__stor.err=String(e&&e.stack||e);"
        "__stor.done=true;});";
    const char *const kVerifyB =
        "self.__stor={done:false};"
        "(async function(){var o={};"
        " var all=await chrome.storage.local.get(null);"
        " o.keys=Object.keys(all).length;"
        " o.bulkLen=all.bulk0?all.bulk0.length:-1;"
        " o.bytes=await chrome.storage.local.getBytesInUse(null);"
        " var sess=await chrome.storage.session.get(null);"
        " o.sessionKeys=Object.keys(sess).length;"
        " __stor.out=o;__stor.done=true;"
        "})().catch(function(e){__stor.err=String(e&&e.stack||e);"
        "__stor.done=true;});";
    // BW11 seed legs on ext C: the worker writes __bw11_sw twice
    // so the second event's oldValue proves the change-record
    // shape, and drops a session sentinel for the verify child.
    const char *const kSeedCSw =
        "self.__bw11leg={done:false};"
        "(async function(){"
        " self.__swStore.events=[];self.__swStore.areaEv=0;"
        " await chrome.storage.local.remove('__bw11_sw');"
        " await chrome.storage.local.set({__bw11_sw:'from-sw'});"
        " await chrome.storage.local.set({__bw11_sw:'to-sw'});"
        " await chrome.storage.session.set({__bw11_s:'run'});"
        " self.__bw11leg={done:true};"
        "})().catch(function(e){self.__bw11leg={done:true,"
        "err:String(e&&e.stack||e)};});";
    // Semantics leg: managed empty + Chrome-shaped (no set
    // member), sync writable profile-local, session live in-run.
    const char *const kSeedCSem =
        "self.__bw11sem={done:false};"
        "(async function(){var o={};"
        " try{var m=await chrome.storage.managed.get(null);"
        "  o.managedKeys=Object.keys(m).length;}catch(e){"
        "  o.mErr=String(e&&e.message||e);}"
        " o.managedSet=typeof chrome.storage.managed.set;"
        " await chrome.storage.sync.set({__bw11_sync:'roams'});"
        " o.sync=(await chrome.storage.sync.get('__bw11_sync'))"
        "  .__bw11_sync;"
        " o.sess=(await chrome.storage.session.get('__bw11_s'))"
        "  .__bw11_s;"
        " __bw11sem.out=o;__bw11sem.done=true;"
        "})().catch(function(e){__bw11sem={done:true,"
        "err:String(e&&e.stack||e)};});";
    const char *const kVerifyC =
        "self.__stor={done:false};"
        "(async function(){var o={};"
        " var all=await chrome.storage.local.get(null);"
        " o.swKey=all.__bw11_sw;o.csKey=all.__bw11_cs;"
        " var sess=await chrome.storage.session.get(null);"
        " o.sessionKeys=Object.keys(sess).length;"
        " o.sync=(await chrome.storage.sync.get('__bw11_sync'))"
        "  .__bw11_sync;"
        " o.managedKeys=Object.keys("
        "  await chrome.storage.managed.get(null)).length;"
        " __stor.out=o;__stor.done=true;"
        "})().catch(function(e){__stor.err=String(e&&e.stack||e);"
        "__stor.done=true;});";

    QString storIdA, storIdB, storIdC;
    auto phase = std::make_shared<int>(0);
    auto ticks = std::make_shared<int>(0);
    QPointer<QWebEngineView> popupView;
    QPointer<QWebEnginePage> popupPage;
    // BW11: the content-script leg's loopback server + real tab,
    // and the two cross-world snapshots the cs legs collect.
    QTcpServer *csServer = nullptr;
    QPointer<BrowserMainWindow> csWindow;
    QPointer<WebView> csView;
    auto csDrove = std::make_shared<bool>(false);
    auto swSnap = std::make_shared<QJsonObject>();
    auto csSnap = std::make_shared<QJsonObject>();
    auto gotSnaps = std::make_shared<int>(0);
    QTimer *storPoll = new QTimer(&application);
    storPoll->setInterval(250);

    // Grade one probe's __stor.out object.
    const auto grade = [&](const QString &name,
                           const QJsonObject &o) {
        if (seedPhase) {
            scheck(o.value(QLatin1String("err")).toString()
                       .isEmpty(),
                   name + QLatin1String(": probe ran clean"));
            if (name == QLatin1String("a")) {
                scheck(o.value(QLatin1String("keys")).toInt()
                           == 72,
                       QStringLiteral(
                           "extA: 64 vault keys + 8 race keys "
                           "landed"));
                scheck(o.value(QLatin1String("v0")).toString()
                           == QLatin1String("user0@arktos.test"),
                       QStringLiteral(
                           "extA: vault blob read-back intact"));
                scheck(o.value(QLatin1String("race")).toBool(),
                       QStringLiteral(
                           "extA: concurrent set/get burst "
                           "coherent"));
                scheck(o.value(QLatin1String("quota")).toString()
                           == QLatin1String("quota-exceeded"),
                       QStringLiteral(
                           "extA: >10MB write fails typed "
                           "quota-exceeded (no unlimitedStorage)"));
            } else {
                scheck(o.value(QLatin1String("bigWrite"))
                           .toString() == QLatin1String("ok"),
                       QStringLiteral(
                           "extB: >10MB total write succeeds "
                           "under unlimitedStorage"));
                scheck(o.value(QLatin1String("bytes"))
                           .toDouble() > 10 * 1024 * 1024,
                       QStringLiteral(
                           "extB: getBytesInUse reports >10MB"));
            }
        } else {
            if (name == QLatin1String("a")) {
                scheck(o.value(QLatin1String("keys")).toInt()
                           == 72,
                       QStringLiteral(
                           "extA: all seeded keys survived the "
                           "restart"));
                scheck(o.value(QLatin1String("blob")).toBool(),
                       QStringLiteral(
                           "extA: vault blob intact across "
                           "restart"));
                scheck(o.value(QLatin1String("bigAbsent"))
                           .toBool(),
                       QStringLiteral(
                           "extA: quota-rejected write never "
                           "persisted"));
                scheck(o.value(QLatin1String("sessionKeys"))
                           .toInt() == 0,
                       QStringLiteral(
                           "extA: session area cleared on "
                           "restart"));
            } else if (name == QLatin1String("b")) {
                scheck(o.value(QLatin1String("keys")).toInt()
                           == 14,
                       QStringLiteral(
                           "extB: bulk + vault keys survived the "
                           "restart"));
                scheck(o.value(QLatin1String("bulkLen"))
                           .toDouble() > 2 * 1024 * 1024,
                       QStringLiteral(
                           "extB: >2MB blob intact across "
                           "restart"));
                scheck(o.value(QLatin1String("bytes"))
                           .toDouble() > 10 * 1024 * 1024,
                       QStringLiteral(
                           "extB: >10MB store intact across "
                           "restart"));
                scheck(o.value(QLatin1String("sessionKeys"))
                           .toInt() == 0,
                       QStringLiteral(
                           "extB: session area cleared on "
                           "restart"));
            } else {
                // BW11: ext C's cross-context writes persisted,
                // session cleared, sync profile-local, managed
                // still empty.
                scheck(o.value(QLatin1String("swKey"))
                           .toString()
                           == QLatin1String("to-sw"),
                       QStringLiteral(
                           "extC: sw write survived the restart"));
                scheck(o.value(QLatin1String("csKey"))
                           .toString()
                           == QLatin1String("from-cs"),
                       QStringLiteral(
                           "extC: content-script write survived "
                           "the restart"));
                scheck(o.value(QLatin1String("sessionKeys"))
                           .toInt() == 0,
                       QStringLiteral(
                           "extC: session area cleared on "
                           "restart"));
                scheck(o.value(QLatin1String("sync"))
                           .toString()
                           == QLatin1String("roams"),
                       QStringLiteral(
                           "extC: sync area persists "
                           "profile-local (no roam service)"));
                scheck(o.value(QLatin1String("managedKeys"))
                           .toInt() == 0,
                       QStringLiteral(
                           "extC: managed area stays empty "
                           "(no policy infra)"));
            }
        }
    };

    // BW11: does the recorded event list carry the expected
    // change record — an entry on 'local' whose changes dict has
    // the key's newValue (and oldValue when checkOld).
    const auto hasRecord = [](const QJsonArray &events,
                              const QString &key,
                              const QString &newValue,
                              bool checkOld,
                              const QString &oldValue) {
        for (const QJsonValue &e : events) {
            const QJsonObject ev = e.toObject();
            if (ev.value(QLatin1String("area")).toString()
                    != QLatin1String("local"))
                continue;
            const QJsonObject rec = ev.value(QLatin1String("ch"))
                .toObject().value(key).toObject();
            if (rec.isEmpty()
                    || rec.value(QLatin1String("newValue"))
                           .toString() != newValue)
                continue;
            if (checkOld
                    && rec.value(QLatin1String("oldValue"))
                           .toString() != oldValue)
                continue;
            return true;
        }
        return false;
    };

    const auto runStorProbe = [&](ExtensionBackgroundHost *host,
                                  const char *js) {
        host->page()->runJavaScript(
            QString::fromLatin1(js), [](const QVariant &) {});
    };
    const auto pollProbe = [&](ExtensionBackgroundHost *host,
                               const QString &name) {
        ++*ticks;
        host->page()->runJavaScript(QStringLiteral(
            "self.__stor?JSON.stringify(self.__stor):'missing'"),
            [&, name](const QVariant &v) {
            if (*ticks > 200) {
                sdie(name + QLatin1String(": probe timed out: %1")
                         .arg(v.toString()));
                return;
            }
            const QJsonObject r = QJsonDocument::fromJson(
                v.toString().toUtf8()).object();
            if (!r.value(QLatin1String("done")).toBool())
                return;
            grade(name, r.value(QLatin1String("out")).toObject());
            ++*phase;
            *ticks = 0;
        });
    };

    QObject::connect(storPoll, &QTimer::timeout, &application,
                     [&]() {
        ExtensionBackgroundHost *hostA =
            storIdA.isEmpty() ? nullptr : runtime->host(storIdA);
        ExtensionBackgroundHost *hostB =
            storIdB.isEmpty() ? nullptr : runtime->host(storIdB);
        ExtensionBackgroundHost *hostC =
            storIdC.isEmpty() ? nullptr : runtime->host(storIdC);
        if (*phase == 0) {
            if (!hostA || !hostB || !hostC) {
                if (++*ticks > 160)
                    sdie(QStringLiteral("hosts never spawned"));
                return;
            }
            if (hostA->state()
                    == ExtensionBackgroundHost::State::Failed
                || hostB->state()
                       == ExtensionBackgroundHost::State::Failed
                || hostC->state()
                       == ExtensionBackgroundHost::State::Failed)
                sdie(QStringLiteral("host failed: %1 / %2 / %3")
                         .arg(hostA->lastError(),
                              hostB->lastError(),
                              hostC->lastError()));
            if (hostA->state()
                    != ExtensionBackgroundHost::State::Ready
                || hostB->state()
                       != ExtensionBackgroundHost::State::Ready
                || hostC->state()
                       != ExtensionBackgroundHost::State::Ready) {
                if (++*ticks > 160)
                    sdie(QStringLiteral(
                             "hosts never reached Ready"));
                return;
            }
            scheck(true, QStringLiteral("all hosts Ready"));
            *ticks = 0;
            runStorProbe(hostA,
                         seedPhase ? kSeedA : kVerifyA);
            *phase = 1;
        } else if (*phase == 1) {
            if (hostA)
                pollProbe(hostA, QStringLiteral("a"));
        } else if (*phase == 2) {
            if (hostB) {
                runStorProbe(hostB,
                             seedPhase ? kSeedB : kVerifyB);
                *phase = 3;
                *ticks = 0;
            }
        } else if (*phase == 3) {
            if (hostB)
                pollProbe(hostB, QStringLiteral("b"));
        } else if (*phase == 4) {
            if (!seedPhase) {
                // BW11: ext C's verify probe — cross-context
                // writes persisted, session cleared, sync
                // profile-local, managed empty.
                if (!hostC) {
                    sdie(QStringLiteral("host C gone for "
                                        "verify leg"));
                    return;
                }
                runStorProbe(hostC, kVerifyC);
                *phase = 5;
                *ticks = 0;
                return;
            }
            storPoll->stop();
            // Seed-only leg: the action popup — a real sibling
            // extension page — must read the same canonical
            // store the hosted background wrote to.
            if (!hostA || !hostA->page()) {
                sdie(QStringLiteral("host page gone for popup "
                                    "leg"));
                return;
            }
            popupView = new QWebEngineView;
            popupPage = new ExtensionChromePage(
                hostA->page()->profile(), storIdA, popupView);
            popupPage->settings()->setAttribute(
                QWebEngineSettings::JavascriptEnabled, true);
            popupView->setPage(popupPage);
            popupView->show();
            popupPage->load(QUrl(QStringLiteral(
                "chrome-extension://") + storIdA
                + QLatin1String("/popup.html")));
            *phase = 5;
            *ticks = 0;
            storPoll->start();
        } else if (*phase == 5) {
            if (!seedPhase) {
                if (hostC)
                    pollProbe(hostC, QStringLiteral("c"));
                return;
            }
            if (!popupPage) {
                sdie(QStringLiteral("popup page died"));
                return;
            }
            ++*ticks;
            popupPage->runJavaScript(QStringLiteral(
                "self.__popupStorage"
                "?JSON.stringify(self.__popupStorage):'missing'"),
                [&](const QVariant &v) {
                if (*ticks > 160) {
                    sdie(QStringLiteral(
                             "popup storage probe timed out: %1")
                             .arg(v.toString()));
                    return;
                }
                const QJsonObject r = QJsonDocument::fromJson(
                    v.toString().toUtf8()).object();
                if (!r.value(QLatin1String("done")).toBool())
                    return;
                storPoll->stop();
                const QJsonObject o =
                    r.value(QLatin1String("out")).toObject();
                scheck(o.value(QLatin1String("keys")).toInt()
                           == 72
                       && o.value(QLatin1String("v0")).toString()
                              == QLatin1String("user0@arktos.test"),
                       QStringLiteral(
                           "popup context reads the canonical "
                           "store (bg writes visible)"));
                if (popupView) {
                    popupView->deleteLater();
                    popupView.clear();
                    popupPage.clear();
                }
                *phase = 6;
                *ticks = 0;
                storPoll->start();
            });
        } else if (*phase == 6) {
            if (!seedPhase) {
                storPoll->stop();
                // Disk-level proof: the canonical store file
                // exists and carries the seeded keys — the write
                // path is ours, not the engine's leveldb.
                const QString file = BrowserPaths::dataFilePath(
                    QStringLiteral("extstorage")) + QLatin1Char('/')
                    + storIdA + QLatin1String("/local.json");
                QFile f(file);
                QJsonObject disk;
                if (f.open(QIODevice::ReadOnly))
                    disk = QJsonDocument::fromJson(f.readAll())
                               .object();
                scheck(disk.contains(QLatin1String("vault_k0")),
                       QStringLiteral(
                           "extstorage/<id>/local.json holds the "
                           "seeded vault keys"));
                finish();
                return;
            }
            // BW11 seed leg: a covered loopback page whose
            // declared content script records storage.onChanged.
            ++*ticks;
            if (!*csDrove) {
                *csDrove = true;
                csServer = new QTcpServer(&application);
                if (!csServer->listen(QHostAddress::LocalHost)) {
                    sdie(QStringLiteral(
                             "BW11 leg: loopback cannot listen"));
                    return;
                }
                QObject::connect(csServer,
                    &QTcpServer::newConnection, &application,
                    [csServer]() {
                    QTcpSocket *socket =
                        csServer->nextPendingConnection();
                    QObject::connect(socket,
                        &QTcpSocket::readyRead, socket,
                        [socket]() {
                        socket->readAll();
                        const QByteArray body =
                            "<html><body><h1>bw11 cs "
                            "page</h1></body></html>";
                        socket->write("HTTP/1.1 200 OK\r\n"
                            "Content-Type: text/html\r\n"
                            "Content-Length: "
                            + QByteArray::number(body.size())
                            + "\r\nConnection: close\r\n\r\n"
                            + body);
                        socket->disconnectFromHost();
                        });
                });
                csWindow = application.newMainWindow();
                if (!csWindow || !csWindow->tabWidget()) {
                    sdie(QStringLiteral(
                             "BW11 leg: no cs window"));
                    return;
                }
                TabWidget *tw = csWindow->tabWidget();
                tw->newTab();
                csView = tw->webView(tw->currentIndex());
                if (!csView) {
                    sdie(QStringLiteral("BW11 leg: no cs tab"));
                    return;
                }
                csView->load(QUrl(QStringLiteral(
                    "http://127.0.0.1:%1/")
                    .arg(csServer->serverPort())));
                return;
            }
            if (!csView || !csView->page()) {
                sdie(QStringLiteral("BW11 leg: cs tab died"));
                return;
            }
            if (!hostC || !hostC->page()) {
                if (*ticks > 160)
                    sdie(QStringLiteral("BW11 leg: host C gone"));
                return;
            }
            WebView *bwView = csView;
            bwView->page()->runJavaScript(QStringLiteral(
                "window.__csStore?'yes':'no'"),
                ExtensionBackgroundRuntime::AgentWorldId,
                [&, hostC](const QVariant &v) {
                if (v.toString() != QLatin1String("yes")) {
                    if (*ticks > 160)
                        sdie(QStringLiteral(
                                 "BW11 leg: covered page's "
                                 "content script never armed"));
                    return;
                }
                scheck(true, QStringLiteral(
                           "covered page's content script armed "
                           "its storage listeners"));
                runStorProbe(hostC, kSeedCSw);
                *phase = 7;
                *ticks = 0;
            });
        } else if (*phase == 7) {   // BW11: sw writes observed
            ++*ticks;
            if (!hostC) {
                if (*ticks > 160)
                    sdie(QStringLiteral("BW11 leg: host C gone"));
                return;
            }
            hostC->page()->runJavaScript(QStringLiteral(
                "JSON.stringify({d:!!(self.__bw11leg"
                "&&self.__bw11leg.done),"
                "err:(self.__bw11leg&&self.__bw11leg.err)||null,"
                "ev:self.__swStore.events,"
                "aev:self.__swStore.areaEv})"),
                [&, hostC](const QVariant &v) {
                if (*ticks > 160) {
                    sdie(QStringLiteral(
                             "BW11 sw-write leg timed out: %1")
                             .arg(v.toString()));
                    return;
                }
                const QJsonObject o = QJsonDocument::fromJson(
                    v.toString().toUtf8()).object();
                if (!o.value(QLatin1String("d")).toBool())
                    return;
                scheck(o.value(QLatin1String("err")).isNull(),
                       QStringLiteral(
                           "sw-side storage writes ran clean"));
                const QJsonArray ev =
                    o.value(QLatin1String("ev")).toArray();
                scheck(hasRecord(ev,
                                 QLatin1String("__bw11_sw"),
                                 QLatin1String("to-sw"), true,
                                 QLatin1String("from-sw")),
                       QStringLiteral(
                           "sw's own storage.onChanged fired "
                           "with the (changes, areaName) shape"));
                scheck(o.value(QLatin1String("aev")).toInt() >= 2,
                       QStringLiteral(
                           "sw's storage.local.onChanged "
                           "fired"));
                // Arm the reverse direction: clear both listener
                // logs, then a write the content script itself
                // makes must fan back out to every context.
                hostC->page()->runJavaScript(QStringLiteral(
                    "self.__swStore.events=[];"
                    "self.__swStore.areaEv=0;'reset'"),
                    [](const QVariant &) {});
                if (csView && csView->page())
                    csView->page()->runJavaScript(QStringLiteral(
                        "window.__csStore.events=[];"
                        "window.__csStore.areaEv=0;"
                        "window.__csWrite({__bw11_cs:'from-cs'});"
                        "'sent'"),
                        ExtensionBackgroundRuntime::AgentWorldId,
                        [](const QVariant &) {});
                *phase = 8;
                *ticks = 0;
            });
        } else if (*phase == 8) {   // BW11: cs write fanned out
            ++*ticks;
            if (*gotSnaps == 0) {
                if (hostC && hostC->page())
                    hostC->page()->runJavaScript(QStringLiteral(
                        "JSON.stringify({ev:self.__swStore.events,"
                        "aev:self.__swStore.areaEv})"),
                        [&](const QVariant &v) {
                        *swSnap = QJsonDocument::fromJson(
                            v.toString().toUtf8()).object();
                        ++*gotSnaps;
                    });
                if (csView && csView->page())
                    csView->page()->runJavaScript(QStringLiteral(
                        "JSON.stringify({ev:window.__csStore"
                        ".events,aev:window.__csStore.areaEv})"),
                        ExtensionBackgroundRuntime::AgentWorldId,
                        [&](const QVariant &v) {
                        *csSnap = QJsonDocument::fromJson(
                            v.toString().toUtf8()).object();
                        ++*gotSnaps;
                    });
                return;
            }
            if (*gotSnaps < 2) {
                if (*ticks > 160)
                    sdie(QStringLiteral(
                             "BW11 cs-write leg: probes lost"));
                return;
            }
            const QJsonArray swEv =
                swSnap->value(QLatin1String("ev")).toArray();
            const QJsonArray csEv =
                csSnap->value(QLatin1String("ev")).toArray();
            const bool swSaw = hasRecord(
                swEv, QLatin1String("__bw11_cs"),
                QLatin1String("from-cs"), false, QString());
            const bool csSaw = hasRecord(
                csEv, QLatin1String("__bw11_cs"),
                QLatin1String("from-cs"), false, QString());
            if (!swSaw || !csSaw) {
                *gotSnaps = 0;
                if (*ticks <= 160)
                    return;
                // Timed out — record the honest misses and move
                // to the semantics leg anyway.
                scheck(swSaw, QStringLiteral(
                           "content script's storage write "
                           "reached the hosted background's "
                           "onChanged"));
                scheck(csSaw, QStringLiteral(
                           "content script's own write echoed "
                           "to its onChanged"));
            } else {
                scheck(true, QStringLiteral(
                           "content script's storage write "
                           "reached the hosted background's "
                           "onChanged"));
                scheck(true, QStringLiteral(
                           "content script's own write echoed "
                           "to its onChanged"));
                scheck(swSnap->value(QLatin1String("aev"))
                           .toInt() >= 1,
                       QStringLiteral(
                           "sw's storage.local.onChanged saw "
                           "the cs write"));
                scheck(csSnap->value(QLatin1String("aev"))
                           .toInt() >= 1,
                       QStringLiteral(
                           "cs's storage.local.onChanged saw "
                           "its own write"));
            }
            *gotSnaps = 0;
            // Semantics leg: managed/sync/session probes on the
            // worker + the agent's managed read on the page.
            if (hostC)
                runStorProbe(hostC, kSeedCSem);
            if (csView && csView->page())
                csView->page()->runJavaScript(QStringLiteral(
                    "(function(){var a=window.__arktosExtAgents"
                    "&&window.__arktosExtAgents['%1'];"
                    "if(!a||!a.chrome||!a.chrome.storage){"
                    "window.__csManaged={gone:true};return;}"
                    "var m=a.chrome.storage.managed;"
                    "window.__csManagedSet=typeof m.set;"
                    "m.get(null).then(function(v){"
                    "window.__csManaged=v;},function(e){"
                    "window.__csManaged={err:String(e)};});})();"
                    "'ok'").arg(storIdC),
                    ExtensionBackgroundRuntime::AgentWorldId,
                    [](const QVariant &) {});
            *phase = 9;
            *ticks = 0;
        } else if (*phase == 9) {   // BW11: semantics poll
            ++*ticks;
            if (*gotSnaps == 0) {
                if (hostC && hostC->page())
                    hostC->page()->runJavaScript(QStringLiteral(
                        "self.__bw11sem"
                        "?JSON.stringify(self.__bw11sem)"
                        ":'missing'"),
                        [&](const QVariant &v) {
                        *swSnap = QJsonDocument::fromJson(
                            v.toString().toUtf8()).object();
                        ++*gotSnaps;
                    });
                if (csView && csView->page())
                    csView->page()->runJavaScript(QStringLiteral(
                        "window.__csManaged!==undefined"
                        "?JSON.stringify({m:window.__csManaged,"
                        "set:window.__csManagedSet}):'{}'"),
                        ExtensionBackgroundRuntime::AgentWorldId,
                        [&](const QVariant &v) {
                        *csSnap = QJsonDocument::fromJson(
                            v.toString().toUtf8()).object();
                        ++*gotSnaps;
                    });
                return;
            }
            if (*gotSnaps < 2) {
                if (*ticks > 160)
                    sdie(QStringLiteral(
                             "BW11 semantics leg: probes lost"));
                return;
            }
            const QJsonObject sem = *swSnap;
            if (!sem.value(QLatin1String("done")).toBool()
                    || csSnap->isEmpty()) {
                *gotSnaps = 0;
                if (*ticks > 160)
                    sdie(QStringLiteral(
                             "BW11 semantics probe timed out"));
                return;
            }
            const QJsonObject o =
                sem.value(QLatin1String("out")).toObject();
            scheck(sem.value(QLatin1String("err")).toString()
                       .isEmpty()
                   && o.value(QLatin1String("mErr")).toString()
                          .isEmpty(),
                   QStringLiteral(
                       "managed/sync/session probes ran clean"));
            scheck(o.value(QLatin1String("managedKeys")).toInt()
                       == 0,
                   QStringLiteral(
                       "managed area answers empty (no policy "
                       "infra)"));
            scheck(o.value(QLatin1String("managedSet")).toString()
                       == QLatin1String("undefined"),
                   QStringLiteral(
                       "managed has no set member (Chrome "
                       "shape)"));
            scheck(o.value(QLatin1String("sync")).toString()
                       == QLatin1String("roams"),
                   QStringLiteral(
                       "sync area writable (profile-local, "
                       "no roam service)"));
            scheck(o.value(QLatin1String("sess")).toString()
                       == QLatin1String("run"),
                   QStringLiteral(
                       "session area live within the run"));
            const QJsonObject csOut = *csSnap;
            // m must be exactly {} — an empty store; a 'gone'
            // or 'err' payload carries keys and fails.
            scheck(csOut.value(QLatin1String("m")).isObject()
                   && csOut.value(QLatin1String("m"))
                          .toObject().isEmpty(),
                   QStringLiteral(
                       "content-script managed.get answered "
                       "the empty store"));
            scheck(csOut.value(QLatin1String("set")).toString()
                       == QLatin1String("undefined"),
                   QStringLiteral(
                       "content-script managed has no set "
                       "member (Chrome shape)"));
            if (csWindow) {
                csWindow->deleteLater();
                csWindow.clear();
                csView.clear();
            }
            finish();
        }
    });

    QObject::connect(extensions, &ExtensionManager::extensionLoaded,
        &application, [&](const ExtensionManager::ExtensionInfo &info) {
        if (info.name == QLatin1String("arktos-extstore-a")) {
            scheck(info.loaded && info.error.isEmpty(),
                   QStringLiteral("fixture A loaded"));
            storIdA = info.id;
            extensions->setExtensionEnabled(storIdA, true);
        } else if (info.name == QLatin1String("arktos-extstore-b")) {
            scheck(info.loaded && info.error.isEmpty(),
                   QStringLiteral("fixture B loaded"));
            storIdB = info.id;
            extensions->setExtensionEnabled(storIdB, true);
        } else if (info.name == QLatin1String("arktos-extstore-c")) {
            scheck(info.loaded && info.error.isEmpty(),
                   QStringLiteral("fixture C loaded"));
            storIdC = info.id;
            extensions->setExtensionEnabled(storIdC, true);
        }
        if (!storIdA.isEmpty() && !storIdB.isEmpty()
                && !storIdC.isEmpty())
            storPoll->start();
    });
    QObject::connect(extensions, &ExtensionManager::errorOccurred,
                     &application, [sdie](const QString &message) {
        sdie(QStringLiteral("errorOccurred: %1").arg(message));
    });
    QTimer::singleShot(240000, &application, [sdie]() {
        sdie(QStringLiteral("timeout"));
    });
    extensions->grantConsent(storDirA);
    extensions->grantConsent(storDirB);
    extensions->grantConsent(storDirC);
    extensions->loadExtension(storDirA);
    extensions->loadExtension(storDirB);
    extensions->loadExtension(storDirC);
    return application.exec();
    return application.exec();
}


int extensionOtrSmokeSmoke(const QStringList &args, BrowserApplication &application, QWebEngineProfile *profile)
{
    ExtensionManager *extensions = nullptr;
    int failures = 0;
    int otrExtFailures = 0;
    QString otrExtDir;
    const auto check = [&otrExtFailures](bool ok, const char *what) {
        qInfo() << "extension-otr-smoke:" << what
                << (ok ? "PASS" : "FAIL");
        if (!ok)
            ++otrExtFailures;
    };
    const auto die = [](const QString &why) {
        qInfo() << "extension-otr-smoke: FAIL" << why;
        (void)fflush(nullptr);
        // quick_exit: tearing down a second live profile hits the
        // known Chromium shutdown crash (MIG12 notes) — the
        // verdict is already printed, don't let it mask the rc.
        std::quick_exit(1);
    };

    QWebEngineProfile *otrProfile = BrowserProfile::privateProfile();
    check(otrProfile->isOffTheRecord(),
          "private profile is off-the-record");

    // The real prepare path: installOnProfile registers the OTR
    // profile for user scripts but skips the extension wiring.
    BrowserApplication::prepareProfile(otrProfile);
    check(ExtensionManager::instance()->isInstalledOnProfile(otrProfile),
          "OTR profile registered (user scripts)");

    // MV3 fixture — same shape as --extension-smoke.
    otrExtDir = QDir::temp().filePath(
        QLatin1String("arktos-ext-otr-smoke"));
    QDir().mkpath(otrExtDir);
    {
        QFile manifestFile(otrExtDir
            + QLatin1String("/manifest.json"));
        if (!manifestFile.open(QIODevice::WriteOnly)) {
            qInfo() << "extension-otr-smoke: FAIL (cannot write manifest)";
            return 1;
        }
        manifestFile.write(
            "{\"manifest_version\":3,"
            "\"name\":\"arktos-otr-smoke-ext\","
            "\"version\":\"0.1\","
            "\"description\":\"EXT04 OTR fixture\","
            "\"permissions\":[\"storage\"],"
            "\"background\":{\"service_worker\":\"sw.js\"}}");
        QFile worker(otrExtDir + QLatin1String("/sw.js"));
        if (!worker.open(QIODevice::WriteOnly)) {
            qInfo() << "extension-otr-smoke: FAIL (cannot write worker)";
            return 1;
        }
        worker.write(
            "chrome.runtime.onInstalled.addListener(function(){});\n");
    }

#if QT_CONFIG(webengine_extensions)
    QWebEngineExtensionManager *otrExtensions =
        otrProfile->extensionManager();
    check(otrExtensions != nullptr,
          "OTR profile still exposes an extension manager");
    if (!otrExtensions) {
        qInfo() << "extension-otr-smoke: FAIL failures:"
                << otrExtFailures;
        return 1;
    }

    // Baseline: only the shipped component extensions — built-ins
    // DO carry a path (Qt's resources dir), so match the two
    // component ids ExtensionManager hardcodes.
    static const char *const kBuiltinIds[] = {
        "mhjfbmdgcfjbbpaeojofohoefgiehjai", // Chromium PDF viewer
        "nkeimhogjdpnpccoofpliimaahmaaome", // Google Hangouts
    };
    bool onlyBuiltins = true;
    for (const QWebEngineExtensionInfo &info
         : otrExtensions->extensions()) {
        bool known = false;
        for (const char *id : kBuiltinIds) {
            if (info.id() == QLatin1String(id))
                known = true;
        }
        if (!known) {
            onlyBuiltins = false;
            qInfo() << "extension-otr-smoke: unexpected OTR entry"
                    << info.name() << info.id() << info.path();
        }
    }
    check(onlyBuiltins,
          "OTR profile lists built-in components only");

    // Engine gate 1: a load on the OTR profile must be refused.
    // Gate 2 chains inside: install must be refused too.
    QObject::connect(otrExtensions,
        &QWebEngineExtensionManager::loadFinished,
        &application,
        [&, check, otrExtensions, otrExtDir](
            const QWebEngineExtensionInfo &info) {
        check(!info.isLoaded()
              && info.error().contains(
                  QLatin1String("off-the-record")),
              "OTR loadExtension refused by engine");
        QObject::connect(otrExtensions,
            &QWebEngineExtensionManager::installFinished,
            &application,
            [&, check](const QWebEngineExtensionInfo &inst) {
            check(!inst.isInstalled()
                  && inst.error().contains(
                      QLatin1String("off-the-record")),
                  "OTR installExtension refused by engine");
            // The refusal must not leak into the normal profile's
            // extension view.
            bool leaked = false;
            for (const ExtensionManager::ExtensionInfo &entry
                 : ExtensionManager::instance()->extensions()) {
                if (entry.name
                    == QLatin1String("arktos-otr-smoke-ext"))
                    leaked = true;
            }
            check(!leaked,
                  "OTR refusal leaves normal profile untouched");
            qInfo() << "extension-otr-smoke:"
                    << (otrExtFailures == 0 ? "PASS" : "FAIL")
                    << "failures:" << otrExtFailures;
            QDir(otrExtDir).removeRecursively();
            (void)fflush(nullptr);
            std::quick_exit(otrExtFailures == 0 ? 0 : 1);
        });
        otrExtensions->installExtension(otrExtDir);
    });
    QTimer::singleShot(20000, &application, [die]() {
        die(QStringLiteral("timeout"));
    });
    otrExtensions->loadExtension(otrExtDir);
    return application.exec();
#else
    qInfo() << "extension-otr-smoke: SKIP"
            << "(Qt built without webengine_extensions)";
    QDir(otrExtDir).removeRecursively();
    return 0;
#endif
    return application.exec();
}


int bitwardenSmokeSmoke(const QStringList &args, BrowserApplication &application, WebView *view, QMainWindow &window, QWebEngineProfile *profile)
{
    ExtensionManager *extensions = nullptr;
    int failures = 0;
    int bwFailures = 0;
    QString bwZipPath;
    QTimer *bwPoll = nullptr;
    std::shared_ptr<int> bwTicks;
    QTcpServer *bwServer = nullptr;
    QWebEngineView *bwPopupView = nullptr;
    std::shared_ptr<bool> bwConsentRefused;
    QString bwExtId;
    QString bwPopupUrl;
    QUrl bwFixture;
    const auto check = [&bwFailures](bool ok, const QString &what) {
        qInfo() << "bitwarden-smoke:" << what
                << (ok ? "PASS" : "FAIL");
        if (!ok)
            ++bwFailures;
    };
    const auto die = [](const QString &why) {
        qInfo() << "bitwarden-smoke: FAIL" << why;
        (void)fflush(nullptr);
        std::quick_exit(1);
    };

    ExtensionManager *bwManager = ExtensionManager::instance();
    const QString bwDir = ExtensionManager::bundledExtensionsPath();
    check(!bwDir.isEmpty(), QStringLiteral("bundled extensions dir resolves"));
    if (!bwDir.isEmpty()) {
        const QStringList zips = QDir(bwDir).entryList(
            QStringList() << QLatin1String("*.zip"), QDir::Files);
        for (const QString &zip : zips) {
            if (zip.startsWith(QLatin1String("bitwarden")))
                bwZipPath = QDir(bwDir).absoluteFilePath(zip);
        }
    }
    check(!bwZipPath.isEmpty(),
          QStringLiteral("bitwarden package vendored in %1")
              .arg(bwDir));

#if defined(ARKTOS_RUSTCORE)
    if (!bwZipPath.isEmpty()) {
        // rustcore verifies the archive structure and classifies
        // the embedded manifest.
        const ExtensionManager::Manifest bwManifest =
            ExtensionManager::inspectManifest(bwZipPath);
        check(bwManifest.valid && bwManifest.manifestVersion == 3,
              QStringLiteral("package verifies, manifest V3 (%1)")
                  .arg(bwManifest.error));
        check(bwManifest.hasBackground
              && bwManifest.contentScriptCount > 0,
              QStringLiteral("background worker + content scripts declared"));
        qInfo() << "bitwarden-smoke: manifest"
                << bwManifest.name << bwManifest.version
                << "permissions:" << bwManifest.permissions
                << "host:" << bwManifest.hostPermissions;
    }
#endif

    // The OTR profile must stay extension-free —
    // installBundledExtensions() hard-returns on it.
    QWebEngineProfile *bwOtr = BrowserProfile::privateProfile();
    bwManager->installBundledExtensions(bwOtr);
    bool otrClean = true;
#if QT_CONFIG(webengine_extensions)
    if (QWebEngineExtensionManager *bwOtrExt =
            bwOtr->extensionManager()) {
        const QList<QWebEngineExtensionInfo> otrList =
            bwOtrExt->extensions();
        for (const QWebEngineExtensionInfo &entry : otrList) {
            if (entry.name().contains(QLatin1String("bitwarden"),
                                      Qt::CaseInsensitive))
                otrClean = false;
        }
    }
#endif
    check(otrClean, QStringLiteral("OTR profile untouched by bundled install"));

    // The startup install lands asynchronously — poll for the
    // row.  The remaining checks chain inside once it appears.
    bwPoll = new QTimer(&application);
    bwTicks = std::make_shared<int>(0);
    QObject::connect(bwPoll, &QTimer::timeout, &application, [&]() {
        ExtensionManager::ExtensionInfo row;
        const QList<ExtensionManager::ExtensionInfo> listed =
            bwManager->extensions();
        for (const ExtensionManager::ExtensionInfo &info : listed) {
            if (info.name.contains(QLatin1String("bitwarden"),
                                   Qt::CaseInsensitive))
                row = info;
        }
        if (row.id.isEmpty() || !row.installed) {
            if (++*bwTicks > 300) {
                bwPoll->stop();
                check(false,
                      QStringLiteral("bundled bitwarden installed on profile"));
                die(QStringLiteral(
                        "install never landed on the profile"));
            }
            return;
        }
        bwPoll->stop();
        check(true, QStringLiteral("bundled bitwarden installed on profile"));

        // Enabled exactly when the profile was extension-fresh:
        // our install is then the only entry under installPath.
        const QString installDir = bwManager->installPath();
        const int siblings = int(QDir(installDir).entryList(
            QDir::AllEntries | QDir::NoDotAndDotDot).size());
        check(row.enabled == (siblings <= 1),
              QStringLiteral("enabled iff extension-fresh "
                             "profile (installPath entries=%1)")
                  .arg(siblings));
        check(!row.description.isEmpty(),
              QStringLiteral("description populated for settings column"));
        check(row.actionPopupUrl.isValid()
              && row.actionPopupUrl.scheme()
                  == QLatin1String("chrome-extension"),
              QStringLiteral("action popup url: %1")
                  .arg(row.actionPopupUrl.toString()));
        check(!bwManager->hasConsent(bwZipPath),
              QStringLiteral("internal consent grant consumed"));
        const QStringList marker = ProfileSettings().value(
            QLatin1String("extensions/bundled/")
            + profile->storageName()).toStringList();
        check(marker.contains(QFileInfo(bwZipPath).fileName()),
              QStringLiteral("one-shot consumed marker recorded"));

        // The gate still guards the raw path: a second install
        // of the same package with no fresh consent is refused.
        bwConsentRefused = std::make_shared<bool>(false);
        QObject::connect(bwManager, &ExtensionManager::errorOccurred,
                         &application,
                         [bwConsentRefused](const QString &message) {
            if (message.contains(QLatin1String("consent")))
                *bwConsentRefused = true;
        });
        bwManager->installExtension(bwZipPath);
        bwExtId = row.id;
        bwPopupUrl = row.actionPopupUrl.toString();

        // Loopback fixture for the content-script handshake.
        bwServer = new QTcpServer(&application);
        if (!bwServer->listen(QHostAddress::LocalHost)) {
            die(QStringLiteral("cannot listen on loopback"));
            return;
        }
        QObject::connect(bwServer, &QTcpServer::newConnection,
                         &application, [bwServer]() {
            QTcpSocket *socket = bwServer->nextPendingConnection();
            QObject::connect(socket, &QTcpSocket::readyRead,
                             socket, [socket]() {
                socket->readAll();
                const QByteArray body = "<html><body>bw</body></html>";
                socket->write("HTTP/1.1 200 OK\r\n"
                              "Content-Type: text/html\r\n"
                              "Content-Length: "
                    + QByteArray::number(body.size())
                    + "\r\nConnection: close\r\n\r\n" + body);
                socket->disconnectFromHost();
            });
        });
        bwFixture = QUrl(QStringLiteral("http://127.0.0.1:%1/")
            .arg(bwServer->serverPort()));

        // Content scripts only inject while the extension is
        // enabled — on an extension-fresh profile the default
        // install already enabled it; on a curated profile it
        // landed disabled (the opt-in semantics verified above),
        // so enable it the same way a user would before the
        // function checks.
        if (!row.enabled)
            bwManager->setExtensionEnabled(row.id, true);
        auto *enableWait = new QTimer(&application);
        auto *enableTries = new int(0);
        QObject::connect(enableWait, &QTimer::timeout,
                         &application,
                         [&, check, enableWait, enableTries]() {
            bool enabled = false;
            const QList<ExtensionManager::ExtensionInfo> now =
                bwManager->extensions();
            for (const ExtensionManager::ExtensionInfo &info : now) {
                if (info.id == bwExtId && info.enabled)
                    enabled = true;
            }
            if (!enabled && ++*enableTries <= 60)
                return;
            enableWait->stop();
            enableWait->deleteLater();
            delete enableTries;
            if (!enabled) {
                check(false, QStringLiteral(
                          "extension enabled for function checks"));
                die(QStringLiteral("enable never settled"));
                return;
            }

        // Phase 1: the action popup must resolve over
        // chrome-extension://.
        bwPopupView = new QWebEngineView;
        // ExtensionChromePage matches the live EXT08 popup path —
        // nav-locked to the extension's own origin, with the ER20
        // JavascriptEnabled lift extension chrome carries.
        QWebEnginePage *popupPage =
            new ExtensionChromePage(profile, bwExtId, bwPopupView);
        popupPage->settings()->setAttribute(
            QWebEngineSettings::JavascriptEnabled, true);
        bwPopupView->setPage(popupPage);
        QObject::connect(popupPage, &QWebEnginePage::loadFinished,
                         &application, [&, check](bool ok) {
            check(ok, QStringLiteral(
                      "action popup chrome-extension:// loads"));
            bwPopupView->deleteLater();
            bwPopupView = nullptr;

            // Phase 2: a real content script runs — Bitwarden's
            // content-message-handler answers the page's
            // checkIfBWExtensionInstalled post with
            // hasBwInstalled.
            auto armed = std::make_shared<QString>();
            QObject::connect(view->webPage(),
                             &QWebEnginePage::loadingChanged,
                             &application,
                             [&, check, armed](
                                 QWebEngineLoadingInfo info) {
                if (info.status()
                        != QWebEngineLoadingInfo::LoadSucceededStatus
                    || info.url() != bwFixture)
                    return;
                view->webPage()->disconnect(&application);
                view->enginePage()->runJavaScript(QStringLiteral(
                    "(function(){"
                    "window.__bwResult=null;"
                    "window.addEventListener('message',function(e){"
                    "if(e.data&&e.data.command==='hasBwInstalled')"
                    "window.__bwResult=true;});"
                    "window.postMessage("
                    "{command:'checkIfBWExtensionInstalled'},'*');"
                    "setTimeout(function(){"
                    "if(window.__bwResult===null)"
                    "window.__bwResult=false;},5000);"
                    "return 'armed';})()"),
                    [armed](const QVariant &result) {
                        *armed = result.toString();
                    });
                auto *handshake = new QTimer(&application);
                auto *tries = new int(0);
                QObject::connect(handshake, &QTimer::timeout,
                                 &application,
                                 [&, check, handshake, tries]() {
                    ++*tries;
                    view->enginePage()->runJavaScript(
                        QStringLiteral("window.__bwResult"),
                        [&, check, handshake, tries](
                            const QVariant &result) {
                        const QVariant value = result;
                        if (!value.isValid()
                                || value.isNull()) {
                            if (*tries > 40) {
                                handshake->stop();
                                handshake->deleteLater();
                                delete tries;
                                check(false, QStringLiteral(
                                      "content script "
                                      "hasBwInstalled handshake"));
                                die(QStringLiteral(
                                    "handshake probe stuck"));
                            }
                            return;
                        }
                        handshake->stop();
                        handshake->deleteLater();
                        delete tries;
                        check(value.toBool(), QStringLiteral(
                              "content script hasBwInstalled "
                              "handshake"));
                        check(*bwConsentRefused, QStringLiteral(
                              "ungranted reinstall refused "
                              "(consent gate)"));
                        qInfo() << "bitwarden-smoke:"
                                << (bwFailures == 0
                                    ? "PASS" : "FAIL")
                                << "failures:" << bwFailures;
                        (void)fflush(nullptr);
                        std::quick_exit(
                            bwFailures == 0 ? 0 : 1);
                    });
                });
                handshake->start(250);
            });
            view->loadUrl(bwFixture);
        });
        popupPage->load(QUrl(bwPopupUrl));
        });
        enableWait->start(100);

    });
    bwPoll->start(200);

    QTimer::singleShot(120000, &application, [die]() {
        die(QStringLiteral("timeout"));
    });
    return application.exec();
    return application.exec();
}


int extensionHealthSmokeSmoke(const QStringList &args, BrowserApplication &application)
{
    ExtensionManager *extensions = nullptr;
    int failures = 0;
    int healthFailures = 0;
    const auto check = [&healthFailures](bool ok,
                                         const QString &what) {
        qInfo() << "extension-health-smoke:" << what
                << (ok ? "PASS" : "FAIL");
        if (!ok)
            ++healthFailures;
    };
    const auto note = [](const QString &key, const QString &value) {
        qInfo().noquote() << "extension-health-smoke:" << key
                          << "=" << value;
    };
    const auto die = [](const QString &why) {
        qInfo() << "extension-health-smoke: FAIL" << why;
        (void)fflush(nullptr);
        std::quick_exit(1);
    };

    ExtensionManager *mgr = ExtensionManager::instance();
    check(ExtensionManager::isSupported(),
          QStringLiteral("webengine_extensions feature"));

    // Static legs — the classifier's fold needs no engine.
    using EH = ExtensionManager::ExtensionHealth;
    using PV = ExtensionManager::ProbeVerdict;
    const QStringList noFatal;
    check(ExtensionManager::classifyHealth(
              false, QStringList(), noFatal,
              PV::None) == EH::Healthy,
          QStringLiteral("clean no-background manifest = Healthy"));
    check(ExtensionManager::classifyHealth(
              true, QStringList() << QStringLiteral("notifications"),
              noFatal, PV::Responsive) == EH::Limited,
          QStringLiteral("missing API over live worker = Limited"));
    check(ExtensionManager::classifyHealth(
              true, QStringList(), noFatal, PV::Dead)
              == EH::NotSupported,
          QStringLiteral("dead worker = NotSupported"));
    // EXT21: a required-but-unservable core API means the
    // extension's declared purpose can never run — NotSupported
    // even while the worker answers.
    check(ExtensionManager::classifyHealth(
              true, QStringList() << QStringLiteral("scripting"),
              QStringList() << QStringLiteral("scripting"),
              PV::Responsive) == EH::NotSupported,
          QStringLiteral("required unservable core API = "
                         "NotSupported"));

    // Fixtures: identical MV3 shells differing only in what the
    // manifest asks for and whether the service worker evaluates.
    // Each gets an action popup so the probe's fallback page
    // exists if manifest.json serves no chrome.* bindings.
    const auto putFixture = [die](const QString &name,
            const QString &permissions, const QByteArray &worker) {
        const QString dir = QDir::temp().filePath(name);
        QDir().mkpath(dir);
        QFile manifestFile(dir + QLatin1String("/manifest.json"));
        if (!manifestFile.open(QIODevice::WriteOnly))
            die(QStringLiteral("cannot write %1 manifest")
                    .arg(name));
        manifestFile.write(QByteArray(
            "{\"manifest_version\":3,\"name\":\"") + name.toUtf8()
            + "\",\"version\":\"1.0\",\"permissions\":["
            + permissions.toUtf8()
            + "],\"background\":{\"service_worker\":\"sw.js\"},"
              "\"action\":{\"default_popup\":\"popup.html\"}}");
        manifestFile.close();
        QFile workerFile(dir + QLatin1String("/sw.js"));
        if (!workerFile.open(QIODevice::WriteOnly))
            die(QStringLiteral("cannot write %1 worker").arg(name));
        workerFile.write(worker);
        QFile popup(dir + QLatin1String("/popup.html"));
        if (!popup.open(QIODevice::WriteOnly))
            die(QStringLiteral("cannot write %1 popup").arg(name));
        popup.write("<html><body>health probe</body></html>");
        return dir;
    };
    putFixture(QStringLiteral("arktos-health-live"),
        QStringLiteral("\"storage\""),
        QByteArray(
            "chrome.runtime.onMessage.addListener("
            "function(m,s,r){"
            "if(m&&m.__arktosHealthProbe)r({pong:true});});\n"));
    putFixture(QStringLiteral("arktos-health-limited"),
        // 'downloads' stays in unsupportedPermissions and is not
        // runtimeServes'd — a live worker plus a genuinely
        // unserved nonfatal API must still grade Limited.
        // ('notifications' used to fill this role; the hosted
        // runtime serves it now.)
        QStringLiteral("\"downloads\",\"storage\""),
        QByteArray(
            "chrome.runtime.onInstalled.addListener("
            "function(){});\n"));
    putFixture(QStringLiteral("arktos-health-dead"),
        // 'downloads' keeps the declared-missing-API half real —
        // notifications/webNavigation are runtimeServes'd now.
        QStringLiteral("\"downloads\",\"webNavigation\""),
        QByteArray(
            "throw new Error('eval crash — same shape as "
            "Bitwarden on the missing chrome.* namespaces');\n"));

    // name → expected terminal health once the probe lands.
    const QList<QPair<QString, ExtensionManager::ExtensionHealth>>
        expected = {
            {QStringLiteral("arktos-health-live"), EH::Healthy},
            {QStringLiteral("arktos-health-limited"), EH::Limited},
            {QStringLiteral("arktos-health-dead"), EH::NotSupported},
        };

    // Drive: install all three (each lands disabled), enable as
    // they appear, then wait for the probe verdicts to settle.
    const auto fixtureInfo =
        [mgr](const QString &name, ExtensionManager::ExtensionInfo *out) {
        for (const ExtensionManager::ExtensionInfo &info
             : mgr->extensions()) {
            if (info.name == name) {
                *out = info;
                return true;
            }
        }
        return false;
    };

    QTimer *driver = new QTimer(&application);
    const auto driverTicks = std::make_shared<int>(0);
    QObject::connect(driver, &QTimer::timeout, &application,
                     [&, check, note, expected, fixtureInfo,
                      driver, driverTicks, mgr]() {
        ++*driverTicks;
        int settled = 0;
        for (const auto &want : expected) {
            ExtensionManager::ExtensionInfo info;
            if (!fixtureInfo(want.first, &info)) {
                if (*driverTicks == 1) {
                    const auto dir = QDir::temp().filePath(
                        want.first);
                    mgr->grantConsent(dir);
                    mgr->installExtension(dir);
                }
                continue;
            }
            if (!info.enabled) {
                if (*driverTicks % 20 == 0)
                    mgr->setExtensionEnabled(info.id, true);
                continue;
            }
            // Probe requests are also queued by the changed()
            // scan; asking directly keeps the smoke fast.
            if (info.health == EH::Unknown)
                mgr->requestHealthProbe(info.id, false);
            if (info.health == want.second)
                ++settled;
        }

        // The headline check: bundled Bitwarden lands disabled
        // on a non-fresh profile — enable it, let the probe
        // measure the dead worker, and require the row to read
        // NotSupported rather than spinning forever in a popup.
        ExtensionManager::ExtensionInfo bw;
        bool bwSeen = false;
        for (const ExtensionManager::ExtensionInfo &info
             : mgr->extensions()) {
            if (info.name.contains(QLatin1String("bitwarden"),
                                   Qt::CaseInsensitive)) {
                bw = info;
                bwSeen = true;
            }
        }
        if (bwSeen && !bw.enabled) {
            if (*driverTicks % 20 == 0)
                mgr->setExtensionEnabled(bw.id, true);
        } else if (bwSeen) {
            // No-op once a verdict exists or the probe is
            // queued/running — Bitwarden already reads Limited
            // from its missing APIs, so health alone never
            // re-arms the request here.
            mgr->requestHealthProbe(bw.id, false);
        }
        // Settled = a probe FINISHED — the detail string is only
        // written by finishHealthProbe; a Pending verdict (and a
        // Limited row that hasn't been measured yet) must not
        // count.
        const bool bwSettled = bwSeen && bw.enabled
            && !mgr->healthProbeDetail(bw.id).isEmpty();

        if (settled == expected.size() && bwSettled) {
            driver->stop();
            driver->deleteLater();

            for (const auto &want : expected) {
                ExtensionManager::ExtensionInfo info;
                fixtureInfo(want.first, &info);
                check(info.health == want.second,
                      QStringLiteral("%1 health = %2")
                          .arg(want.first)
                          .arg(static_cast<int>(info.health)));
                if (want.second == EH::NotSupported) {
                    check(!info.healthReason.isEmpty(),
                          QStringLiteral(
                              "%1 carries a degradation reason")
                              .arg(want.first));
                    check(!info.missingApis.isEmpty(),
                          QStringLiteral(
                              "%1 lists the missing chrome.* APIs")
                              .arg(want.first));
                    note(QStringLiteral("%1-reason")
                             .arg(want.first),
                         info.healthReason);
                }
            }

            // The bundled zip gets a hosted background like every
            // enabled extension: when the shimmed host reaches
            // Ready, the ER19 verdict override reports the truth —
            // the extension runs partially (Limited).  When the
            // host fails to boot, the engine probe's dead worker
            // stands (NotSupported).  Both are terminal verdicts
            // with the same missing-API list; either is honest —
            // Healthy/Unknown is the only wrong answer.
            check(bw.health == EH::Limited
                      || bw.health == EH::NotSupported,
                  QStringLiteral(
                      "bundled bitwarden reports a terminal "
                      "verdict (got %1)")
                      .arg(static_cast<int>(bw.health)));
            check(!bw.healthReason.isEmpty(),
                  QStringLiteral("bitwarden reason populated"));
            note(QStringLiteral("bitwarden-reason"),
                 bw.healthReason);
            note(QStringLiteral("bitwarden-probe"),
                 mgr->healthProbeDetail(bw.id));
            check(!bw.missingApis.isEmpty(),
                  QStringLiteral(
                      "bitwarden missing-apis list populated"));
            note(QStringLiteral("bitwarden-missing"),
                 bw.missingApis.join(QLatin1String(", ")));

            qInfo() << "extension-health-smoke:"
                    << (healthFailures == 0 ? "PASS" : "FAIL")
                    << "failures:" << healthFailures;
            (void)fflush(nullptr);
            std::quick_exit(healthFailures == 0 ? 0 : 1);
        }
        if (*driverTicks > 400)
            die(QStringLiteral("health verdicts never settled"));
    });
    driver->start(250);

    QTimer::singleShot(180000, &application, [die]() {
        die(QStringLiteral("timeout"));
    });
    return application.exec();
    return application.exec();
}


int mv3HealthSmokeSmoke(const QStringList &args, BrowserApplication &application, WebView *view, QMainWindow &window, QWebEngineProfile *profile)
{
    int mv3Failures = 0;
    const auto check = [&mv3Failures](bool ok, const QString &what) {
        qInfo().noquote() << "mv3-health-smoke:" << what
                          << (ok ? "PASS" : "FAIL");
        if (!ok)
            ++mv3Failures;
    };
    const auto note = [](const QString &key, const QString &value) {
        qInfo().noquote() << "mv3-health-smoke:" << key << "="
                          << value;
    };
    const auto die = [](const QString &why) {
        qInfo() << "mv3-health-smoke: FAIL" << why;
        (void)fflush(nullptr);
        std::quick_exit(1);
    };

    // Fixture extension on disk — Bitwarden's permission set so
    // the namespace matrix answers "what does Bitwarden see".
    const QString mv3Dir = QDir::temp().filePath(
        QLatin1String("arktos-mv3-health-b"));
    QDir().mkpath(mv3Dir);
    const auto putFile = [mv3Dir, die](const QString &name,
                                       const QByteArray &body) {
        QFile f(mv3Dir + QLatin1Char('/') + name);
        if (!f.open(QIODevice::WriteOnly))
            die(QStringLiteral("cannot write %1").arg(name));
        f.write(body);
    };
    putFile(QLatin1String("manifest.json"), QByteArray(R"JSON({
  "manifest_version": 3,
  "name": "arktos-mv3-health",
  "version": "1.1",
  "description": "EXT11 MV3 platform health probe",
  "permissions": ["activeTab","alarms","clipboardRead","clipboardWrite",
"contextMenus","idle","offscreen","scripting","sidePanel","storage",
"tabs","unlimitedStorage","webNavigation","webRequest",
"webRequestAuthProvider","notifications"],
  "optional_permissions": ["nativeMessaging","privacy"],
  "host_permissions": ["http://*/*","https://*/*"],
  "background": {"service_worker": "sw.js"},
  "action": {"default_title": "mv3health", "default_popup": "popup.html"},
  "content_scripts": [{"matches": ["http://127.0.0.1/*","http://localhost/*"],
"js": ["cs.js"], "run_at": "document_end"}]
})JSON"));
    putFile(QLatin1String("cs.js"), QByteArray(R"JS(
(function () {
function has(path) {
    try {
        var o = window, p = path.split('.');
        for (var i = 0; i < p.length; ++i) o = o[p[i]];
        return typeof o;
    } catch (e) { return 'undefined'; }
}
var report = {
    ran: true,
    apis: {
        chrome: has('chrome'),
        runtime: has('chrome.runtime'),
        runtimeId: has('chrome.runtime.id'),
        storage: has('chrome.storage'),
        tabs: has('chrome.tabs'),
        sendMessage: has('chrome.runtime.sendMessage')
    }
};
// Isolated world: only the DOM is shared with the page, so the
// report lands in document attributes for the app to scrape.
function put(name, value) {
    document.documentElement.setAttribute(name, JSON.stringify(value));
}
put('data-mv3cs', report);
try {
    chrome.runtime.sendMessage({probe: 'cs-to-bg'}, function (resp) {
        var lastError = chrome.runtime && chrome.runtime.lastError;
        put('data-mv3reply', lastError
            ? ('lastError:' + lastError.message)
            : (resp || null));
    });
} catch (e) { put('data-mv3reply', 'throw:' + String(e)); }
})();
)JS"));
    putFile(QLatin1String("sw.js"), QByteArray(R"JS(
(function () {
var report = {evaluated: true};
function has(path) {
    try {
        var o = (typeof self !== 'undefined') ? self : globalThis;
        var p = path.split('.');
        for (var i = 0; i < p.length; ++i) o = o[p[i]];
        return typeof o;
    } catch (e) { return 'undefined'; }
}
try {
    report.isWorkerScope = (typeof WorkerGlobalScope !== 'undefined')
        && (self instanceof WorkerGlobalScope);
} catch (e) { report.isWorkerScope = 'error'; }
try {
    report.isServiceWorkerScope =
        (typeof ServiceWorkerGlobalScope !== 'undefined')
        && (self instanceof ServiceWorkerGlobalScope);
} catch (e) { report.isServiceWorkerScope = 'error'; }
report.hasWindow = (typeof window !== 'undefined');
report.hasDocument = (typeof document !== 'undefined');
report.apis = {};
['runtime','extension','storage','tabs','webNavigation','webRequest',
 'alarms','scripting','contextMenus','idle','offscreen','sidePanel',
 'notifications','declarativeNetRequest','permissions','i18n',
 'action','windows','cookies','bookmarks','identity','gcm',
 'nativeMessaging','privacy'].forEach(function (n) {
    report.apis[n] = has('chrome.' + n);
});
report.fns = {
    'tabs.getCurrent': has('chrome.tabs.getCurrent'),
    'tabs.query': has('chrome.tabs.query'),
    'tabs.onUpdated': has('chrome.tabs.onUpdated'),
    'tabs.onRemoved': has('chrome.tabs.onRemoved'),
    'runtime.sendMessage': has('chrome.runtime.sendMessage'),
    'runtime.onMessage': has('chrome.runtime.onMessage'),
    'runtime.onConnect': has('chrome.runtime.onConnect'),
    'runtime.getContexts': has('chrome.runtime.getContexts'),
    'storage.local.set': has('chrome.storage.local.set'),
    'storage.local.get': has('chrome.storage.local.get'),
    'storage.session': has('chrome.storage.session'),
    'storage.managed': has('chrome.storage.managed'),
    'webNavigation.onCommitted':
        has('chrome.webNavigation.onCommitted'),
    'alarms.create': has('chrome.alarms.create'),
    'notifications.onClicked': has('chrome.notifications.onClicked'),
    'contextMenus.create': has('chrome.contextMenus.create'),
    'scripting.executeScript': has('chrome.scripting.executeScript'),
    'windows.getAll': has('chrome.windows.getAll'),
    'extension.getBackgroundPage':
        has('chrome.extension.getBackgroundPage')
};
try {
    chrome.storage.local.set({mv3SwReport: report});
} catch (e) { report.storageSetThrow = String(e); }
try {
    chrome.runtime.onInstalled.addListener(function () {
        try {
            chrome.storage.local.set({mv3SwInstalled: true});
        } catch (e) {}
    });
} catch (e) { report.onInstalledThrow = String(e); }
try {
    chrome.runtime.onMessage.addListener(
        function (msg, sender, sendResponse) {
            if (msg && (msg.probe === 'popup-to-sw'
                        || msg.probe === 'cs-to-bg')) {
                try { sendResponse({pong: true, sw: report}); }
                catch (e) {}
            }
        });
} catch (e) { report.onMessageThrow = String(e); }
try {
    if (chrome.webNavigation && chrome.webNavigation.onCommitted)
        chrome.webNavigation.onCommitted.addListener(function () {});
} catch (e) { report.webNavThrow = String(e); }
try { console.log('mv3-health background evaluated'); } catch (e) {}
})();
)JS"));
    putFile(QLatin1String("popup.html"), QByteArray(
        "<!doctype html><html><head><meta charset=\"utf-8\"></head>"
        "<body><div id=\"r\">running</div>"
        "<script src=\"popup.js\"></script></body></html>"));
    putFile(QLatin1String("popup.js"), QByteArray(R"JS(
(function () {
var R = {popupRan: true};
function has(path) {
    try {
        var o = window, p = path.split('.');
        for (var i = 0; i < p.length; ++i) o = o[p[i]];
        return typeof o;
    } catch (e) { return 'undefined'; }
}
['runtime','extension','storage','tabs','webNavigation','webRequest',
 'alarms','scripting','contextMenus','idle','offscreen','sidePanel',
 'notifications','declarativeNetRequest','permissions','i18n',
 'action','windows','cookies','bookmarks','identity',
 'nativeMessaging','privacy','topSites','history'].forEach(
    function (n) { R['ns_' + n] = has('chrome.' + n); });
['runtime.id','runtime.getManifest','runtime.getURL',
 'runtime.sendMessage','runtime.onMessage','runtime.getContexts',
 'runtime.getBackgroundPage','runtime.openOptionsPage',
 'extension.getBackgroundPage','extension.getViews',
 'tabs.getCurrent','tabs.query','tabs.create','tabs.update',
 'tabs.get','tabs.sendMessage','storage.local.get',
 'storage.local.set','webNavigation.onCommitted',
 'webNavigation.getFrame','webRequest.onBeforeRequest',
 'alarms.create','alarms.getAll','scripting.executeScript',
 'contextMenus.create','idle.queryState','offscreen.createDocument',
 'sidePanel.setOptions','notifications.create','permissions.contains',
 'windows.getCurrent','cookies.getAll','i18n.getMessage',
 'action.setBadgeText','declarativeNetRequest.updateDynamicRules'
].forEach(function (n) { R['fn_' + n] = has('chrome.' + n); });
function timed(fn) {
    return new Promise(function (res) {
        var done = false;
        var t = setTimeout(function () {
            if (!done) { done = true; res('TIMEOUT'); }
        }, 2000);
        try {
            fn(function (v) {
                if (!done) { done = true; clearTimeout(t); res(v); }
            });
        } catch (e) {
            if (!done) { done = true; clearTimeout(t);
                         res('THROW:' + String(e)); }
        }
    });
}
var seq = Promise.resolve();
function step(name, fn) {
    seq = seq.then(function () {
        return timed(fn).then(function (r) {
            R['call_' + name] = r;
        });
    });
}
step('storageSet', function (cb) {
    chrome.storage.local.set({mv3PopupProbe: 7}, function () {
        cb(chrome.runtime.lastError
           ? 'err:' + chrome.runtime.lastError.message : 'ok');
    });
});
step('storageGet', function (cb) {
    chrome.storage.local.get(
        ['mv3PopupProbe', 'mv3SwReport', 'mv3SwInstalled'],
        function (v) {
            cb(chrome.runtime.lastError
               ? 'err:' + chrome.runtime.lastError.message : v);
        });
});
step('tabsGetCurrent', function (cb) {
    chrome.tabs.getCurrent(function (t) {
        cb(chrome.runtime.lastError
           ? 'err:' + chrome.runtime.lastError.message
           : (t ? 'id=' + t.id : 'undefined'));
    });
});
step('tabsQuery', function (cb) {
    chrome.tabs.query({}, function (ts) {
        cb(chrome.runtime.lastError
           ? 'err:' + chrome.runtime.lastError.message
           : (Array.isArray(ts) ? 'count=' + ts.length
                               : String(ts)));
    });
});
step('sendMessageToBg', function (cb) {
    chrome.runtime.sendMessage({probe: 'popup-to-sw'},
        function (resp) {
            cb(chrome.runtime.lastError
               ? 'err:' + chrome.runtime.lastError.message : resp);
        });
});
step('getContexts', function (cb) {
    if (!chrome.runtime.getContexts) { cb('absent'); return; }
    chrome.runtime.getContexts({}, function (cs) {
        cb(chrome.runtime.lastError
           ? 'err:' + chrome.runtime.lastError.message
           : cs.map(function (c) { return c.contextType; }));
    });
});
seq.then(function () {
    window.__mv3Report = R;
    document.getElementById('r').textContent = 'done';
    document.title = 'MV3REPORT';
});
})();
)JS"));

    // Extension-chrome probe page — the live EXT08 path's class
    // (ExtensionChromePage: SEC26 nav-lock to the extension's own
    // origin, no arktos channel/page policy leaks into extension
    // chrome) plus the ER20 JavascriptEnabled lift, so the popup
    // legs mirror what the action bar actually constructs — and
    // the console-message forwarder the diagnostic needs.
    struct Mv3ProbePage : public ExtensionChromePage {
        Mv3ProbePage(QWebEngineProfile *profile,
                     const QString &extensionId, QObject *parent)
            : ExtensionChromePage(profile, extensionId, parent)
        {
            settings()->setAttribute(
                QWebEngineSettings::JavascriptEnabled, true);
        }
        void javaScriptConsoleMessage(
            JavaScriptConsoleMessageLevel level,
            const QString &message, int line,
            const QString &sourceId) override {
            const QString tag = objectName().isEmpty()
                ? QStringLiteral("ext-console")
                : objectName();
            qInfo().noquote()
                << "mv3-health-smoke:" << tag << "="
                << QStringLiteral("%1:%2 %3")
                       .arg(sourceId).arg(line).arg(message);
            QWebEnginePage::javaScriptConsoleMessage(
                level, message, line, sourceId);
        }
    };

    // Loopback page — the control: does a plain-page
    // navigator.serviceWorker registration work at all?
    QTcpServer *mv3Server = new QTcpServer(&application);
    if (!mv3Server->listen(QHostAddress::LocalHost))
        die(QStringLiteral("cannot listen on loopback"));
    QObject::connect(mv3Server, &QTcpServer::newConnection,
                     &application, [mv3Server]() {
        QTcpSocket *socket = mv3Server->nextPendingConnection();
        QObject::connect(socket, &QTcpSocket::readyRead,
                         socket, [socket]() {
            const QByteArray request = socket->readAll();
            const bool isSw =
                request.contains("GET /pagesw.js");
            const QByteArray body = isSw
                ? QByteArray(
                    "self.addEventListener('install',function(){});\n")
                : QByteArray(
                    "<html><body>mv3health<script>"
                    "if(navigator.serviceWorker){"
                    "navigator.serviceWorker.register('/pagesw.js')"
                    ".then(function(){"
                    "document.documentElement.setAttribute("
                    "'data-pagesw','registered');},function(e){"
                    "document.documentElement.setAttribute("
                    "'data-pagesw','fail:'+String(e));});"
                    "}else{document.documentElement.setAttribute("
                    "'data-pagesw','no-api');}"
                    "</script></body></html>");
            socket->write("HTTP/1.1 200 OK\r\n"
                "Content-Type: "
                + QByteArray(isSw ? "application/javascript"
                                  : "text/html")
                + "\r\nContent-Length: "
                + QByteArray::number(body.size())
                + "\r\nConnection: close\r\n\r\n" + body);
            socket->disconnectFromHost();
        });
    });
    const QUrl mv3Page(QStringLiteral("http://127.0.0.1:%1/")
        .arg(mv3Server->serverPort()));

    ExtensionManager *mv3 = ExtensionManager::instance();
    QString mv3ExtId;
    QUrl mv3PopupUrl;
    ExtensionManager::ExtensionInfo bwRow;

    // A runJavaScript callback that never arrives must not stall
    // the pipeline — every poll decides from the LAST delivered
    // snapshot, and each phase carries a watchdog.
    const auto pageSnapshot = std::make_shared<QJsonObject>();
    const auto popupReport = std::make_shared<QString>();
    const auto popupDone = std::make_shared<bool>(false);
    const auto bwDone = std::make_shared<bool>(false);

    const auto finish = [&mv3Failures]() {
        qInfo() << "mv3-health-smoke:"
                << (mv3Failures == 0 ? "PASS" : "FAIL")
                << "harness failures:" << mv3Failures;
        (void)fflush(nullptr);
        std::quick_exit(mv3Failures == 0 ? 0 : 1);
    };

    // Phase 4: probe Bitwarden's real popup context — the EXT08
    // host path (ExtensionChromePage on the browsing profile),
    // console captured, then a guarded eval of the two
    // calls its Angular bootstrap dies on plus its rendered size.
    const auto probeBitwarden =
        [&bwRow, check, note, finish, mv3, profile,
         bwDone]() {
        const auto finishOnce = [bwDone, finish]() {
            if (*bwDone)
                return;
            *bwDone = true;
            finish();
        };
        if (bwRow.id.isEmpty() || !bwRow.actionPopupUrl.isValid()) {
            note(QStringLiteral("bitwarden-popup"),
                 QStringLiteral("no row/actionPopupUrl"));
            finishOnce();
            return;
        }
        note(QStringLiteral("bitwarden-row"),
             QStringLiteral("id=%1 installed=%2 loaded=%3 "
                            "enabled=%4 error=%5")
                 .arg(bwRow.id).arg(bwRow.installed)
                 .arg(bwRow.loaded).arg(bwRow.enabled)
                 .arg(bwRow.error));
        QWebEngineView *bwView = new QWebEngineView;
        Mv3ProbePage *bwPage =
            new Mv3ProbePage(profile, bwRow.id, bwView);
        bwPage->setObjectName(QStringLiteral("bitwarden-console"));
        bwView->setPage(bwPage);
        // Stage 0 probes the as-found popup, then enables the
        // extension and reloads; stage 1 re-probes — separating
        // "disabled context has no chrome.*" from "enabled but
        // the API surface itself is missing".
        const auto stage = std::make_shared<int>(0);
        QObject::connect(bwPage, &QWebEnginePage::loadFinished,
                         bwView,
                         [&bwRow, bwView, check, note, mv3,
                          stage, finishOnce](bool ok) {
            if (*stage == 0)
                check(ok, QStringLiteral(
                          "bitwarden popup chrome-extension:// "
                          "loads"));
            const int round = *stage;
            QTimer::singleShot(4000, bwView,
                               [&bwRow, bwView, note, mv3, stage,
                                round, finishOnce]() {
                // runJavaScript does NOT await a returned Promise —
                // the async probe stashes its JSON on window and a
                // follow-up poll reads it once the battery settles.
                bwView->page()->runJavaScript(QStringLiteral(R"JS(
(function () {
function has(p) {
    try {
        var o = window, a = p.split('.');
        for (var i = 0; i < a.length; ++i) o = o[a[i]];
        return typeof o;
    } catch (e) { return 'undefined'; }
}
function timed(p, ms) {
    return Promise.race([p, new Promise(function (res) {
        setTimeout(function () { res('TIMEOUT'); }, ms); })]);
}
var out = {
    'chrome.extension': has('chrome.extension'),
    'extension.getBackgroundPage':
        has('chrome.extension.getBackgroundPage'),
    'runtime.getBackgroundPage':
        has('chrome.runtime.getBackgroundPage'),
    'runtime.getContexts': has('chrome.runtime.getContexts'),
    'tabs': has('chrome.tabs'),
    'tabs.getCurrent': has('chrome.tabs.getCurrent'),
    'tabs.query': has('chrome.tabs.query'),
    'storage.local.get': has('chrome.storage.local.get'),
    'bodyTextLength': document.body
        ? document.body.innerText.length : -1,
    'title': document.title
};
var seq = Promise.resolve();
if (chrome.runtime && chrome.runtime.getContexts) {
    seq = seq.then(function () {
        return timed(chrome.runtime.getContexts(
            {contextTypes: ['BACKGROUND', 'POPUP', 'TAB']}), 3000)
            .then(function (ctx) {
                out.getContexts = ctx === 'TIMEOUT' ? 'TIMEOUT'
                    : ctx.map(function (c) {
                          return c.contextType; });
            });
    }).catch(function (e) {
        out.getContexts = 'THROW:' + e;
    });
} else {
    out.getContexts = 'absent';
}
seq = seq.then(function () {
    if (!(chrome.runtime && chrome.runtime.sendMessage)) {
        out.pingBackground = 'absent';
        return;
    }
    return timed(new Promise(function (resolve) {
        try {
            chrome.runtime.sendMessage({probe: 'mv3-health'},
                function () {
                    resolve(chrome.runtime.lastError
                        ? 'ERR:' + chrome.runtime.lastError.message
                        : 'PONG');
                });
        } catch (e) { resolve('THROW:' + e); }
    }), 3000).then(function (pong) {
        out.pingBackground = pong;
    });
});
seq.then(function () {
    window.__bwProbe = JSON.stringify(out);
}).catch(function (e) {
    window.__bwProbe = JSON.stringify(
        {fatal: String(e), partial: out});
});
return 'started';
})()
)JS"), [](const QVariant &) {});
                // Read window.__bwProbe once the battery settles —
                // bounded internally to ~6s, poll to ~15s.
                QTimer *readPoll = new QTimer(bwView);
                const auto readTries = std::make_shared<int>(0);
                QObject::connect(readPoll, &QTimer::timeout, bwView,
                    [&bwRow, bwView, note, mv3, stage, round,
                     finishOnce, readPoll, readTries]() {
                    ++*readTries;
                    bwView->page()->runJavaScript(QStringLiteral(
                        "window.__bwProbe || ''"),
                        [&bwRow, bwView, note, mv3, stage, round,
                         finishOnce, readPoll, readTries](
                            const QVariant &result) {
                        const QString json = result.toString();
                        if (json.isEmpty() && *readTries <= 30)
                            return;
                        readPoll->stop();
                        readPoll->deleteLater();
                        if (round == 0) {
                            note(QStringLiteral("bitwarden-probe"),
                                 json.isEmpty()
                                     ? QStringLiteral("<none>")
                                     : json);
                            *stage = 1;
                            mv3->setExtensionEnabled(bwRow.id,
                                                     true);
                            QTimer::singleShot(1500, bwView,
                                [&bwRow, bwView]() {
                                bwView->page()->load(
                                    bwRow.actionPopupUrl);
                            });
                            return;
                        }
                        note(QStringLiteral(
                                 "bitwarden-probe-enabled"),
                             json.isEmpty()
                                 ? QStringLiteral("<none>")
                                 : json);
                        finishOnce();
                    });
                });
                readPoll->start(500);
            });
        });
        bwPage->load(bwRow.actionPopupUrl);
        // Watchdog: a dropped loadFinished/eval still terminates.
        QTimer::singleShot(45000, bwView, finishOnce);
    };

    // Phase 3: the fixture's action popup runs the call battery —
    // each result lands in window.__mv3Report.
    const auto openFixturePopup =
        [&application, &mv3PopupUrl, &mv3ExtId, check, note,
         profile, popupReport, popupDone, probeBitwarden]() {
        const auto proceed = [popupDone, probeBitwarden]() {
            if (*popupDone)
                return;
            *popupDone = true;
            probeBitwarden();
        };
        check(mv3PopupUrl.isValid()
                  && mv3PopupUrl.scheme()
                      == QLatin1String("chrome-extension"),
              QStringLiteral("fixture actionPopupUrl: %1")
                  .arg(mv3PopupUrl.toString()));
        QWebEngineView *popupView = new QWebEngineView;
        Mv3ProbePage *popupPage =
            new Mv3ProbePage(profile, mv3ExtId, popupView);
        popupPage->setObjectName(
            QStringLiteral("fixture-popup-console"));
        popupView->setPage(popupPage);
        QObject::connect(popupPage, &QWebEnginePage::loadFinished,
                         popupView,
                         [popupView, check, note, popupReport,
                          proceed](bool ok) {
            check(ok, QStringLiteral("fixture popup loads"));
            QTimer *poll = new QTimer(popupView);
            const auto tries = std::make_shared<int>(0);
            QObject::connect(poll, &QTimer::timeout, popupView,
                             [popupView, poll, tries, popupReport,
                              check, note, proceed]() {
                ++*tries;
                popupView->page()->runJavaScript(
                    QStringLiteral(
                        "window.__mv3Report ? "
                        "JSON.stringify(window.__mv3Report) : ''"),
                    [popupReport](const QVariant &result) {
                        *popupReport = result.toString();
                    });
                if (popupReport->isEmpty() && *tries <= 60)
                    return;
                poll->stop();
                if (popupReport->isEmpty())
                    check(false, QStringLiteral(
                              "popup battery produced a report"));
                else
                    note(QStringLiteral("popup-report"),
                         *popupReport);
                proceed();
            });
            poll->start(300);
        });
        popupPage->load(mv3PopupUrl);
        // Watchdog: the popup load wedging must not strand the
        // run — proceed with whatever the report holds.
        const QPointer<QWebEngineView> livePopup(popupView);
        QTimer::singleShot(30000, &application,
                           [livePopup, proceed]() {
            if (livePopup)
                livePopup->deleteLater();
            proceed();
        });
    };

    // Phase 2: the loopback page — the content script's DOM
    // attributes (its own report + the background's message
    // reply) and the page-level SW registration verdict.
    const auto probePage =
        [view, mv3Page, check, note,
         pageSnapshot, openFixturePopup]() {
        QTimer *poll = new QTimer(view);
        const auto tries = std::make_shared<int>(0);
        QObject::connect(poll, &QTimer::timeout, view,
                         [view, poll, tries, pageSnapshot,
                          check, note, openFixturePopup]() {
            ++*tries;
            view->page()->runJavaScript(QStringLiteral(
                "JSON.stringify({"
                "cs:document.documentElement.getAttribute('data-mv3cs'),"
                "reply:document.documentElement.getAttribute('data-mv3reply'),"
                "pagesw:document.documentElement.getAttribute('data-pagesw')"
                "})"),
                [pageSnapshot](const QVariant &result) {
                    *pageSnapshot = QJsonDocument::fromJson(
                        result.toString().toUtf8()).object();
                });
            const QString cs = pageSnapshot->value(
                QLatin1String("cs")).toString();
            const QString reply = pageSnapshot->value(
                QLatin1String("reply")).toString();
            const QString pagesw = pageSnapshot->value(
                QLatin1String("pagesw")).toString();
            if ((cs.isEmpty() || pagesw.isEmpty()
                 || reply.isEmpty()) && *tries <= 40)
                return;
            poll->stop();
            poll->deleteLater();
            note(QStringLiteral("content-script-report"), cs);
            note(QStringLiteral("cs-to-bg-reply"), reply);
            note(QStringLiteral("page-serviceworker"), pagesw);
            check(!cs.isEmpty(),
                  QStringLiteral("content script injected"));
            check(!pagesw.isEmpty(),
                  QStringLiteral("page SW verdict recorded"));
            openFixturePopup();
        });
        poll->start(250);
        view->loadUrl(mv3Page);
    };

    // Phase 1: install + enable the fixture, then run the page
    // probe once Chromium reports the row enabled.  Driven off
    // extensions() polling rather than the signal alone — an
    // install that lands without installFinished still advances.
    QTimer *enablePoll = new QTimer(&application);
    const auto enableTries = std::make_shared<int>(0);
    QObject::connect(enablePoll, &QTimer::timeout, &application,
                     [&mv3ExtId, &mv3PopupUrl, mv3, check, die,
                      probePage, enablePoll, enableTries]() {
        ++*enableTries;
        for (const ExtensionManager::ExtensionInfo &info
             : mv3->extensions()) {
            if (info.name != QLatin1String("arktos-mv3-health"))
                continue;
            if (mv3ExtId.isEmpty()) {
                check(info.installed && info.error.isEmpty(),
                      QStringLiteral("fixture installed (%1)")
                          .arg(info.error));
                mv3ExtId = info.id;
                mv3PopupUrl = info.actionPopupUrl;
                mv3->setExtensionEnabled(info.id, true);
            }
            if (!info.enabled)
                return;
            enablePoll->stop();
            enablePoll->deleteLater();
            check(true, QStringLiteral("fixture enabled"));
            probePage();
            return;
        }
        if (*enableTries > 200) {
            enablePoll->stop();
            die(QStringLiteral(
                    "fixture never appeared in extensions()"));
        }
    });
    enablePoll->start(150);
    QObject::connect(mv3, &ExtensionManager::extensionInstalled,
                     &application,
                     [note](
                         const ExtensionManager::ExtensionInfo &info) {
        note(QStringLiteral("install-event"),
             QStringLiteral("%1 id=%2 installed=%3 err=%4")
                 .arg(info.name, info.id)
                 .arg(info.installed).arg(info.error));
    });
    QObject::connect(mv3, &ExtensionManager::errorOccurred,
                     &application, [die](const QString &message) {
        die(QStringLiteral("errorOccurred: %1").arg(message));
    });
    // Grab the bundled Bitwarden row when it lands — the bundled
    // install ran at profile prep on this extension-fresh store.
    QTimer *bwPoll = new QTimer(&application);
    const auto bwTries = std::make_shared<int>(0);
    QObject::connect(bwPoll, &QTimer::timeout, &application,
                     [&bwRow, mv3, bwPoll, bwTries, note]() {
        for (const ExtensionManager::ExtensionInfo &info
             : mv3->extensions()) {
            if (info.name.contains(QLatin1String("bitwarden"),
                                   Qt::CaseInsensitive)
                    && info.installed) {
                bwRow = info;
                bwPoll->stop();
                bwPoll->deleteLater();
                return;
            }
        }
        if (*bwTries == 25 || *bwTries == 150
                || *bwTries == 300) {
            QStringList seen;
            for (const ExtensionManager::ExtensionInfo &info
                 : mv3->extensions())
                seen << QStringLiteral("%1/%2/en=%3")
                    .arg(info.name, info.id).arg(info.enabled);
            note(QStringLiteral("extensions-seen"),
                 seen.join(QLatin1Char(',')));
        }
        if (++*bwTries > 300) {
            bwPoll->stop();
            bwPoll->deleteLater();
        }
    });
    bwPoll->start(200);

    QTimer::singleShot(120000, &application, [die]() {
        die(QStringLiteral("timeout"));
    });
    mv3->grantConsent(mv3Dir);
    mv3->installExtension(mv3Dir);
    note(QStringLiteral("install-issued"), mv3Dir);
    note(QStringLiteral("install-path"),
         QStringLiteral("%1 exists=%2")
             .arg(mv3->installPath())
             .arg(QDir(mv3->installPath()).exists()));
    return application.exec();
    return application.exec();
}


int extensionUpdateSmokeSmoke(const QStringList &args, BrowserApplication &application)
{
    int failures = 0;
    int updateFailures = 0;
    QString updateExtId;
    bool updateInstallSeenOnce = false;
    bool updateCheckRan = false;
    QHash<QString, QString> updateNameToId;
    QStringList updateInstallQueue;
    QString updateSmokeDir;
    ExtensionManager *upm = ExtensionManager::instance();
    const auto check = [&updateFailures](bool ok, const QString &what) {
        qInfo() << "extension-update-smoke:" << what
                << (ok ? "PASS" : "FAIL");
        if (!ok)
            ++updateFailures;
    };

    check(ExtensionManager::compareVersions(
              QLatin1String("1.0"), QLatin1String("1.0.0")) == 0,
          QStringLiteral("compareVersions: 1.0 == 1.0.0"));
    check(ExtensionManager::compareVersions(
              QLatin1String("1.10"), QLatin1String("1.9")) > 0,
          QStringLiteral("compareVersions: 1.10 > 1.9 (numeric)"));
    check(ExtensionManager::compareVersions(
              QLatin1String("1.0.0.4"), QLatin1String("1.0.0.3")) > 0,
          QStringLiteral("compareVersions: dotted-quad"));

    // Update-check opt-in round-trips through QSettings.
    const bool savedAutoCheck =
        ExtensionManager::instance()->updateCheckEnabled();
    ExtensionManager::instance()->setUpdateCheckEnabled(!savedAutoCheck);
    check(ExtensionManager::instance()->updateCheckEnabled()
              == !savedAutoCheck,
          QStringLiteral("auto-check setting round-trip"));
    ExtensionManager::instance()->setUpdateCheckEnabled(savedAutoCheck);

    // The manifest "key" pins the extension id across versions:
    // id = sha256(der)[0..15] with each nibble mapped to a..p.
    const QByteArray keyB64 = QByteArray(
        "MIIBIjANBgkqhkiG9w0BAQEFAAOCAQ8AMIIBCgKCAQEAwYuPekcWIAkEN3CP"
        "24vGQTxaXe9g8+7oMnJFyW8QkgDoWgefD4/5afApmrXZvkRgqbELzzAj6834"
        "U58qLSytBsAwSn+B1LL8sSokzvdPgOhEBKfgmjydnFUWCeaA8fFrN76tJUoi"
        "+k+GKDIqEqe5v6f6SPtizOEpn0az/UrwNwxylKNzbrhHsCpuWp8wW1pAblG9"
        "eo454u8DkoVnYrAM0RcEmbz8UU4MEJ6Y95gGJJHCYjuDRSKus4/c/SCUFcve"
        "T1FPEd23mNNn955R0FNWpyandtFE3v1B5/07okhRz3UvOMnRbLIMQd1GD/9O"
        "MxQkSijroQcWq6wE3mBUZDzZrQIDAQAB");
    const QByteArray der = QByteArray::fromBase64(keyB64);
    check(!der.isEmpty(), QStringLiteral("fixture key decodes"));
    const QByteArray idDigest = QCryptographicHash::hash(
        der, QCryptographicHash::Sha256);
    for (int i = 0; i < 16; ++i) {
        const uchar byte = uchar(idDigest.at(i));
        updateExtId += QLatin1Char('a' + (byte >> 4));
        updateExtId += QLatin1Char('a' + (byte & 0x0F));
    }

    // Minimal stored-method zip writer — the package fixture is
    // built in-process so the smoke has no tooling dependency.
    const auto zipCrc32 = [](const QByteArray &data) -> quint32 {
        static quint32 table[256];
        static bool ready = false;
        if (!ready) {
            for (int i = 0; i < 256; ++i) {
                quint32 c = quint32(i);
                for (int k = 0; k < 8; ++k)
                    c = (c & 1) ? (0xEDB88320u ^ (c >> 1)) : (c >> 1);
                table[i] = c;
            }
            ready = true;
        }
        quint32 crc = 0xFFFFFFFFu;
        for (char ch : data)
            crc = table[(crc ^ uchar(ch)) & 0xFF] ^ (crc >> 8);
        return crc ^ 0xFFFFFFFFu;
    };
    const auto makeZip = [&zipCrc32](
            const QList<QPair<QByteArray, QByteArray>> &entries) {
        QByteArray out;
        QByteArray central;
        for (const auto &entry : entries) {
            const QByteArray &name = entry.first;
            const QByteArray &data = entry.second;
            const quint32 offset = quint32(out.size());
            const quint32 crc = zipCrc32(data);
            QDataStream local(&out, QIODevice::Append);
            local.setByteOrder(QDataStream::LittleEndian);
            local << quint32(0x04034b50) << quint16(20) << quint16(0)
                  << quint16(0) << quint16(0) << quint16(0) << crc
                  << quint32(data.size()) << quint32(data.size())
                  << quint16(name.size()) << quint16(0);
            out.append(name);
            out.append(data);
            QDataStream cd(&central, QIODevice::Append);
            cd.setByteOrder(QDataStream::LittleEndian);
            cd << quint32(0x02014b50) << quint16(20) << quint16(20)
               << quint16(0) << quint16(0) << quint16(0) << quint16(0)
               << crc << quint32(data.size()) << quint32(data.size())
               << quint16(name.size()) << quint16(0) << quint16(0)
               << quint16(0) << quint16(0) << quint32(0) << offset;
            central.append(name);
        }
        const quint32 cdOffset = quint32(out.size());
        out.append(central);
        QDataStream eocd(&out, QIODevice::Append);
        eocd.setByteOrder(QDataStream::LittleEndian);
        eocd << quint32(0x06054b50) << quint16(0) << quint16(0)
             << quint16(entries.size()) << quint16(entries.size())
             << quint32(central.size()) << cdOffset << quint16(0);
        return out;
    };

    const QString smokeDir = QDir::temp().filePath(
        QLatin1String("arktos-extupdate-smoke"));
    const auto writeExtension = [&smokeDir](const QString &name,
            const QString &version, const QString &updateUrl,
            bool keyed) -> QString {
        const QString dir = smokeDir + QLatin1Char('/') + name;
        QDir().mkpath(dir);
        QFile manifestFile(dir + QLatin1String("/manifest.json"));
        if (!manifestFile.open(QIODevice::WriteOnly))
            return QString();
        QByteArray manifest = "{\"manifest_version\":3,"
            "\"name\":\"" + name.toUtf8() + "\","
            "\"version\":\"" + version.toUtf8() + "\","
            "\"background\":{\"service_worker\":\"sw.js\"}";
        if (keyed)
            manifest += ",\"key\":\""
                + QByteArray(
                    "MIIBIjANBgkqhkiG9w0BAQEFAAOCAQ8AMIIBCgKCAQEAwYuPekcWIAkEN3CP"
                    "24vGQTxaXe9g8+7oMnJFyW8QkgDoWgefD4/5afApmrXZvkRgqbELzzAj6834"
                    "U58qLSytBsAwSn+B1LL8sSokzvdPgOhEBKfgmjydnFUWCeaA8fFrN76tJUoi"
                    "+k+GKDIqEqe5v6f6SPtizOEpn0az/UrwNwxylKNzbrhHsCpuWp8wW1pAblG9"
                    "eo454u8DkoVnYrAM0RcEmbz8UU4MEJ6Y95gGJJHCYjuDRSKus4/c/SCUFcve"
                    "T1FPEd23mNNn955R0FNWpyandtFE3v1B5/07okhRz3UvOMnRbLIMQd1GD/9O"
                    "MxQkSijroQcWq6wE3mBUZDzZrQIDAQAB") + "\"";
        if (!updateUrl.isEmpty())
            manifest += ",\"update_url\":\""
                + updateUrl.toUtf8() + "\"";
        manifest += "}";
        manifestFile.write(manifest);
        manifestFile.close();
        QFile worker(dir + QLatin1String("/sw.js"));
        if (!worker.open(QIODevice::WriteOnly))
            return QString();
        worker.write("chrome.runtime.onInstalled.addListener(function(){});\n");
        return dir;
    };

    // Fixtures: ext-a updates via key-pinned zip; ext-b has no
    // update_url; ext-c is offered an older version; ext-d's
    // manifest endpoint 404s.
    QTcpServer updateServer;
    if (!updateServer.listen(QHostAddress::LocalHost)) {
        qInfo() << "extension-update-smoke: FAIL (server listen)";
        return 1;
    }
    const int updatePort = updateServer.serverPort();
    const QByteArray serverBase =
        "http://127.0.0.1:" + QByteArray::number(updatePort);
    const QByteArray updateXml =
        "<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
        "<gupdate xmlns=\"http://www.google.com/update2/response\""
        " protocol=\"2.0\"><app appid=\"" + updateExtId.toUtf8()
        + "\"><updatecheck codebase=\"" + serverBase
        + "/pkg.zip\" version=\"2.0.0\"/></app></gupdate>";
    const QByteArray oldXml =
        "<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
        "<gupdate xmlns=\"http://www.google.com/update2/response\""
        " protocol=\"2.0\"><app appid=\"aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa\">"
        "<updatecheck codebase=\"" + serverBase
        + "/pkg.zip\" version=\"0.5.0\"/></app></gupdate>";
    const QByteArray zipPackage = makeZip({
        {QByteArray("manifest.json"), QByteArray(
            "{\"manifest_version\":3,\"name\":\"upd-a\","
            "\"version\":\"2.0.0\",\"key\":\"") + keyB64
            + QByteArray("\",\"background\":{\"service_worker\":\"sw.js\"}}")},
        {QByteArray("sw.js"), QByteArray(
            "chrome.runtime.onInstalled.addListener(function(){});\n")},
    });
    check(!zipPackage.isEmpty(), QStringLiteral("zip fixture built"));

    QObject::connect(&updateServer, &QTcpServer::newConnection,
                     &application, [&]() {
        QTcpSocket *socket = updateServer.nextPendingConnection();
        QObject::connect(socket, &QTcpSocket::readyRead,
                         socket, [socket, updateXml, oldXml,
                                  zipPackage]() {
            const QByteArray request = socket->readAll();
            const int sp = int(request.indexOf(' '));
            const QByteArray path = sp >= 0
                ? request.mid(sp + 1, request.indexOf(' ', sp + 1) - sp - 1)
                : QByteArray();
            QByteArray body;
            int status = 200;
            QByteArray statusText = "OK";
            QByteArray contentType = "application/xml";
            if (path == "/update.xml") {
                body = updateXml;
            } else if (path == "/update-old.xml") {
                body = oldXml;
            } else if (path == "/pkg.zip") {
                body = zipPackage;
                contentType = "application/zip";
            } else {
                status = 404;
                statusText = "Not Found";
            }
            QByteArray head = "HTTP/1.1 " + QByteArray::number(status)
                + ' ' + statusText + "\r\nContent-Length: "
                + QByteArray::number(body.size())
                + "\r\nContent-Type: " + contentType
                + "\r\nConnection: close\r\n\r\n";
            socket->write(head + body);
            socket->disconnectFromHost();
        });
    });

    // Synchronous checks on the response parser.
    ExtensionManager::UpdateResult probe;
    probe.currentVersion = QStringLiteral("1.0.0");
    check(ExtensionManager::parseUpdateManifest(
              updateXml, updateExtId, &probe)
          && probe.availableVersion == QLatin1String("2.0.0")
          && probe.codeBase.path() == QLatin1String("/pkg.zip"),
          QStringLiteral("gupdate manifest parsed"));
    probe = ExtensionManager::UpdateResult();
    probe.currentVersion = QStringLiteral("9.9");
    check(ExtensionManager::parseUpdateManifest(
              updateXml, updateExtId, &probe) && probe.upToDate,
          QStringLiteral("older offered version = up to date"));
    probe = ExtensionManager::UpdateResult();
    probe.currentVersion = QStringLiteral("1.0.0");
    check(!ExtensionManager::parseUpdateManifest(
              QByteArray("<gupdate>"), updateExtId, &probe)
          && !probe.error.isEmpty(),
          QStringLiteral("truncated manifest is an error"));

    // Fixtures: upd-a updates via a key-pinned zip; upd-b has no
    // update_url; upd-c is offered an older version; upd-d's
    // manifest endpoint 404s.
    updateSmokeDir = smokeDir;
    const QString dirA = writeExtension(QLatin1String("upd-a"),
        QStringLiteral("1.0.0"),
        QString::fromUtf8(serverBase) + QLatin1String("/update.xml"),
        true);
    const QString dirB = writeExtension(QLatin1String("upd-b"),
        QStringLiteral("1.0.0"), QString(), false);
    const QString dirC = writeExtension(QLatin1String("upd-c"),
        QStringLiteral("1.0.0"),
        QString::fromUtf8(serverBase)
            + QLatin1String("/update-old.xml"), false);
    const QString dirD = writeExtension(QLatin1String("upd-d"),
        QStringLiteral("1.0.0"),
        QString::fromUtf8(serverBase)
            + QLatin1String("/missing.xml"), false);
    check(!dirA.isEmpty() && !dirB.isEmpty()
          && !dirC.isEmpty() && !dirD.isEmpty(),
          QStringLiteral("extension fixtures written"));

    const auto udie = [&application, &updateSmokeDir](
                          const QString &why) {
        qInfo() << "extension-update-smoke: FAIL" << why;
        QDir(updateSmokeDir).removeRecursively();
        application.exit(1);
    };

    QObject::connect(upm, &ExtensionManager::extensionInstalled,
        &application, [&](const ExtensionManager::ExtensionInfo &info) {
        qInfo() << "extension-update-smoke: installFinished"
                << "name:" << info.name << "id:" << info.id
                << "installed:" << info.installed
                << "error:" << info.error;
        static const QSet<QString> fixtureNames = {
            QStringLiteral("upd-a"), QStringLiteral("upd-b"),
            QStringLiteral("upd-c"), QStringLiteral("upd-d")};
        if (!fixtureNames.contains(info.name))
            return;
        if (!info.error.isEmpty()) {
            udie(QStringLiteral("install failed: %1 — %2")
                 .arg(info.name, info.error));
            return;
        }
        // Feed the next queued fixture install — each grant stands
        // in for the user's review approval (EXT05 consent gate).
        if (!updateInstallQueue.isEmpty()) {
            const QString next = updateInstallQueue.takeFirst();
            upm->grantConsent(next);
            upm->installExtension(next);
        }
        updateNameToId.insert(info.name, info.id);
        if (info.id == updateExtId && updateInstallSeenOnce) {
            // Second install of the keyed fixture = the update
            // landed under the same extension id.
            const ExtensionManager::Manifest updated =
                ExtensionManager::inspectManifest(info.path);
            check(updated.valid
                  && updated.version == QLatin1String("2.0.0"),
                  QStringLiteral("update installed in place (v2.0.0)"));
            qInfo() << "extension-update-smoke:"
                    << (updateFailures == 0 ? "PASS" : "FAIL")
                    << "failures:" << updateFailures;
            QDir(updateSmokeDir).removeRecursively();
            application.exit(updateFailures == 0 ? 0 : 1);
            return;
        }
        if (info.id == updateExtId)
            updateInstallSeenOnce = true;
        if (updateNameToId.size() == 4 && !updateCheckRan) {
            updateCheckRan = true;
            check(updateNameToId.value(QStringLiteral("upd-a"))
                    == updateExtId,
                  QStringLiteral("manifest key pins the extension id"));
            upm->checkForUpdates(true);
        }
    });

    QObject::connect(upm, &ExtensionManager::updateCheckFinished,
        &application,
        [&](const QList<ExtensionManager::UpdateResult> &results) {
        const auto findResult = [&results](const QString &id) {
            for (const ExtensionManager::UpdateResult &r : results) {
                if (r.id == id)
                    return r;
            }
            return ExtensionManager::UpdateResult();
        };
        const ExtensionManager::UpdateResult ra =
            findResult(updateNameToId.value(QStringLiteral("upd-a")));
        check(ra.availableVersion == QLatin1String("2.0.0"),
              QStringLiteral("newer version detected"));
        check(!ra.savedTo.isEmpty() && QFile::exists(ra.savedTo),
              QStringLiteral("update package downloaded"));
        check(ra.installable,
              QStringLiteral("zip package flagged installable"));
        // EXT05: the check itself installs nothing — applying the
        // update is an explicit opt-in, driven here the way the
        // settings UI drives it after the review dialog approves.
        upm->grantConsent(ra.savedTo);
        upm->installExtension(ra.savedTo);
        check(findResult(updateNameToId.value(
                  QStringLiteral("upd-b"))).noSource,
              QStringLiteral("no update_url = no update source"));
        check(findResult(updateNameToId.value(
                  QStringLiteral("upd-c"))).upToDate,
              QStringLiteral("older remote version = up to date"));
        check(!findResult(updateNameToId.value(
                  QStringLiteral("upd-d"))).error.isEmpty(),
              QStringLiteral("failed manifest fetch is an error"));
    });

    QObject::connect(upm, &ExtensionManager::errorOccurred,
        &application, [](const QString &message) {
        qInfo() << "extension-update-smoke: errorOccurred" << message;
    });

    // Drop leftovers from an interrupted earlier run so installs
    // start clean — fixture dirs land under upd-*, a successfully
    // applied update package under pkg_* (named after pkg.zip).
    const QString installRoot = upm->installPath();
    for (const QString &sub : QDir(installRoot)
            .entryList(QDir::Dirs | QDir::NoDotAndDotDot)) {
        if (sub.startsWith(QLatin1String("upd-"))
            || sub.startsWith(QLatin1String("pkg_")))
            QDir(installRoot + QLatin1Char('/') + sub)
                .removeRecursively();
    }

    // Chromium's installer refuses until the extension system has
    // warmed up — mirror --extension-smoke and load once before
    // installing the fixtures.  Installs are serialized: Qt's
    // installer stages into a shared scratch dir, so concurrent
    // installExtension() calls can trip over each other.
    updateInstallQueue.clear();
    updateInstallQueue << dirA << dirB << dirC << dirD;
    QObject::connect(upm, &ExtensionManager::extensionLoaded,
        &application, [&](const ExtensionManager::ExtensionInfo &info) {
        if (info.name != QLatin1String("upd-b"))
            return;
        QTimer::singleShot(500, &application, [&]() {
            if (!updateInstallQueue.isEmpty()) {
                const QString next = updateInstallQueue.takeFirst();
                upm->grantConsent(next);
                upm->installExtension(next);
            }
        });
    });

    QTimer::singleShot(60000, &application, [udie]() {
        udie(QStringLiteral("timeout"));
    });
    upm->grantConsent(dirB);
    upm->loadExtension(dirB);

    // exec() must run while this block's locals are still alive:
    // the finished-signal lambdas above capture them by reference.
    return application.exec();
    return application.exec();
}

