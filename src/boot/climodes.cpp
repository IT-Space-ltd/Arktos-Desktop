#include "climodes.h"

#include "sandbox/bwrapgenerator.h"
#include "browserapplication.h"
#include "engine/engineinterface.h"
#include "engine/engineregistry.h"
#include "sandbox/sandboxmanager.h"
#include "startupprofile.h"

#include <QTextStream>
#include <QTimer>
#include <QStringList>

namespace boot {

int tryUtilityModes(const QStringList &args,
                    BrowserApplication &application)
{
if (args.contains(QLatin1String("--sandbox-status"))) {
    QTextStream out(stdout);
    out << SandboxManager::statusReport() << '\n';
    return 0;
}
if (args.contains(QLatin1String("--write-sandbox-launcher"))) {
    QTextStream out(stdout);
    out << BwrapGenerator::launcherScript();
    return 0;
}

if (args.contains(QLatin1String("--engine-list"))) {
    for (Engine::Backend *backend : EngineRegistry::backends()) {
        const Engine::Capabilities caps = backend->capabilities();
        qInfo() << "engine:" << backend->id()
                << "-" << backend->displayName();
        qInfo() << "  requestInterception:" << caps.requestInterception
                << "scriptInjection:" << caps.scriptInjection
                << "scriptEvaluation:" << caps.scriptEvaluation
                << "cookieFilter:" << caps.cookieFilter
                << "perPageSettings:" << caps.perPageSettings
                << "lifecycleDiscard:" << caps.lifecycleDiscard
                << "contextMenuInfo:" << caps.contextMenuInfo
                << "certificateOverride:" << caps.certificateOverride
                << "devTools:" << caps.devTools
                << "extensions:" << caps.extensions
                << "downloads:" << caps.downloads;
    }
    return 0;
}


if (args.contains(QLatin1String("--profile-startup"))) {
    application.newMainWindow();
    QTimer::singleShot(6000, &application, [&application]() {
        StartupProfile::mark("settle — exiting");
        application.exit(0);
    });
    return application.exec();
}
    return -1;
}

} // namespace boot
