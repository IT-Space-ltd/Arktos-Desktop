#ifndef HARNESS_SMOKE_H
#define HARNESS_SMOKE_H

#include <QtCore/QStringList>
#include <QtCore/QtGlobal>

class BrowserApplication;
class WebView;
class QMainWindow;
class QWebEngineProfile;
class CookieJar;
class NetworkAccessManager;
class DownloadManager;
class QCommandLineParser;
class QElapsedTimer;
class QUrl;

int iconsSmoke();
int profileWipeArmSmoke();
int profileWipeChildSmoke(BrowserApplication &application);
int profileWipeSmoke(BrowserApplication &application);
int searchGuessSmoke(BrowserApplication &application, const QStringList &args);
int appSmoke(BrowserApplication &application, const QStringList &args);
int clientcertSmoke(BrowserApplication &application, WebView *view, QMainWindow &window, QWebEngineProfile *profile, const QStringList &args);
int containerSmoke(BrowserApplication &application, QWebEngineProfile *profile, const QStringList &args);
int privacySmoke(BrowserApplication &application, WebView *view, CookieJar *cookieJar, const QStringList &args);
int urlcleanSmoke(BrowserApplication &application, WebView *view, const QStringList &args);
int refererSmoke(BrowserApplication &application, WebView *view, QWebEngineProfile *profile, const QStringList &args);
int pingSmoke(BrowserApplication &application, WebView *view, const QStringList &args);
int gpcSmoke(BrowserApplication &application, WebView *view, QWebEngineProfile *profile, const QStringList &args);
int resourceblockSmoke(BrowserApplication &application, WebView *view, const QStringList &args);
int httpsonlySmoke(BrowserApplication &application, WebView *view, QWebEngineProfile *profile, const QStringList &args, quint16 httpOnlyProxyPort);
int seclvlSmoke(BrowserApplication &application, WebView *view, QWebEngineProfile *profile, const QStringList &args);
int dohSmoke(BrowserApplication &application, WebView *view, NetworkAccessManager *networkAccessManager, const QStringList &args);
int bookmarksSmoke(BrowserApplication &application, const QStringList &args);
int searchSmoke(BrowserApplication &application, WebView *view, QMainWindow &window, NetworkAccessManager *networkAccessManager, const QStringList &args);
int adblockSmoke(BrowserApplication &application, WebView *view, const QStringList &args);
int autofillSmoke(BrowserApplication &application, WebView *view, const QStringList &args);
int adblockRustSmoke(BrowserApplication &application, const QStringList &args);
int settingsSmoke(BrowserApplication &application, QWebEngineProfile *profile, CookieJar *cookieJar, const QStringList &args);
int findSmoke(BrowserApplication &application, WebView *view, QMainWindow &window, const QStringList &args);
int sourceSmoke(BrowserApplication &application, WebView *view, const QStringList &args);

#endif

