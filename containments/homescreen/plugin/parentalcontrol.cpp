/*
    SPDX-FileCopyrightText: 2026 Plasma Bigscreen DX contributors
    SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "parentalcontrol.h"

#include <QCryptographicHash>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QMessageAuthenticationCode>
#include <QProcess>
#include <QRandomGenerator>
#include <QStandardPaths>
#include <QTemporaryFile>

#include <array>

namespace {

constexpr int kDefaultIterations = 120000;
constexpr int kMinPinLength = 4;
// Admin-owned system PIN record (root:root 644).
const QString kSystemPinPath = QStringLiteral("/etc/plasma-bigscreen-dx/parental-pin.conf");
constexpr int kMaxPinLength = 8;

QString pinFileEnvironmentOverride()
{
    return qEnvironmentVariable("BIGSCREEN_PARENTAL_PIN_FILE");
}

bool constantTimeEquals(const QByteArray &a, const QByteArray &b)
{
    if (a.size() != b.size()) {
        return false;
    }
    // Differs-from comparisons over the whole buffer; no early exit that
    // leaks how many leading bytes matched.
    unsigned char diff = 0;
    for (int i = 0; i < a.size(); ++i) {
        diff |= static_cast<unsigned char>(a.at(i)) ^ static_cast<unsigned char>(b.at(i));
    }
    return diff == 0;
}

QByteArray pbkdf2HmacSha512(const QString &pin, const QByteArray &salt, int iterations)
{
    // PBKDF2 per RFC 8018 with a single 64-byte block (SHA-512 output).
    QMessageAuthenticationCode hmac(QCryptographicHash::Sha512);
    hmac.setKey(pin.toUtf8());
    hmac.addData(salt);
    hmac.addData(QByteArrayLiteral("\x00\x00\x00\x01"));
    QByteArray u = hmac.result();
    QByteArray acc = u;
    for (int i = 1; i < iterations; ++i) {
        hmac.reset();
        hmac.addData(u);
        u = hmac.result();
        for (int b = 0; b < acc.size(); ++b) {
            acc[b] = static_cast<char>(static_cast<unsigned char>(acc.at(b))
                                       ^ static_cast<unsigned char>(u.at(b)));
        }
    }
    return acc;
}

} // namespace

ParentalControl *ParentalControl::instance()
{
    static ParentalControl *s_self = nullptr;
    if (!s_self) {
        s_self = new ParentalControl;
    }
    return s_self;
}

ParentalControl::ParentalControl(QObject *parent)
    : QObject(parent)
{
    refresh();
}

ParentalControl::~ParentalControl() = default;

QString ParentalControl::resolvePinFilePath() const
{
    const QString override = pinFileEnvironmentOverride();
    if (!override.isEmpty()) {
        return override;
    }
    // Admin-owned system location: changing the PIN requires root (pkexec
    // collects the polkit auth), and a child account cannot delete or
    // rewrite the record without admin authorization. The hash is salted
    // PBKDF2 (120k iterations), so the file leaks nothing useful.
    // A legacy user-owned file still verifies when the system file is
    // absent (pre-system-path installs).
    if (QFile::exists(kSystemPinPath)) {
        return kSystemPinPath;
    }
    return QStringLiteral("%1/plasma-bigscreen-dx/parental-pin.conf")
        .arg(QStandardPaths::writableLocation(QStandardPaths::GenericConfigLocation));
}

QString ParentalControl::pinFilePath() const
{
    return resolvePinFilePath();
}

void ParentalControl::refresh()
{
    const bool configured = pinConfigured();
    if (configured != m_pinConfigured) {
        m_pinConfigured = configured;
        Q_EMIT pinConfiguredChanged();
    }
}

bool ParentalControl::pinConfigured() const
{
    QFile file(resolvePinFilePath());
    if (!file.open(QIODevice::ReadOnly)) {
        return false;
    }
    const QByteArray content = file.readAll().trimmed();
    file.close();
    // pbkdf2-sha512:<iters>:<salt hex>:<hash hex>
    const QList<QByteArray> parts = content.split(':');
    if (parts.size() != 4 || parts.at(0) != "pbkdf2-sha512") {
        return false;
    }
    bool itersOk = false;
    const int iters = parts.at(1).toInt(&itersOk);
    const QByteArray salt = QByteArray::fromHex(parts.at(2));
    const QByteArray hash = QByteArray::fromHex(parts.at(3));
    return itersOk && iters > 0 && !salt.isEmpty() && hash.size() == 64;
}

bool ParentalControl::verifyPin(const QString &pin)
{
    if (pin.isEmpty() || pin.size() < kMinPinLength || pin.size() > kMaxPinLength) {
        return false;
    }
    QFile file(resolvePinFilePath());
    if (!file.open(QIODevice::ReadOnly)) {
        return false;
    }
    const QByteArray content = file.readAll().trimmed();
    file.close();
    const QList<QByteArray> parts = content.split(':');
    if (parts.size() != 4 || parts.at(0) != "pbkdf2-sha512") {
        return false;
    }
    bool itersOk = false;
    const int iters = parts.at(1).toInt(&itersOk);
    if (!itersOk || iters <= 0 || iters > 10 * 1000 * 1000) {
        return false;
    }
    const QByteArray salt = QByteArray::fromHex(parts.at(2));
    const QByteArray expected = QByteArray::fromHex(parts.at(3));
    if (salt.isEmpty() || expected.size() != 64) {
        return false;
    }
    return constantTimeEquals(pbkdf2HmacSha512(pin, salt, iters), expected);
}

bool ParentalControl::writePinFile(const QString &path, const QString &pin, QString *errorOut)
{
    const QByteArray line = pinRecord(pin, errorOut);
    if (line.isEmpty()) {
        return false;
    }

    // Ensure the parent directory exists (e.g. ~/.config/plasma-bigscreen-dx/).
    const QFileInfo info(path);
    if (!info.dir().exists() && !QFile::exists(info.absolutePath())) {
        QDir().mkpath(info.absolutePath());
    }
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        if (errorOut) {
            *errorOut = file.errorString();
        }
        return false;
    }
    const bool ok = file.write(line) == line.size();
    file.close();
    if (!ok && errorOut) {
        *errorOut = QStringLiteral("short write");
    }
    return ok;
}

QByteArray ParentalControl::pinRecord(const QString &pin, QString *errorOut)
{
    if (pin.size() < kMinPinLength || pin.size() > kMaxPinLength) {
        if (errorOut) {
            *errorOut = QStringLiteral("pin length out of range");
        }
        return {};
    }
    QByteArray salt(16, Qt::Uninitialized);
    for (int i = 0; i < salt.size(); ++i) {
        salt[i] = static_cast<char>(QRandomGenerator::system()->generate() & 0xFF);
    }
    const QByteArray hash = pbkdf2HmacSha512(pin, salt, kDefaultIterations);
    return "pbkdf2-sha512:" + QByteArray::number(kDefaultIterations)
        + ':' + salt.toHex() + ':' + hash.toHex() + '\n';
}

QString ParentalControl::installPin(const QString &pin)
{
    const QString path = resolvePinFilePath();

    // Explicit env override (offscreen tests, harnesses): write directly,
    // no elevation. Never used for a real session flow.
    if (!pinFileEnvironmentOverride().isEmpty()) {
        QString directError;
        if (writePinFile(path, pin, &directError)) {
            refresh();
            return QStringLiteral("ok");
        }
        return QStringLiteral("error:%1").arg(directError);
    }

    // Admin gate: changing the PIN requires elevation. Stage the record in
    // a private temp file (only the HASH crosses /tmp, 0600) and move it
    // into the root-owned system path under pkexec, so the session's
    // polkit dialog collects the admin authorization.
    QString recordError;
    const QByteArray record = pinRecord(pin, &recordError);
    if (record.isEmpty()) {
        return QStringLiteral("error:%1").arg(recordError);
    }
    QTemporaryFile tmp(QStringLiteral("/tmp/bigscreen-pin-XXXXXX.conf"));
    if (!tmp.open()) {
        return QStringLiteral("error:%1").arg(tmp.errorString());
    }
    tmp.setPermissions(QFile::ReadOwner | QFile::WriteOwner);
    if (tmp.write(record) != record.size()) {
        return QStringLiteral("error:temp write");
    }
    tmp.flush();
    const QString tmpPath = tmp.fileName();
    // Keep the file for the move; disable autodelete so the destructor's
    // unlink of the (now moved) path fails silently.
    tmp.setAutoRemove(false);

    QProcess pkexec;
    // Single-quoted paths are safe here: both originate from this process
    // (a self-created /tmp path) and contain no quotes.
    pkexec.start(QStringLiteral("pkexec"), QStringList()
        << QStringLiteral("/bin/sh") << QStringLiteral("-c")
        << QStringLiteral("mkdir -p /etc/plasma-bigscreen-dx && mv '%1' '%2' && chown root:root '%2' && chmod 644 '%2'")
            .arg(tmpPath, kSystemPinPath));
    if (!pkexec.waitForStarted(5000)) {
        tmp.remove();
        return QStringLiteral("error:pkexec unavailable");
    }
    pkexec.waitForFinished(-1);
    if (pkexec.exitStatus() == QProcess::CrashExit) {
        tmp.remove();
        return QStringLiteral("error:pkexec crashed");
    }
    if (pkexec.exitCode() == 127 || pkexec.exitCode() == 126) {
        tmp.remove();
        return QStringLiteral("error:pkexec rejected");
    }
    tmp.remove(); // no-op after a successful mv
    if (pkexec.exitCode() != 0) {
        // 127/126 cover polkit rejection/cancel of the auth dialog.
        return QStringLiteral("error:pkexec exit %1").arg(pkexec.exitCode());
    }
    refresh();
    return QStringLiteral("ok");
}
