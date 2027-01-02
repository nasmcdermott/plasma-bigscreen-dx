// SPDX-FileCopyrightText: 2026 Plasma Bigscreen DX contributors
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

#include <QObject>
#include <qqmlregistration.h>

class QQuickItem;
class QQuickWindow;
class QWheelEvent;

/**
 * App-wide mouse-wheel scroller for Qt Quick Flickables.
 *
 * Qt Quick's built-in Flickable wheel handling animates/accumulates events
 * inconsistently (and ignores most of the delta when phases or rapid wheel
 * events are delivered), which makes scrolling crawl on high-DPI Bigscreen
 * surfaces. This event filter consumes wheel events before Qt Quick sees
 * them and scrolls the deepest Flickable under the cursor directly by a
 * consistent logical-pixel step.
 *
 * Flickables with a truthy `customWheelScroll` property (e.g. the home
 * launcher's horizontal rows, which also need to move focus/selection) are
 * left for their QML WheelHandler.
 */
class WheelScroller : public QObject
{
    Q_OBJECT
    QML_ELEMENT

public:
    explicit WheelScroller(QObject *parent = nullptr);
    ~WheelScroller() override;

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    static QQuickItem *deepItemAt(QQuickItem *item, const QPointF &scenePos);
    bool handleWheel(QQuickWindow *window, QWheelEvent *event);
};
