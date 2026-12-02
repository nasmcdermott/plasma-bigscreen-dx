/*
    SPDX-FileCopyrightText: 2026 Plasma Bigscreen DX contributors
    SPDX-License-Identifier: GPL-2.0-or-later
*/

#ifndef PARENTALCONTROL_H
#define PARENTALCONTROL_H

#include <QObject>
#include <QString>

/**
 * ParentalControl - PIN gate for the Bigscreen launcher.
 *
 * The PIN never lives on disk in the clear: only a PBKDF2-HMAC-SHA512 hash
 * does, inside a root-owned file so resetting a forgotten PIN (or peeking at
 * it) requires sudo — matching the Fire-TV threat model where the child has
 * full user-session access but not root.
 *
 * File format (one line):
 *   pbkdf2-sha512:<iterations>:<salt hex>:<hash hex>
 *
 * The file is written out-of-band by tools/parental-pin-set.py (sudo step);
 * this class only reads and verifies. BIGSCREEN_PARENTAL_PIN_FILE overrides
 * the path so tests and live sessions can exercise the flow without root.
 */
class ParentalControl : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool pinConfigured READ pinConfigured NOTIFY pinConfiguredChanged)
    Q_PROPERTY(QString pinFilePath READ pinFilePath CONSTANT)

public:
    static ParentalControl *instance();
    ~ParentalControl() override;

    bool pinConfigured() const;
    QString pinFilePath() const;

    Q_INVOKABLE bool verifyPin(const QString &pin);
    /// Recomputes configured state (e.g. after the sudo helper created the file).
    Q_INVOKABLE void refresh();

    /** Installs a new PIN. Returns "ok", "denied" (pkexec auth rejected),
     *  "error:<detail>". Writes directly when the target is writable (tests,
     *  env override); otherwise stages the hash in a private temp file and
     *  moves it into place via pkexec so the GUI polkit dialog handles the
     *  elevation — the PIN itself never leaves the process. */
    Q_INVOKABLE QString installPin(const QString &pin);

    /** Clears the PIN record (system + legacy) — admin authorization via
     * pkexec. Returns "ok", "denied", "error:<detail>". */
    Q_INVOKABLE QString resetPin();
    QString userPinPath() const;

    static bool writePinFile(const QString &path, const QString &pin, QString *errorOut);
    static QByteArray pinRecord(const QString &pin, QString *errorOut);

Q_SIGNALS:
    void pinConfiguredChanged();

private:
    explicit ParentalControl(QObject *parent = nullptr);
    QString resolvePinFilePath() const;

    bool m_pinConfigured = false;
};

#endif // PARENTALCONTROL_H
