// SPDX-FileCopyrightText: 2026 Plasma Bigscreen DX contributors
// SPDX-License-Identifier: GPL-2.0-or-later

#include "wheelscroller.h"

#include <QCoreApplication>
#include <QEvent>
#include <QGuiApplication>
#include <QQuickItem>
#include <QQuickWindow>
#include <QWheelEvent>

#include <cmath>

namespace
{
// Logical pixels moved per 120-unit wheel notch. Matches the comfortable
// desktop/browser scroll step while staying independent of output scale
// (Qt Quick coordinates are already logical pixels).
constexpr double WheelStep = 120.0;
constexpr double Epsilon = 0.5;
}

WheelScroller::WheelScroller(QObject *parent)
    : QObject(parent)
{
    if (qApp) {
        qApp->installEventFilter(this);
    }
}

WheelScroller::~WheelScroller()
{
    if (qApp) {
        qApp->removeEventFilter(this);
    }
}

QQuickItem *WheelScroller::deepItemAt(QQuickItem *item, const QPointF &scenePos)
{
    while (item) {
        if (!item->isVisible() || !item->isEnabled()) {
            return nullptr;
        }
        const QPointF local = item->mapFromScene(scenePos);
        if (!item->contains(local)) {
            return nullptr;
        }
        QQuickItem *child = item->childAt(local.x(), local.y());
        if (!child) {
            break;
        }
        item = child;
    }
    return item;
}

bool WheelScroller::handleWheel(QQuickWindow *window, QWheelEvent *event)
{
    QQuickItem *item = deepItemAt(window->contentItem(), event->position());
    if (!item) {
        return false;
    }

    // Collect the Flickable under the cursor and its Flickable ancestors,
    // deepest first, so non-scrollable nested views fall through to the page.
    QList<QQuickItem *> flickables;
    for (QQuickItem *cur = item; cur; cur = cur->parentItem()) {
        if (cur->inherits("QQuickFlickable")) {
            flickables.append(cur);
        }
    }
    if (flickables.isEmpty()) {
        return false;
    }

    const QPoint angle = event->angleDelta();
    const QPoint pixel = event->pixelDelta();
    double dx = 0.0;
    double dy = 0.0;

    if (angle.y() != 0) {
        dy = -angle.y() / 120.0 * WheelStep;
    } else if (pixel.y() != 0) {
        dy = -pixel.y();
    }
    if (angle.x() != 0) {
        dx = -angle.x() / 120.0 * WheelStep;
    } else if (pixel.x() != 0) {
        dx = -pixel.x();
    }

    // Shift + wheel scrolls horizontally, matching desktop conventions.
    if ((event->modifiers() & Qt::ShiftModifier) && dx == 0.0) {
        dx = dy;
        dy = 0.0;
    }

    if (dx == 0.0 && dy == 0.0) {
        return false;
    }

    for (QQuickItem *f : flickables) {
        if (f->property("customWheelScroll").toBool()) {
            // Leave this surface (and its ancestors) to its QML WheelHandler.
            return false;
        }

        const double contentWidth = f->property("contentWidth").toReal();
        const double contentHeight = f->property("contentHeight").toReal();
        const double width = f->width();
        const double height = f->height();
        const double contentX = f->property("contentX").toReal();
        const double contentY = f->property("contentY").toReal();

        const bool scrollsX = contentWidth > width + Epsilon;
        const bool scrollsY = contentHeight > height + Epsilon;

        double moveX = dx;
        double moveY = dy;

        // Vertical wheel over a purely horizontal rail scrolls the rail.
        if (scrollsX && !scrollsY && moveX == 0.0 && moveY != 0.0) {
            moveX = moveY;
            moveY = 0.0;
        }

        const double maxX = qMax(0.0, contentWidth - width);
        const double maxY = qMax(0.0, contentHeight - height);
        const bool canX = moveX != 0.0 && scrollsX
            && ((moveX > 0 && contentX < maxX - Epsilon) || (moveX < 0 && contentX > Epsilon));
        const bool canY = moveY != 0.0 && scrollsY
            && ((moveY > 0 && contentY < maxY - Epsilon) || (moveY < 0 && contentY > Epsilon));

        if (!canX && !canY) {
            continue;
        }

        if (canX) {
            const double leftMargin = qMax(0.0, f->property("leftMargin").toReal());
            const double minX = -leftMargin;
            f->setProperty("contentX", qBound(minX, contentX + moveX, qMax(minX, maxX)));
        }
        if (canY) {
            const double topMargin = qMax(0.0, f->property("topMargin").toReal());
            const double minY = -topMargin;
            f->setProperty("contentY", qBound(minY, contentY + moveY, qMax(minY, maxY)));
        }

        event->accept();
        return true;
    }

    // The pointer is over a Bigscreen Flickable at its boundary: consume the
    // event so Qt Quick's built-in wheel animation cannot take over.
    event->accept();
    return true;
}

bool WheelScroller::eventFilter(QObject *watched, QEvent *event)
{
    if (event->type() == QEvent::Wheel) {
        if (auto *window = qobject_cast<QQuickWindow *>(watched)) {
            if (handleWheel(window, static_cast<QWheelEvent *>(event))) {
                return true;
            }
        }
    }
    return QObject::eventFilter(watched, event);
}
