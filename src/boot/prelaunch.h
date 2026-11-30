#ifndef BOOT_PRELAUNCH_H
#define BOOT_PRELAUNCH_H

namespace boot {

// Everything a launch must do BEFORE the BrowserApplication object
// exists: worker subprocess dispatch, sandbox re-exec, resource and
// scheme registration, application identity, store migrations, the
// pending-profile wipe, crash reporting, tor pre-detection and the
// fingerprint/chromium environment pins.
//
// Returns the process exit code when an early-dispatch lane fired
// (a worker subprocess), or -1 to continue into the application.
int prelaunch(int argc, char **argv);

} // namespace boot

#endif // BOOT_PRELAUNCH_H
