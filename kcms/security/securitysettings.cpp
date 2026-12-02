/*
    SPDX-FileCopyrightText: 2026 Plasma Bigscreen DX contributors
    SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "securitysettings.h"

#include <KPluginFactory>
#include <parentalcontrol.h>

SecuritySettings::SecuritySettings(QObject *parent, const KPluginMetaData &data)
    : KQuickConfigModule(parent, data)
{
    // The page acts immediately (verify/set PIN); there is nothing to apply.
    setButtons(NoAdditionalButton);
}

void SecuritySettings::load()
{
    refresh();
}

bool SecuritySettings::pinConfigured() const
{
    return ParentalControl::instance()->pinConfigured();
}

void SecuritySettings::refresh()
{
    ParentalControl::instance()->refresh();
    Q_EMIT pinConfiguredChanged();
}

bool SecuritySettings::verifyPin(const QString &pin)
{
    return ParentalControl::instance()->verifyPin(pin);
}

QString SecuritySettings::resetPin()
{
    // "Forgot PIN": clears the record admin-gated (polkit dialog), NOT
    // gated by the forgotten PIN.
    const QString result = ParentalControl::instance()->resetPin();
    Q_EMIT pinConfiguredChanged();
    return result;
}

QString SecuritySettings::installPin(const QString &pin)
{
    // Admin-gated: stages the hash in a private temp file and moves it into
    // the root-owned system path via pkexec — the session polkit dialog
    // collects the authorization. Only the hash survives.
    const QString result = ParentalControl::instance()->installPin(pin);
    Q_EMIT pinConfiguredChanged();
    return result;
}

K_PLUGIN_CLASS_WITH_JSON(SecuritySettings, "kcm_mediacenter_security.json")

#include "securitysettings.moc"
