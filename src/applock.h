#ifndef APPLOCK_H
#define APPLOCK_H

#include <QString>

class QWidget;

// App lock — a PIN gate on browser launch, in the spirit of the
// mobile-browser biometric locks.  The PIN is never stored: settings
// carry a salted iterated SHA-256 hash only.  The architecture leaves
// room for the platform biometric layer (macOS LocalAuthentication,
// Windows Hello, Linux fprintd) to unlock the same gate later — the
// biometric would simply short-circuit verifyAndPrompt().

namespace AppLock {

// persisted under privacy/appLock*
bool isEnabled();
void setEnabled(bool enabled);

// when to lock: 0 = at startup only, 1 = startup + after idle timeout
int lockWhen();
void setLockWhen(int when);
int idleMinutes();
void setIdleMinutes(int minutes);

// true when a PIN hash exists — enabling without one is meaningless
bool hasPin();
void setPin(const QString &pin);
bool verifyPin(const QString &pin);

// The launch gate: if enabled+provisioned, shows a modal PIN dialog;
// returns false when the user cancels — the caller must exit before
// any window or profile content appears.  Fail-closed: a corrupt or
// missing hash with the feature enabled still demands a PIN reset.
bool gate(QWidget *parent = nullptr);

// Idle-timeout locking: watches application input events and re-arms
// the gate after `idleMinutes` of inactivity.  Call once after the
// application object exists; a no-op unless lockWhen()==1.  While the
// gate dialog is up the timer is disarmed so a locked session does
// not stack dialogs.
void armIdleTimer(QObject *application);

} // namespace AppLock

#endif // APPLOCK_H
