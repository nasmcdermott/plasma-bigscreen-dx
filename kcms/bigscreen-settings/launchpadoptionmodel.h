// SPDX-FileCopyrightText: 2026 Plasma Bigscreen DX contributors
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

#include <QAbstractListModel>

class LaunchpadOptionModel : public QAbstractListModel
{
    Q_OBJECT

public:
    explicit LaunchpadOptionModel(QObject *parent = nullptr);

    enum Roles {
        Icon = Qt::UserRole + 1,
        StorageId = Qt::UserRole + 2,
        Description = Qt::UserRole + 3
    };
    Q_ENUMS(Roles)

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

    Q_INVOKABLE int findByStorageId(const QString &storageId) const;
    Q_INVOKABLE QString nameForStorageId(const QString &storageId) const;
    void addApplication(const QString &name,
                        const QString &iconName,
                        const QString &storageId,
                        const QString &description = QString());

private:
    bool isValid(const QModelIndex &index) const;

    QList<QVariantMap> m_applications;
};
