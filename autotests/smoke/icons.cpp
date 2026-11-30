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

