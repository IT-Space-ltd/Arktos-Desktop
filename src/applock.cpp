#include "applock.h"

#include "profilesettings.h"

#include <QCryptographicHash>
#include <QDialog>
#include <QDialogButtonBox>
#include <QInputDialog>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QRandomGenerator>
#include <QVBoxLayout>
#include <QEvent>
#include <QMouseEvent>
#include <QKeyEvent>
#include <QTimer>

#include <cstring>

namespace {

// 100k iterations of salted SHA-256 — a PIN is low-entropy, so the
// work factor is the only real defense; matches modern PBKDF guidance
// for interactive verification (~50-100ms on contemporary hardware).
QByteArray hashPin(const QString &pin, const QByteArray &salt)
{
    QByteArray digest = salt + pin.toUtf8();
    for (int i = 0; i < 100000; ++i)
        digest = QCryptographicHash::hash(digest, QCryptographicHash::Sha256);
    return digest;
}

void readEntry(QByteArray *salt, QByteArray *hash)
{
    ProfileSettings settings;
    settings.beginGroup(QLatin1String("privacy"));
    *salt = QByteArray::fromHex(settings.value(
        QLatin1String("appLockSalt")).toByteArray());
    *hash = QByteArray::fromHex(settings.value(
        QLatin1String("appLockHash")).toByteArray());
    settings.endGroup();
}

} // namespace

bool AppLock::isEnabled()
{
    ProfileSettings settings;
    settings.beginGroup(QLatin1String("privacy"));
    const bool on = settings.value(QLatin1String("appLockEnabled"), false).toBool();
    settings.endGroup();
    return on;
}

void AppLock::setEnabled(bool enabled)
{
    ProfileSettings settings;
    settings.beginGroup(QLatin1String("privacy"));
    settings.setValue(QLatin1String("appLockEnabled"), enabled);
    settings.endGroup();
}

bool AppLock::hasPin()
{
    QByteArray salt, hash;
    readEntry(&salt, &hash);
    return salt.size() == 16 && hash.size() == 32;
}

void AppLock::setPin(const QString &pin)
{
    QByteArray salt(16, 0);
    quint32 randomWords[4];
    QRandomGenerator::system()->fillRange(randomWords, 4);
    std::memcpy(salt.data(), randomWords, sizeof(randomWords));
    ProfileSettings settings;
    settings.beginGroup(QLatin1String("privacy"));
    settings.setValue(QLatin1String("appLockSalt"), salt.toHex());
    settings.setValue(QLatin1String("appLockHash"),
                      hashPin(pin, salt).toHex());
    settings.endGroup();
}

bool AppLock::verifyPin(const QString &pin)
{
    QByteArray salt, hash;
    readEntry(&salt, &hash);
    if (salt.size() != 16 || hash.size() != 32)
        return false;
    return hashPin(pin, salt) == hash;
}

bool AppLock::biometricEnabled()
{
    ProfileSettings settings;
    settings.beginGroup(QLatin1String("privacy"));
    const bool on = settings.value(QLatin1String("appLockBiometric"), false).toBool();
    settings.endGroup();
    return on;
}

void AppLock::setBiometricEnabled(bool enabled)
{
    ProfileSettings settings;
    settings.beginGroup(QLatin1String("privacy"));
    settings.setValue(QLatin1String("appLockBiometric"), enabled);
    settings.endGroup();
}

#ifndef Q_OS_MAC
// The macOS implementations live in applock_mac.mm (LocalAuthentication).
bool AppLock::biometricAvailable()
{
    return false;
}

bool AppLock::biometricPrompt()
{
    return false;
}
#endif

