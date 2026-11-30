#ifndef BOOT_CLIMODES_H
#define BOOT_CLIMODES_H

class BrowserApplication;
#include <QStringList>

namespace boot {

// The non-browsing utility lanes: --sandbox-status,
// --write-sandbox-launcher, --engine-list and --profile-startup.
// Returns the process exit code when a lane fired, -1 to continue
// into the browsing harness.
int tryUtilityModes(const QStringList &args,
                    BrowserApplication &application);

} // namespace boot

#endif // BOOT_CLIMODES_H
