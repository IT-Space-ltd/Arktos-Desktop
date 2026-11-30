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

int readerSmokeSmoke(const QStringList &args, BrowserApplication &application, WebView *view, QMainWindow &window)
{
    const QDir fixtureDir(
        QDir::temp().filePath(QLatin1String("arktos-reader-smoke")));
    if (!fixtureDir.mkpath(QLatin1String("."))) {
        qInfo() << "reader-smoke: FAIL (cannot make fixture dir)";
        return 1;
    }
    const QString articlePath =
        fixtureDir.filePath(QLatin1String("article.html"));
    const QString plainPath =
        fixtureDir.filePath(QLatin1String("plain.html"));
    const QString imagePath =
        fixtureDir.filePath(QLatin1String("pixel.png"));
    QImage image(16, 16, QImage::Format_RGB32);
    image.fill(Qt::darkGreen);
    image.save(imagePath, "PNG");
    {
        QFile fixture(articlePath);
        if (!fixture.open(QIODevice::WriteOnly)) {
            qInfo() << "reader-smoke: FAIL (cannot write fixture)";
            return 1;
        }
        QString paragraphs;
        for (int i = 0; i < 6; ++i)
            paragraphs += QLatin1String(
                "<p>READER_MARKER paragraph text that is long enough "
                "to look like real article copy. The quick brown fox "
                "jumps over the lazy dog repeatedly to build up the "
                "content score the extractor looks for.</p>");
        fixture.write("<html><head><title>Smoke Article Title</title>"
                      "</head><body>"
                      "<nav id=\"clutter\"><a href=\"#\">nav one</a>"
                      "<a href=\"#\">nav two</a></nav>"
                      "<article><h1>Smoke Article Title</h1>"
                      + paragraphs.toUtf8() +
                      "<p><img src=\"pixel.png\"></p>"
                      "</article></body></html>");
    }
    {
        QFile fixture(plainPath);
        if (!fixture.open(QIODevice::WriteOnly)) {
            qInfo() << "reader-smoke: FAIL (cannot write fixture)";
            return 1;
        }
        fixture.write("<html><head><title>tiny</title></head>"
                      "<body><p>short</p></body></html>");
    }
    const QUrl articleUrl = QUrl::fromLocalFile(articlePath);
    const QUrl plainUrl = QUrl::fromLocalFile(plainPath);

    ReaderMode *reader = view->readerMode();
    QObject::connect(view->webPage(),
            &QWebEnginePage::renderProcessTerminated, qApp,
            [](QWebEnginePage::RenderProcessTerminationStatus status,
               int code) {
        qInfo() << "reader-smoke: RENDERER DIED" << status << code;
    });

    // Start from the reader-pref defaults — the in-overlay
    // controls' writes land in the per-run store.
    {
        ProfileSettings settings;
        settings.remove(QLatin1String("reader/fontSize"));
        settings.remove(QLatin1String("reader/theme"));
    }

    // The whole chain runs inside application.exec(), which must
    // be called from INSIDE this block: every local below is
    // captured [&] by the stage lambdas, so the block's scope has
    // to stay live for the duration of exec() (falling through to
    // the shared exec at the end of main() destroys them first —
    // ASan: stack-use-after-scope on `reader`).
    auto fail = [&application](const char *stage) {
        qInfo() << "reader-smoke: FAIL at" << stage;
        application.exit(1);
    };
    // Poll a condition until it holds (or ~10s elapse -> done(false)).
    const auto pollUntil = [](std::function<bool()> condition,
                              std::function<void(bool)> finished) {
        smokePollUntil(condition, finished, 200);
    };
    auto evalJs = [&](const QString &script,
                      std::function<void(const QVariant &)> cb) {
        view->enginePage()->runJavaScript(script,
            [cb](const QVariant &result) { cb(result); });
    };
    auto settle = [](int ms, std::function<void()> fn) {
        QTimer::singleShot(ms, qApp, fn);
    };

#ifdef ARKTOS_RUSTCORE
    // Under the Rust core (RDR01) the reader surface is a
    // dedicated overlay web view ("arktosReaderView") with
    // Qt-widget chrome — assertions eval JS inside its own page
    // and click the real buttons instead of poking a shadow DOM.
    auto overlayView = [&]() -> QWebEngineView * {
        return view->findChild<QWebEngineView *>(
            QLatin1String("arktosReaderView"));
    };
    auto surfaceJs = [&](const QString &script,
                         std::function<void(const QVariant &)> cb) {
        QWebEngineView *readerView = overlayView();
        if (!readerView) {
            cb(QVariant());
            return;
        }
        readerView->page()->runJavaScript(script,
            [cb](const QVariant &result) { cb(result); });
    };
    auto clickControls = [&](std::function<void()> then) {
        QToolButton *inc = view->findChild<QToolButton *>(
            QLatin1String("arktosReaderFontInc"));
        QToolButton *themeBtn = view->findChild<QToolButton *>(
            QLatin1String("arktosReaderTheme"));
        if (inc)
            inc->click();
        if (themeBtn)
            themeBtn->click();
        then();
    };
    auto clickExit = [&](std::function<void()> then) {
        QToolButton *btn = view->findChild<QToolButton *>(
            QLatin1String("arktosReaderExit"));
        if (btn)
            btn->click();
        then();
    };
    // The surface's setHtml document loads async — retry the
    // readiness probe until the article fragment is in the DOM.
    auto whenSurfaceReady = [&](std::function<void()> done) {
        QTimer *poll = new QTimer(qApp);
        auto tries = std::make_shared<int>(0);
        QObject::connect(poll, &QTimer::timeout, qApp,
            [&, poll, tries, done]() {
            if (++*tries > 100) {
                poll->stop();
                poll->deleteLater();
                done();
                return;
            }
            surfaceJs(QLatin1String(
                "document.readyState==='complete'&&"
                "!!document.querySelector('.content');"),
                [poll, done](const QVariant &r) {
                if (r.toBool()) {
                    poll->stop();
                    poll->deleteLater();
                    done();
                }
            });
        });
        poll->start(100);
    };
#else
    // The JS driver renders the overlay as shadow DOM inside the
    // page — evals target it through the host element.
    auto surfaceJs = evalJs;
    auto clickControls = [&](std::function<void()> then) {
        evalJs(QLatin1String(
            "var h=document.getElementById('arktos-reader-host');"
            "h.shadowRoot.querySelector('.font-inc').click();"
            "h.shadowRoot.querySelector('.theme').click();"
            "'clicked';"),
            [&](const QVariant &) { then(); });
    };
    auto clickExit = [&](std::function<void()> then) {
        evalJs(QLatin1String(
            "document.getElementById('arktos-reader-host').shadowRoot"
            ".querySelector('.exit').click();"
            "'ok';"),
            [&](const QVariant &) { then(); });
    };
#endif

    // Mutually-referencing tail stages are declared before use.
    std::function<void()> stageJsBlocked;
    std::function<void()> stageNonArticle;
    auto nonArticleMessageSeen = std::make_shared<bool>(false);
    int overlayFontSizeBefore = 0;

    // Stage: scripts blocked -> reader still enters via the
    // JavascriptEnabled lift, then the flag is restored.
    // isActive() alone proves it: enter()'s callback only carries
    // ok:true when the injection actually ran, and runJavaScript
    // cannot run while the flag is down (same gate evalJs sits
    // behind — that's why no JS-side peek happens here).
    stageJsBlocked = [&]() {
        view->webPage()->settings()->setAttribute(
            QWebEngineSettings::JavascriptEnabled, false);
        reader->enter();
        pollUntil([&]() { return reader->isActive(); },
            [&](bool active) {
            qInfo() << "reader-smoke: js-blocked enter"
                    << (active ? "PASS" : "FAIL");
            if (!active) {
                fail("jsblocked-enter");
                return;
            }
            // The restore lands a beat after the callback.
            pollUntil([&]() {
                return !view->settings()->testAttribute(
                    QWebEngineSettings::JavascriptEnabled);
            }, [&](bool restored) {
                qInfo() << "reader-smoke: js re-disabled"
                        << (restored ? "PASS" : "FAIL");
                if (!restored) {
                    fail("jsblocked-restore");
                    return;
                }
                // Leave scripting on for the last stage so the
                // non-article probe runs on the fast path.
                view->settings()->setAttribute(
                    QWebEngineSettings::JavascriptEnabled, true);
                settle(600, stageNonArticle);
            });
        });
    };

    // Stage: a stub page must not probe article-like and enter()
    // must refuse with the "not available" message.
    auto nonArticleEnter = [&]() {
        reader->enter();
        pollUntil([&]() {
            return *nonArticleMessageSeen
                || reader->isActive();
        }, [&](bool) {
            const bool pass = *nonArticleMessageSeen
                && !reader->isActive();
            qInfo() << "reader-smoke: non-article refusal"
                    << (pass ? "PASS" : "FAIL");
            if (!pass) {
                fail("non-article-enter");
                return;
            }
            qInfo() << "reader-smoke: DONE";
            application.exit(0);
        });
    };
    stageNonArticle = [&]() {
        QObject::connect(reader, &ReaderMode::message, qApp,
            [nonArticleMessageSeen](const QString &) {
                *nonArticleMessageSeen = true;
            });
        QObject::connect(view, &QWebEngineView::loadFinished, qApp,
            [&](bool ok) {
            if (!ok || view->url() != plainUrl)
                return;
            // The post-load probe is async; give it a beat, then
            // ask the driver directly.
            settle(600, [&]() {
#ifdef ARKTOS_RUSTCORE
                // The Rust probe already ran post-load; a stub
                // page must report not-article-like.
                const bool probePass = !reader->isAvailable();
                qInfo() << "reader-smoke: non-article probe"
                        << (probePass ? "PASS" : "FAIL");
                if (!probePass) {
                    fail("non-article-probe");
                    return;
                }
                nonArticleEnter();
#else
                // SEC24+READ05: __arktosReader lives in the
                // reader's isolated world — a main-world eval
                // cannot see it, so this probe goes through the
                // driver's own entry point.
                reader->runDriver(
                    QLatin1String("window.__arktosReader.probe();"),
                    [&](const QVariant &probe) {
                    const bool probePass = probe.isValid()
                        && !probe.toBool()
                        && !reader->isAvailable();
                    qInfo() << "reader-smoke: non-article probe"
                            << (probePass ? "PASS" : "FAIL");
                    if (!probePass) {
                        fail("non-article-probe");
                        return;
                    }
                    nonArticleEnter();
                });
#endif
            });
        });
        view->loadUrl(plainUrl);
    };

    // Stage: overlay structure — title kept, marker paragraphs
    // present, clutter nav dropped, image carried over.
    auto stageVerifyOverlay = [&]() {
#ifdef ARKTOS_RUSTCORE
        if (!overlayView()) {
            fail("shadow-host");
            return;
        }
        // The reader document loads async inside the surface.
        whenSurfaceReady([&]() {
#endif
        surfaceJs(QLatin1String(
#ifdef ARKTOS_RUSTCORE
            "(function(){var c=document.querySelector('.content');"
            "return {ok:!!c,"
            "title:document.querySelector('.title').textContent,"
            "text:c.innerText,"
            "imgs:c.querySelectorAll('img').length,"
            "clutter:!!document.querySelector('#clutter')};}())"
#else
            "(function(){var h=document.getElementById('arktos-reader-host');"
            "if(!h||!h.shadowRoot)return {ok:false};"
            "var r=h.shadowRoot;var c=r.querySelector('.content');"
            "return {ok:true,"
            "title:r.querySelector('.title').textContent,"
            "text:c.innerText,"
            "imgs:c.querySelectorAll('img').length,"
            "clutter:!!r.querySelector('#clutter')};}())"
#endif
            ),
            [&](const QVariant &result) {
            const QVariantMap m = result.toMap();
            const bool pass = m.value(QLatin1String("ok")).toBool()
                && m.value(QLatin1String("title")).toString()
                    .contains(QLatin1String("Smoke Article Title"))
                && m.value(QLatin1String("text")).toString()
                    .contains(QLatin1String("READER_MARKER"))
                && !m.value(QLatin1String("text")).toString()
                    .contains(QLatin1String("nav one"))
                && m.value(QLatin1String("imgs")).toInt() >= 1
                && !m.value(QLatin1String("clutter")).toBool();
            qInfo() << "reader-smoke: overlay content"
                    << (pass ? "PASS" : "FAIL");
            if (!pass) {
                fail("overlay");
                return;
            }

            // Stage: the in-overlay controls — A+ bumps the font
            // and persists; the theme button flips to dark.
#ifdef ARKTOS_RUSTCORE
            overlayFontSizeBefore =
                ProfileSettings().value(QLatin1String("reader/fontSize"), 19)
                    .toInt();
            clickControls([&]() {
#else
            evalJs(QLatin1String(
                "getComputedStyle(document.getElementById("
                "'arktos-reader-host').shadowRoot.querySelector("
                "'.wrap')).fontSize;"),
                [&](const QVariant &before) {
                overlayFontSizeBefore = before.toString()
                    .remove(QLatin1String("px")).toInt();
                clickControls([&]() {
#endif
                    // The bridge round-trip to QSettings is async.
                    pollUntil([&]() {
                        ProfileSettings s;
                        return s.value(QLatin1String("reader/fontSize"))
                                .toInt() == overlayFontSizeBefore + 1
                            && s.value(QLatin1String("reader/theme"))
                                .toString() == QLatin1String("dark");
                    }, [&](bool prefs) {
                        qInfo() << "reader-smoke: controls+prefs"
                                << (prefs ? "PASS" : "FAIL");
                        if (!prefs) {
                            fail("controls");
                            return;
                        }

                        // Stage: C++ exit removes the overlay and
                        // the live DOM — the nav node is still
                        // there, no reload happened.
                        reader->exit();
                        pollUntil([&]() { return !reader->isActive(); },
                            [&](bool) {
                            evalJs(QLatin1String(
                                "({gone:!document.getElementById("
                                "'arktos-reader-host'),"
                                "nav:!!document.getElementById("
                                "'clutter')});"),
                                [&](const QVariant &r) {
                                const QVariantMap m = r.toMap();
                                const bool pass =
                                    m.value(QLatin1String("gone"))
                                        .toBool()
                                    && m.value(QLatin1String("nav"))
                                        .toBool()
#ifdef ARKTOS_RUSTCORE
                                    && !overlayView()
#endif
                                    ;
                                qInfo() << "reader-smoke: exit restores dom"
                                        << (pass ? "PASS" : "FAIL");
                                if (!pass) {
                                    fail("exit");
                                    return;
                                }

                                // Stage: re-enter, then the
                                // in-overlay Exit button must reach
                                // C++ (bridge under JS, widget
                                // signal under the Rust core).
                                reader->enter();
                                pollUntil([&]() {
                                    return reader->isActive();
                                }, [&](bool active) {
                                    if (!active) {
                                        fail("reenter");
                                        return;
                                    }
                                    clickExit([&]() {
                                        pollUntil([&]() {
                                            return !reader->isActive();
                                        }, [&](bool exited) {
                                            qInfo() << "reader-smoke: js-exit"
                                                    << (exited ? "PASS"
                                                               : "FAIL");
                                            if (!exited) {
                                                fail("js-exit");
                                                return;
                                            }
                                            settle(800,
                                                   stageJsBlocked);
                                        });
                                    });
                                });
                            });
                        });
                    });
                });
            });
        });
    };

    // Entry: load the article, wait for the post-load probe to
    // mark it available, then enter and verify the overlay.
    QObject::connect(view, &QWebEngineView::loadFinished, &application,
        [&](bool ok) {
        if (!ok || view->url() != articleUrl)
            return;
        pollUntil([&]() { return reader->isAvailable(); },
            [&](bool available) {
            qInfo() << "reader-smoke: probe"
                    << (available ? "PASS" : "FAIL");
            if (!available) {
                fail("probe");
                return;
            }
            reader->enter();
            pollUntil([&]() { return reader->isActive(); },
                [&](bool active) {
                qInfo() << "reader-smoke: enter"
                        << (active ? "PASS" : "FAIL");
                if (!active) {
                    fail("enter");
                    return;
                }
                stageVerifyOverlay();
            });
        });
    });

    QTimer::singleShot(60000, &application, [&application]() {
        qInfo() << "reader-smoke: FAIL (timeout)";
        application.exit(1);
    });
    // Chain: article -> controls -> exit -> js-side exit ->
    //        script-blocked enter -> non-article refusal -> DONE.
    // exec() INSIDE the block — the [&] captures above die at the
    // closing brace, so falling through to main's shared exec()
    // would leave every stage lambda dereferencing dead stack.
    view->loadUrl(articleUrl);
    return application.exec();
    return application.exec();
}

int readerLiveSmoke(const QStringList &args, BrowserApplication &application, WebView *view, QMainWindow &window, const QUrl &firstUrl)
{
    ReaderMode *reader = view->readerMode();
    // A real size so the pixel leg can assert actual paint.
    window.resize(1280, 800);
    const QUrl target = firstUrl;
    if (!target.isValid()
        || (target.scheme() != QLatin1String("http")
            && target.scheme() != QLatin1String("https")
            && target.scheme() != QLatin1String("file"))) {
        qInfo() << "reader-live: FAIL (need an http/https/file url)";
        return 1;
    }
    auto fail = [&application](const char *stage) {
        qInfo() << "reader-live: FAIL at" << stage;
        application.exit(1);
    };
    const auto pollUntil = [](std::function<bool()> condition,
                              std::function<void(bool)> finished) {
        smokePollUntil(condition, finished, 400);
    };
    auto overlay = [&]() -> QWidget * {
        return view->findChild<QWidget *>(
            QLatin1String("arktosReaderOverlay"));
    };

    // Wait until the probe settles: available, or three settled
    // verdict lines (the retry cap) without one.  m_probeRetries
    // is private, so "settled" is approximated by a grace window
    // — 12s covers loadFinished plus the 3x2s retry ladder.
    auto *settled = new QTimer(&application);
    settled->setSingleShot(true);
    QObject::connect(settled, &QTimer::timeout, &application, [&]() {
        qInfo() << "reader-live: probe available"
                << reader->isAvailable();
        // The same entry the toolbar button takes.
        reader->toggle();
        pollUntil([&]() { return reader->isActive(); },
            [&](bool active) {
            qInfo() << "reader-live: enter -> overlay"
                    << (active ? "PASS" : "FAIL");
            if (!active) {
                fail("enter");
                return;
            }
            qInfo() << "reader-live: overlay widget"
                    << (overlay() ? "present" : "MISSING");
            if (!overlay()) {
                fail("overlay");
                return;
            }
            // Content check under the Rust overlay: the surface
            // is its own QWebEngineView holding .content.
#ifdef ARKTOS_RUSTCORE
            QWebEngineView *surface = view->findChild<QWebEngineView *>(
                QLatin1String("arktosReaderView"));
            if (!surface) {
                fail("surface");
                return;
            }
            // The overlay view dies with reader exit — the qApp-
            // rooted poll outlives it, so guard the capture.
            const QPointer<QWebEngineView> liveSurface(surface);
            auto tries = std::make_shared<int>(0);
            QTimer *poll = new QTimer(qApp);
            QObject::connect(poll, &QTimer::timeout, qApp,
                [&, poll, tries, liveSurface]() {
                if (!liveSurface)
                    return;
                liveSurface->page()->runJavaScript(QLatin1String(
                    "document.readyState==='complete'&&"
                    "!!(document.querySelector('.content')&&"
                    "document.querySelector('.content').innerText"
                    ".trim().length>200);"),
                    [&, poll, tries](const QVariant &r) {
                    if (r.toBool() || ++*tries > 100) {
                        poll->stop();
                        poll->deleteLater();
                        if (!r.toBool()) {
                            fail("content");
                            return;
                        }
                        qInfo() << "reader-live: overlay content PASS";
                        // Pixel-level check: state assertions
                        // cannot see an overlay that was created
                        // but never composites (the READ06
                        // desktop-only failure shape).  Grab the
                        // top-level window's real framebuffer —
                        // under X11/xvfb this reads actual
                        // screen pixels, native surfaces
                        // included — and compare the center of
                        // the overlay against the reader
                        // document's background.
                        QTimer::singleShot(400, qApp, [&]() {
                            QScreen *screen =
                                QGuiApplication::primaryScreen();
                            // Root grab: the real framebuffer —
                            // native/composited surfaces show up
                            // here exactly as the user sees them.
                            const QImage shot =
                                screen->grabWindow(0).toImage();
                            const QPoint overlayCenter =
                                overlay()->mapToGlobal(
                                    overlay()->rect().center());
                            qInfo() << "reader-live: grab"
                                    << shot.size() << "center"
                                    << overlayCenter << "screen"
                                    << screen->geometry();
                            if (!shot.valid(overlayCenter)) {
                                fail("grab");
                                return;
                            }
                            const QColor pixel =
                                shot.pixelColor(overlayCenter);
                            const QColor lightBg(0xf8, 0xf6, 0xf1);
                            const QColor darkBg(0x1c, 0x1c, 0x1e);
                            const bool isReaderBg =
                                (pixel.lightness() > 200
                                 && qAbs(pixel.lightness()
                                         - lightBg.lightness()) < 60)
                                || (pixel.lightness() < 80
                                    && qAbs(pixel.lightness()
                                            - darkBg.lightness())
                                        < 60);
                            qInfo() << "reader-live: overlay paints"
                                    << (isReaderBg ? "PASS" : "FAIL")
                                    << pixel.name();
                            if (!isReaderBg) {
                                fail("paint");
                                return;
                            }
                            reader->exit();
                            QTimer::singleShot(600, qApp, [&]() {
                                const bool restored =
                                    !reader->isActive() && !overlay();
                                qInfo() << "reader-live: exit restores"
                                        << (restored ? "PASS" : "FAIL");
                                if (!restored) {
                                    fail("exit");
                                    return;
                                }
                                qInfo() << "reader-live: DONE";
                                application.exit(0);
                            });
                        });
                    }
                });
            });
            poll->start(100);
#else
            reader->exit();
            QTimer::singleShot(600, qApp, [&]() {
                const bool restored = !reader->isActive();
                qInfo() << "reader-live: exit restores"
                        << (restored ? "PASS" : "FAIL");
                qInfo() << "reader-live: DONE";
                application.exit(restored ? 0 : 1);
            });
#endif
        });
    });

    QObject::connect(view, &QWebEngineView::loadFinished, &application,
        [&](bool ok) {
        if (!ok || !view->url().toString()
                .startsWith(target.toString().left(20)))
            return;
        settled->start(12000);
    });
    QTimer::singleShot(120000, &application, [&application]() {
        qInfo() << "reader-live: FAIL (timeout)";
        application.exit(1);
    });
    // firstUrl was already loaded above; exec inside the block so
    // the captures stay live for the run.
    return application.exec();
}