bool AppLock::gate(QWidget *parent)
{
    if (!isEnabled() || !hasPin())
        return true;

    QDialog dialog(parent);
    dialog.setWindowTitle(QObject::tr("Arktos is locked"));
    dialog.setModal(true);
    dialog.setWindowFlags(dialog.windowFlags()
        & ~Qt::WindowContextHelpButtonHint);
    QVBoxLayout *layout = new QVBoxLayout(&dialog);
    QLabel *label = new QLabel(QObject::tr(
        "Enter your PIN to unlock Arktos."), &dialog);
    layout->addWidget(label);
    QLineEdit *entry = new QLineEdit(&dialog);
    entry->setEchoMode(QLineEdit::Password);
    entry->setPlaceholderText(QObject::tr("PIN"));
    layout->addWidget(entry);
    QDialogButtonBox *buttons = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
    QObject::connect(buttons, &QDialogButtonBox::accepted,
                     &dialog, &QDialog::accept);
    QObject::connect(buttons, &QDialogButtonBox::rejected,
                     &dialog, &QDialog::reject);
    layout->addWidget(buttons);

    // Touch ID (macOS): opted-in users get the system biometric prompt
    // instead of the PIN dialog; a fallback button re-arms it from the
    // PIN dialog itself (the system prompt cancels on timeout or a
    // failed finger, and the PIN must remain reachable in both cases).
    const bool useBiometric = biometricEnabled() && biometricAvailable();
    if (useBiometric) {
        QPushButton *biometricButton = buttons->addButton(
            QObject::tr("Unlock with Touch ID"),
            QDialogButtonBox::ActionRole);
        QObject::connect(biometricButton, &QPushButton::clicked,
                         &dialog, [&dialog]() {
            if (AppLock::biometricPrompt())
                dialog.accept();
        });
    }
    entry->setFocus();

    if (useBiometric && biometricPrompt())
        return true;

    while (true) {
        if (dialog.exec() != QDialog::Accepted)
            return false;
        if (verifyPin(entry->text()))
            return true;
        label->setText(QObject::tr("Wrong PIN — try again."));
        entry->clear();
    }
}

int AppLock::lockWhen()
{
    ProfileSettings settings;
    settings.beginGroup(QLatin1String("privacy"));
    const int when = settings.value(QLatin1String("appLockWhen"), 0).toInt();
    settings.endGroup();
    return when;
}

void AppLock::setLockWhen(int when)
{
    ProfileSettings settings;
    settings.beginGroup(QLatin1String("privacy"));
    settings.setValue(QLatin1String("appLockWhen"), when);
    settings.endGroup();
}

int AppLock::idleMinutes()
{
    ProfileSettings settings;
    settings.beginGroup(QLatin1String("privacy"));
    const int mins = settings.value(QLatin1String("appLockIdleMinutes"), 5).toInt();
    settings.endGroup();
    return qBound(1, mins, 240);
}

void AppLock::setIdleMinutes(int minutes)
{
    ProfileSettings settings;
    settings.beginGroup(QLatin1String("privacy"));
    settings.setValue(QLatin1String("appLockIdleMinutes"), qBound(1, minutes, 240));
    settings.endGroup();
}

namespace {

// Activity watcher: any mouse/key/wheel input anywhere in the
// application resets the countdown; expiry re-arms the gate.  The
// gate is application-modal so input cannot reach the session while
// it is up — reentry is impossible by construction, but the explicit
// flag guards the timer firing mid-dialog anyway.
class IdleLockWatcher : public QObject
{
public:
    explicit IdleLockWatcher(QObject *applicationObject)
        : QObject(applicationObject)
    {
        m_timer = new QTimer(this);
        m_timer->setSingleShot(true);
        QObject::connect(m_timer, &QTimer::timeout, this, [this]() {
            if (m_gateOpen)
                return;
            m_gateOpen = true;
            AppLock::gate();
            m_gateOpen = false;
            restart();
        });
        restart();
    }

    bool eventFilter(QObject *watched, QEvent *event) override
    {
        Q_UNUSED(watched);
        switch (event->type()) {
        case QEvent::KeyPress:
        case QEvent::MouseButtonPress:
        case QEvent::Wheel:
        case QEvent::TouchBegin:
            if (!m_gateOpen)
                restart();
            break;
        default:
            break;
        }
        return false;
    }

private:
    void restart()
    {
        m_timer->start(AppLock::idleMinutes() * 60 * 1000);
    }

    QTimer *m_timer = nullptr;
    bool m_gateOpen = false;
};

} // namespace

void AppLock::armIdleTimer(QObject *applicationObject)
{
    if (!isEnabled() || !hasPin() || lockWhen() != 1)
        return;
    auto *watcher = new IdleLockWatcher(applicationObject);
    applicationObject->installEventFilter(watcher);
}
