// SPDX-FileCopyrightText: 2026 Bigscreen DX Agent <agent@plasma-bigscreen-dx.local>
// SPDX-License-Identifier: GPL-2.0-or-later

#include "appartworkprovider.h"

#include <QCoreApplication>
#include <QFileInfo>
#include <QTemporaryDir>
#include <QtTest>

class TestAppArtworkProvider : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void runtimeRoundTrip();
    void rejectsUnsupportedOrRelativeUris();
};

void TestAppArtworkProvider::runtimeRoundTrip()
{
    AppArtworkProvider provider;

    QVariantMap tile;
    tile.insert(QStringLiteral("landscape"), QStringLiteral("/tmp/tile-wide.webp"));
    tile.insert(QStringLiteral("portrait"), QStringLiteral("https://example.org/tile-tall.webp"));

    QVariantMap artwork;
    artwork.insert(QStringLiteral("background"), QStringLiteral("/tmp/hero.jpg"));
    artwork.insert(QStringLiteral("logo"), QStringLiteral("file:///tmp/logo.svg"));
    artwork.insert(QStringLiteral("tile"), tile);
    artwork.insert(QStringLiteral("ignored"), QStringLiteral("https://example.org/nope.png"));

    provider.setRuntimeArtwork(QStringLiteral("applications:org.bigscreen.test.ArtworkProvider"), artwork);

    const QVariantMap resolved = provider.artworkFor(QStringLiteral("org.bigscreen.test.ArtworkProvider"));
    QCOMPARE(resolved.value(QStringLiteral("background")).toString(), QStringLiteral("file:///tmp/hero.jpg"));
    QCOMPARE(resolved.value(QStringLiteral("logo")).toString(), QStringLiteral("file:///tmp/logo.svg"));
    QCOMPARE(resolved.value(QStringLiteral("tileLandscape")).toString(), QStringLiteral("file:///tmp/tile-wide.webp"));
    QCOMPARE(resolved.value(QStringLiteral("tilePortrait")).toString(),
             QStringLiteral("https://example.org/tile-tall.webp"));
    QVERIFY(!resolved.contains(QStringLiteral("ignored")));

    QVERIFY(QFileInfo::exists(provider.runtimeFilePath()));

    AppArtworkProvider reloaded;
    const QVariantMap persisted = reloaded.artworkFor(QStringLiteral("org.bigscreen.test.ArtworkProvider.desktop"));
    QCOMPARE(persisted, resolved);

    provider.clearRuntimeArtwork(QStringLiteral("org.bigscreen.test.ArtworkProvider"));
    QVERIFY(provider.artworkFor(QStringLiteral("org.bigscreen.test.ArtworkProvider")).isEmpty());

    AppArtworkProvider afterClear;
    QVERIFY(afterClear.artworkFor(QStringLiteral("org.bigscreen.test.ArtworkProvider")).isEmpty());
}

void TestAppArtworkProvider::rejectsUnsupportedOrRelativeUris()
{
    AppArtworkProvider provider;

    QVariantMap artwork;
    artwork.insert(QStringLiteral("background"), QStringLiteral("javascript:alert(1)"));
    artwork.insert(QStringLiteral("logo"), QStringLiteral("relative-logo.svg"));
    provider.setRuntimeArtwork(QStringLiteral("org.bigscreen.test.Rejected"), artwork);

    QVERIFY(provider.artworkFor(QStringLiteral("org.bigscreen.test.Rejected")).isEmpty());
}

int main(int argc, char **argv)
{
    QTemporaryDir dataHome;
    if (!dataHome.isValid()) {
        return 1;
    }
    qputenv("XDG_DATA_HOME", dataHome.path().toUtf8());

    QCoreApplication app(argc, argv);
    TestAppArtworkProvider test;
    return QTest::qExec(&test, argc, argv);
}

#include "test_appartworkprovider.moc"