// mega-extracted modes
int parallelDownloadSmoke(const QStringList &args, BrowserApplication &application, WebView *view, QWebEngineProfile *profile, DownloadManager *downloadManager);
int tlsSmoke(const QStringList &args, BrowserApplication &application, QMainWindow &window, QWebEngineProfile *profile, NetworkAccessManager *networkAccessManager);
int webrtcSmoke(const QStringList &args, BrowserApplication &application, QMainWindow &window, QWebEngineProfile *profile);
int dnrBenchSmoke(const QStringList &args, BrowserApplication &application);
int pipSmokeSmoke(const QStringList &args, BrowserApplication &application, WebView *view, QMainWindow &window);
int browserSmokeSmoke(const QStringList &args, BrowserApplication &application, WebView *view, QMainWindow &window);
int paletteSmokeSmoke(const QStringList &args, BrowserApplication &application);
int tabstripSmokeSmoke(const QStringList &args, BrowserApplication &application);
int sleepSmokeSmoke(const QStringList &args, BrowserApplication &application, WebView *view, QMainWindow &window);
int extensionSmokeSmoke(const QStringList &args, BrowserApplication &application, QWebEngineProfile *profile);
int extensionHostSmokeSmoke(const QStringList &args, BrowserApplication &application, WebView *view, QMainWindow &window, QWebEngineProfile *profile);
int extensionStorageSmokeSmoke(const QStringList &args, BrowserApplication &application);
int extensionStorageSeedSmokeSmoke(const QStringList &args, BrowserApplication &application, QMainWindow &window, QWebEngineProfile *profile);
int extensionOtrSmokeSmoke(const QStringList &args, BrowserApplication &application, QWebEngineProfile *profile);
int bitwardenSmokeSmoke(const QStringList &args, BrowserApplication &application, WebView *view, QMainWindow &window, QWebEngineProfile *profile);
int extensionHealthSmokeSmoke(const QStringList &args, BrowserApplication &application);
int mv3HealthSmokeSmoke(const QStringList &args, BrowserApplication &application, WebView *view, QMainWindow &window, QWebEngineProfile *profile);
int extensionUpdateSmokeSmoke(const QStringList &args, BrowserApplication &application);
int uaSmokeSmoke(const QStringList &args, BrowserApplication &application, WebView *view, QWebEngineProfile *profile);
int sorrySmokeSmoke(const QStringList &args, BrowserApplication &application, QMainWindow &window, NetworkAccessManager *networkAccessManager);
int sessionSaveSmoke(const QStringList &args, BrowserApplication &application, QMainWindow &window);
int sigtermSmoke(const QStringList &args, BrowserApplication &application, QMainWindow &window, const QCommandLineParser &parser);
int sessionFloorSmokeSmoke(const QStringList &args, BrowserApplication &application, QMainWindow &window);
int crashSmokeSmoke(const QStringList &args, BrowserApplication &application);
int perfSmokeSmoke(const QStringList &args, BrowserApplication &application, WebView *view, QMainWindow &window, QWebEngineProfile *profile, const QElapsedTimer &perfTimer, qint64 appCtorMs);
int torSmokeSmoke(const QStringList &args, BrowserApplication &application);
int torWindowSmokeSmoke(const QStringList &args, BrowserApplication &application, WebView *view, QMainWindow &window, QWebEngineProfile *profile, NetworkAccessManager *networkAccessManager);
int torNewtabSmokeSmoke(const QStringList &args, BrowserApplication &application, QMainWindow &window);
int torFirstsearchSmokeSmoke(const QStringList &args, BrowserApplication &application, QMainWindow &window);
int torCircuitClickSmokeSmoke(const QStringList &args, BrowserApplication &application);
int fingerprintSmokeSmoke(const QStringList &args, QWebEngineProfile *profile, BrowserApplication &application);
int fingerprintChildSmokeSmoke(const QStringList &args, BrowserApplication &application, WebView *view, QWebEngineProfile *profile, NetworkAccessManager *networkAccessManager);
int fingerprintInjectSmokeSmoke(const QStringList &args, BrowserApplication &application, WebView *view, QWebEngineProfile *profile);
int telemetryBrowseSmoke(const QStringList &args, BrowserApplication &application, WebView *view, QWebEngineProfile *profile, NetworkAccessManager *networkAccessManager, DownloadManager *downloadManager, quint16 telemetryProxyPort);
int pdfSmokeSmoke(const QStringList &args, BrowserApplication &application, WebView *view, QWebEngineProfile *profile, DownloadManager *downloadManager);
int pdfviewSmokeSmoke(const QStringList &args, BrowserApplication &application, WebView *view);
int printpreviewSmokeSmoke(const QStringList &args, WebView *view, QMainWindow &window, BrowserApplication &application);
int telemetryPrefetchChildSmokeSmoke(const QStringList &args, BrowserApplication &application, WebView *view, QWebEngineProfile *profile);
int telemetrySmoke(const QStringList &args, BrowserApplication &application, NetworkAccessManager *networkAccessManager, quint16 telemetryProxyPort);
int ingressSmokeSmoke(const QStringList &args, BrowserApplication &application, QMainWindow &window);
int otrTeardownSmokeSmoke(const QStringList &args, BrowserApplication &application, QWebEngineProfile *profile, DownloadManager *downloadManager, const QCommandLineParser &parser);
int readerSmokeSmoke(const QStringList &args, BrowserApplication &application, WebView *view, QMainWindow &window);
int readerLiveSmoke(const QStringList &args, BrowserApplication &application, WebView *view, QMainWindow &window, const QUrl &firstUrl);
int fingerprintInjectSeedSmoke(const QStringList &args);
