#ifndef BOOT_CLIPARSER_H
#define BOOT_CLIPARSER_H

#include <QCommandLineParser>

namespace boot {

// The production command line: user-facing options plus the internal
// development/verification flags.  process() runs inside — its
// --help/--version paths exit() directly.
void buildParser(QCommandLineParser &parser, const QCoreApplication &application);

} // namespace boot

#endif // BOOT_CLIPARSER_H
