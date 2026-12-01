/*
    SPDX-FileCopyrightText: 2026 Plasma Bigscreen DX contributors
    SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "watchnextkindfiltermodel.h"
#include "watchnextfeedmodel.h"

WatchNextKindFilterModel::WatchNextKindFilterModel(QObject *parent)
    : QSortFilterProxyModel(parent)
{
}

QString WatchNextKindFilterModel::kind() const
{
    return m_kind;
}

void WatchNextKindFilterModel::setKind(const QString &kind)
{
    if (m_kind == kind) {
        return;
    }
    m_kind = kind;
    Q_EMIT kindChanged();
    invalidateFilter();
}

bool WatchNextKindFilterModel::exclude() const
{
    return m_exclude;
}

void WatchNextKindFilterModel::setExclude(bool exclude)
{
    if (m_exclude == exclude) {
        return;
    }
    m_exclude = exclude;
    Q_EMIT excludeChanged();
    invalidateFilter();
}

bool WatchNextKindFilterModel::filterAcceptsRow(int sourceRow, const QModelIndex &sourceParent) const
{
    const QAbstractItemModel *source = sourceModel();
    if (!source || m_kind.isEmpty()) {
        return true;
    }
    const QString cardKind =
        source->data(source->index(sourceRow, 0, sourceParent), WatchNextFeedModel::KindRole).toString();
    return m_exclude ? cardKind != m_kind : cardKind == m_kind;
}

void WatchNextKindFilterModel::openDeepLink(int proxyRow)
{
    const QModelIndex sourceIndex = mapToSource(index(proxyRow, 0));
    auto *feed = qobject_cast<WatchNextFeedModel *>(sourceModel());
    if (feed && sourceIndex.isValid()) {
        feed->openDeepLink(sourceIndex.row());
    }
}
