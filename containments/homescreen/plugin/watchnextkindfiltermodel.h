/*
    SPDX-FileCopyrightText: 2026 Plasma Bigscreen DX contributors
    SPDX-License-Identifier: GPL-2.0-or-later
*/

#pragma once

#include <QSortFilterProxyModel>
#include <qqmlintegration.h>

/**
 * Splits the Watch-Next feed by card kind so separate rows can present
 * separate sections (spec §2 kinds): the "Watch Next" row presents
 * continue/new/watchlist cards while a dedicated "Next up for you" row
 * presents next-kind episode cards (the Android TV home convention).
 *
 * Cards whose kind differs from the filter simply do not appear; unknown
 * kinds behave like any other non-matching kind. C++-owned and wired to
 * WatchNextFeedModel as source, exposed to QML via HomeScreen properties.
 */
class WatchNextKindFilterModel : public QSortFilterProxyModel
{
    Q_OBJECT
    /// The card kind this model filters for.
    Q_PROPERTY(QString kind READ kind WRITE setKind NOTIFY kindChanged)
    /// When true, cards of `kind` are excluded instead of included.
    Q_PROPERTY(bool exclude READ exclude WRITE setExclude NOTIFY excludeChanged)

public:
    explicit WatchNextKindFilterModel(QObject *parent = nullptr);

    QString kind() const;
    void setKind(const QString &kind);

    bool exclude() const;
    void setExclude(bool exclude);

    // Roles pass through unchanged from WatchNextFeedModel.
    Q_INVOKABLE void openDeepLink(int proxyRow);

Q_SIGNALS:
    void kindChanged();
    void excludeChanged();

protected:
    bool filterAcceptsRow(int sourceRow, const QModelIndex &sourceParent) const override;

private:
    QString m_kind;
    bool m_exclude = false;
};
