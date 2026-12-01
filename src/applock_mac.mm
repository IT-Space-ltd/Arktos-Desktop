// macOS biometric layer for the app lock — Touch ID through the
// LocalAuthentication framework.  Only compiled on APPLE (see
// CMakeLists, which also turns on ARC for this file); applock.cpp
// carries the no-op stubs for every other platform.

#include "applock.h"

#import <LocalAuthentication/LocalAuthentication.h>

#include <QEventLoop>
#include <QMetaObject>
#include <QObject>
#include <QString>

bool AppLock::biometricAvailable()
{
    LAContext *context = [[LAContext alloc] init];
    NSError *error = nil;
    // canEvaluatePolicy reports both hardware presence and enrollment —
    // a Touch-ID-capable Mac with no fingers enrolled answers NO, which
    // is exactly when the settings checkbox must stay hidden.
    return [context canEvaluatePolicy:
        LAPolicyDeviceOwnerAuthenticationWithBiometrics error:&error];
}

bool AppLock::biometricPrompt()
{
    if (!biometricAvailable())
        return false;

    // evaluatePolicy is asynchronous and answers on a private queue;
    // the nested loop keeps the call synchronous for the gate while the
    // system UI is up.  The reply is marshaled back through a queued
    // invocation — touching the loop directly from the LA queue would
    // be a cross-thread quit.
    // Objective-C blocks copy-capture what they reference and Qt
    // objects are non-copyable, so the block can only reach the loop
    // and its receiver through pointers.
    QObject receiver;
    QEventLoop loop;
    QObject *receiverPtr = &receiver;
    QEventLoop *loopPtr = &loop;
    __block bool authenticated = false;

    LAContext *context = [[LAContext alloc] init];
    NSString *reason = QObject::tr("Unlock Arktos").toNSString();
    [context evaluatePolicy:LAPolicyDeviceOwnerAuthenticationWithBiometrics
            localizedReason:reason
                      reply:^(BOOL success, NSError *error) {
        (void)error;
        authenticated = success;
        QMetaObject::invokeMethod(receiverPtr, [loopPtr]() {
            loopPtr->quit();
        }, Qt::QueuedConnection);
    }];
    loop.exec();
    return authenticated;
}
