#ifndef EXTENSIONRESOURCEHANDLER_H
#define EXTENSIONRESOURCEHANDLER_H

#include <QWebEngineUrlSchemeHandler>

#include <QHash>
#include <QMutex>

// EXT28: serves arktos-extension://<id>/<path> from the loaded
// extension's on-disk tree.  QtWebEngine's extension layer does not
// implement Chromium's web_accessible_resources resource serving for
// web contexts — the renderer-side policy check denies every
// web-page-initiated chrome-extension load (rewritten to
// chrome-extension://invalid/ upstream), so content-script contexts
// must not produce chrome-extension urls at all.  The page agent
// rewrites runtime.getURL() to this scheme; documents on it get the
// sibling-page shim treatment like native extension pages.
class ExtensionResourceHandler : public QWebEngineUrlSchemeHandler
{
public:
    explicit ExtensionResourceHandler(QObject *parent = nullptr);

    static QByteArray schemeName();
    static void registerUrlScheme();

    // GUI-thread maintained id -> extension tree root registry; the
    // IO thread reads it under the mutex per request.
    static void registerExtensionRoot(const QString &id,
                                      const QString &rootPath);
    static void pruneExtensionRoots(const QStringList &liveIds);

    void requestStarted(QWebEngineUrlRequestJob *job) override;

private:
    static QHash<QString, QString> s_roots;
    static QMutex s_mutex;
};

#endif // EXTENSIONRESOURCEHANDLER_H
