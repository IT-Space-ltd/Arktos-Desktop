#include "cliparser.h"

#include <QCoreApplication>

namespace boot {

void buildParser(QCommandLineParser &parser, const QCoreApplication &application)
{
parser.setApplicationDescription(
    QCoreApplication::translate("main",
        "Arktos — a lightweight cross-platform web browser."));
parser.addHelpOption();
parser.addVersionOption();
parser.addPositionalArgument(
    QLatin1String("url"),
    QCoreApplication::translate("main", "Url to open on startup."),
    QStringLiteral("[url...]"));
parser.addOption(QCommandLineOption(
    QLatin1String("tor"),
    QCoreApplication::translate("main",
        "Open a Tor window: a separate process that routes all "
        "traffic through a managed tor daemon's SOCKS5 listener "
        "on a dedicated off-the-record profile.")));
// SAND01: user-facing sandbox controls.  --no-sandbox is the
// flag spelling of the ARKTOS_NO_SANDBOX=1 escape hatch;
// --sandbox-status reports the backend and the active policy.
parser.addOption(QCommandLineOption(
    QLatin1String("no-sandbox"),
    QCoreApplication::translate("main",
        "Run without the filesystem sandbox (equivalent to "
        "ARKTOS_NO_SANDBOX=1).")));
parser.addOption(QCommandLineOption(
    QLatin1String("sandbox-status"),
    QCoreApplication::translate("main",
        "Print the sandbox backend, state and active policy, "
        "then exit.")));
// MPROF06: bind this run to a registry persona.  Like every
// option flag it makes the run standalone (no single-instance
// forwarding) — which is also what a second concurrent profile
// wants — and the standalone harness below hands the id to
// webEngineProfileFor() so --quit-after-load and the smokes can
// drive any profile, not just the default one.  A non-slug id
// degrades to "default" inside BrowserProfile::profileFor().
parser.addOption(QCommandLineOption(
    QLatin1String("profile"),
    QCoreApplication::translate("main",
        "Run this (standalone) instance bound to the given "
        "browser profile id, as listed in the Profile Manager."),
    QLatin1String("id")));
// Internal development/verification flags.
const char *const internalOptions[] = {
    "quit-after-load", "profile-startup", "write-sandbox-launcher", "engine-list",
};
for (const char *option : internalOptions)
    parser.addOption(QCommandLineOption(QLatin1String(option)));
parser.process(application);
}

} // namespace boot
