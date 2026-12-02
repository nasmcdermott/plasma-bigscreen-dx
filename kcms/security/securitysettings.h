/*
    SPDX-FileCopyrightText: 2026 Plasma Bigscreen DX contributors
    SPDX-License-Identifier: GPL-2.0-or-later
*/

#pragma once

#include <KQuickConfigModule>

class SecuritySettings : public KQuickConfigModule
{
    Q_OBJECT

    // Read-only mirror of ParentalControl::pinConfigured for the page.
    Q_PROPERTY(bool pinConfigured READ pinConfigured NOTIFY pinConfiguredChanged)

public:
    explicit SecuritySettings(QObject *parent, const KPluginMetaData &data);

    void load() override;

    bool pinConfigured() const;

    Q_INVOKABLE void refresh();
    // Mirrors ParentalControl::verifyPin / installPin, linked in directly.
    Q_INVOKABLE bool verifyPin(const QString &pin);
    // Returns "ok" or "error:..." like ParentalControl::installPin.
    // Changing a PIN pops the polkit authorization dialog, so this runs
    // in a worker thread from QML.
    Q_INVOKABLE QString installPin(const QString &pin);
    // Admin-gated full reset (Forgot PIN).
    Q_INVOKABLE QString resetPin();

Q_SIGNALS:
    void pinConfiguredChanged();
};

