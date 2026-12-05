#include "extensionresourcehandler.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QWebEngineUrlRequestJob>
#include <QWebEngineUrlScheme>

#include <QBuffer>
#include <QDebug>

QHash<QString, QString> ExtensionResourceHandler::s_roots;
QMutex ExtensionResourceHandler::s_mutex;

ExtensionResourceHandler::ExtensionResourceHandler(QObject *parent)
    : QWebEngineUrlSchemeHandler(parent)
{
}

QByteArray ExtensionResourceHandler::schemeName()
{
    return QByteArrayLiteral("arktos-extension");
}

void ExtensionResourceHandler::registerUrlScheme()
{
    static bool done = false;
    if (done)
        return;
    done = true;
    QWebEngineUrlScheme scheme(schemeName());
    scheme.setSyntax(QWebEngineUrlScheme::Syntax::HostAndPort);
    // HostAndPort syntax requires a default port — the handler serves
    // every request locally, so the value is never dialed; it only
    // satisfies URL parsing/normalization.
    scheme.setDefaultPort(443);
    // Content scripts embed these urls in arbitrary web pages: secure
    // so https pages accept them, CSP-ignored so strict sites cannot
    // strip the autofill overlay, fetch-allowed so XHR/fetch of
    // extension assets works, CORS-enabled so the fetches are legal.
    scheme.setFlags(QWebEngineUrlScheme::SecureScheme
                    | QWebEngineUrlScheme::CorsEnabled
                    | QWebEngineUrlScheme::ContentSecurityPolicyIgnored
                    | QWebEngineUrlScheme::FetchApiAllowed);
    QWebEngineUrlScheme::registerScheme(scheme);
}

void ExtensionResourceHandler::registerExtensionRoot(
        const QString &id, const QString &rootPath)
{
    QMutexLocker locker(&s_mutex);
    s_roots.insert(id, rootPath);
}

void ExtensionResourceHandler::pruneExtensionRoots(
        const QStringList &liveIds)
{
    QMutexLocker locker(&s_mutex);
    const QList<QString> keys = s_roots.keys();
    for (const QString &key : keys) {
        if (!liveIds.contains(key))
            s_roots.remove(key);
    }
}

static QByteArray mimeForSuffix(const QString &suffix)
{
    if (suffix == QLatin1String("html") || suffix == QLatin1String("htm"))
        return QByteArrayLiteral("text/html");
    if (suffix == QLatin1String("js") || suffix == QLatin1String("mjs"))
        return QByteArrayLiteral("text/javascript");
    if (suffix == QLatin1String("css"))
        return QByteArrayLiteral("text/css");
    if (suffix == QLatin1String("png"))
        return QByteArrayLiteral("image/png");
    if (suffix == QLatin1String("svg"))
        return QByteArrayLiteral("image/svg+xml");
    if (suffix == QLatin1String("gif"))
        return QByteArrayLiteral("image/gif");
    if (suffix == QLatin1String("jpg") || suffix == QLatin1String("jpeg"))
        return QByteArrayLiteral("image/jpeg");
    if (suffix == QLatin1String("webp"))
        return QByteArrayLiteral("image/webp");
    if (suffix == QLatin1String("ico"))
        return QByteArrayLiteral("image/x-icon");
    if (suffix == QLatin1String("json"))
        return QByteArrayLiteral("application/json");
    if (suffix == QLatin1String("woff"))
        return QByteArrayLiteral("font/woff");
    if (suffix == QLatin1String("woff2"))
        return QByteArrayLiteral("font/woff2");
    if (suffix == QLatin1String("ttf"))
        return QByteArrayLiteral("font/ttf");
    if (suffix == QLatin1String("otf"))
        return QByteArrayLiteral("font/otf");
    if (suffix == QLatin1String("txt"))
        return QByteArrayLiteral("text/plain");
    if (suffix == QLatin1String("wasm"))
        return QByteArrayLiteral("application/wasm");
    return QByteArrayLiteral("application/octet-stream");
}

void ExtensionResourceHandler::requestStarted(QWebEngineUrlRequestJob *job)
{
    if (job->requestMethod() != "GET") {
        job->fail(QWebEngineUrlRequestJob::UrlInvalid);
        return;
    }
    const QUrl url = job->requestUrl();
    const QString id = url.host();
    QString root;
    {
        QMutexLocker locker(&s_mutex);
        root = s_roots.value(id);
    }
    if (root.isEmpty()) {
        job->fail(QWebEngineUrlRequestJob::UrlNotFound);
        return;
    }
    QString rel = url.path();
    if (rel.startsWith(QLatin1Char('/')))
        rel = rel.mid(1);
    // Path traversal guard — the registry root is the hard boundary.
    const QDir rootDir(root);
    const QString abs = rootDir.absoluteFilePath(rel);
    const QString canonical = QFileInfo(abs).canonicalFilePath();
    if (canonical.isEmpty()
            || (!canonical.startsWith(rootDir.canonicalPath()
                                      + QLatin1Char('/')))) {
        job->fail(QWebEngineUrlRequestJob::UrlNotFound);
        return;
    }
    QFile file(canonical);
    if (!file.open(QIODevice::ReadOnly)) {
        job->fail(QWebEngineUrlRequestJob::UrlNotFound);
        return;
    }
    const QByteArray body = file.readAll();
    if (body.size() > 64 * 1024 * 1024) {
        job->fail(QWebEngineUrlRequestJob::UrlNotFound);
        return;
    }
    // CORS: content-script fetches come from arbitrary page origins.
    job->setAdditionalResponseHeaders({
        {QByteArrayLiteral("Access-Control-Allow-Origin"),
         QByteArrayLiteral("*")}
    });
    // The job takes ownership of the buffer.
    QBuffer *buffer = new QBuffer(job);
    buffer->setData(body);
    buffer->open(QIODevice::ReadOnly);
    job->reply(mimeForSuffix(QFileInfo(canonical).suffix().toLower()),
               buffer);
}

// The scheme must be registered before any QWebEngineProfile exists
// — test harnesses build profiles straight from QTEST_MAIN with no
// prelaunch hook, so registration also runs as a static initializer
// (guarded against the explicit startup call in prelaunch).
namespace {
struct ExtSchemeRegistrar {
    ExtSchemeRegistrar() { ExtensionResourceHandler::registerUrlScheme(); }
};
ExtSchemeRegistrar extSchemeRegistrar;
}
