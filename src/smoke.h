#ifndef SMOKE_H
#define SMOKE_H

// Smoke-harness entry points extracted from main.cpp (phase-1
// mechanical split).  The harness implementations live in smoke.cpp;
// this header is the only contract main.cpp compiles against.
// The cross-boundary state below is deliberately exported as-is —
// proper encapsulation is phase-2 work, this split is behavioral
// no-op by construction.

#include <QtCore/QByteArray>
#include <QtCore/QList>
#include <QtCore/QMutex>
#include <QtCore/QSet>
#include <QtCore/QStringList>
#include <QtWebEngineCore/QWebEngineUrlRequestInterceptor>
#include <atomic>
#include <functional>

class BrowserApplication;
class CookieJar;
class NetworkAccessManager;
class WebView;
struct AdBlockDecision;

// Records the request headers of every main-frame navigation so
// --sorry-smoke can see exactly what the engine puts on the wire
// (client hints included).  interceptRequest() runs on Chromium's IO
// thread — the captured output is mutex-guarded.
class ProbeHeaderCapture : public QWebEngineUrlRequestInterceptor
{
public:
    ProbeHeaderCapture(QMutex *mutex, QStringList *out)
        : m_mutex(mutex), m_out(out) {}

    void interceptRequest(QWebEngineUrlRequestInfo &info) override
    {
        if (info.resourceType()
                != QWebEngineUrlRequestInfo::ResourceTypeMainFrame)
            return;
        const QHash<QByteArray, QByteArray> headers = info.httpHeaders();
        QStringList lines;
        lines.reserve(headers.size() + 1);
        lines << QString::fromLatin1(info.requestMethod())
                + QLatin1Char(' ') + info.requestUrl().toString();
        for (auto it = headers.constBegin(); it != headers.constEnd(); ++it)
            lines << QString::fromLatin1(it.key()) + QLatin1String(": ")
                     + QString::fromLatin1(it.value());
        const QMutexLocker lock(m_mutex);
        m_out->append(lines.join(QLatin1Char('\n')));
    }

private:
    QMutex *m_mutex;
    QStringList *m_out;
};
int adblockDecisionKind(const AdBlockDecision &decision);
int anonSmoke(BrowserApplication &application, WebView *view);
int badSslSmoke(BrowserApplication &application, WebView *view);
int bidiElementsSmoke(BrowserApplication &application, WebView *view);
int bidiNetworkSmoke(BrowserApplication &application, WebView *view);
int bidiPerfMemSmoke(BrowserApplication &application, WebView *view);
int bidiSmoke(BrowserApplication &application, WebView *view);
int bidiSourcesSmoke(BrowserApplication &application, WebView *view);
int browserAuditSmoke(BrowserApplication &application, WebView *appView, bool bare);
int engineSmoke();
int iconsSmoke();
int profileWipeArmSmoke();
int profileWipeChildSmoke();
int profileWipeSmoke();
void cookieSmokeSetup(BrowserApplication &application, CookieJar *cookieJar);
void namSmokeSetup(BrowserApplication &application, NetworkAccessManager *networkAccessManager);
void historySmokeSetup(BrowserApplication &application, WebView *view);
int pingSpotterSmoke(BrowserApplication &application, WebView *view);
QSet<QString> processRemoteEndpoints();
qint64 processTreeRssKb();
int rendererProcessCount();
int sandboxProbe(BrowserApplication &application, WebView *view, const QString &workdir);
int sandboxSmoke();
int servoLifecycleSmoke();
void smokePollUntil(const std::function<bool()> &condition,
                    const std::function<void(bool)> &finished,
                    int maxTicks);
quint16 startHttpOnlyProxy();
int startPageSmoke(BrowserApplication &application, WebView *view);
quint16 startTelemetryCapture();
void telemetryWait(int ms);
QList<quint16> tlsClientHelloCiphers(const QByteArray &record);
int vaultSmoke(BrowserApplication &application, const QStringList &args);
int xsLeakSmoke(BrowserApplication &application, WebView *view, bool permissive);

extern QMutex s_telemetryMutex;
extern QStringList s_telemetryHits;
extern QStringList s_telemetryHosts;
extern QSet<QString> s_telemetryUpstream;
extern std::atomic<bool> s_telemetryForward;
extern QMutex s_httpOnlyMutex;
extern QSet<QString> s_httpOnlyGets;
extern QSet<QString> s_httpOnlyConnects;

#endif // SMOKE_H
