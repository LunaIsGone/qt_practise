#include "BlockItem.h"

#include "BlockDefinitions.h"

#include <QGraphicsSceneMouseEvent>
#include <QGraphicsSimpleTextItem>
#include <QInputDialog>
#include <QPainter>
#include <QPen>
#include <QStyleOptionGraphicsItem>

#include <algorithm>
#include <cmath>

namespace QtStudy {

BlockItem::BlockItem(const QString &type)
    : QGraphicsRectItem(type == "loop" ? QRectF(0, 0, LoopBlockWidth, LoopMinHeight)
                                        : QRectF(0, 0, ActionBlockWidth, ActionBlockHeight)),
      m_type(type),
      m_title(titleForBlock(type))
{
    setFlags(QGraphicsItem::ItemIsMovable | QGraphicsItem::ItemIsSelectable |
             QGraphicsItem::ItemSendsGeometryChanges);
    setAcceptHoverEvents(true);
    setZValue(type == "loop" ? 0 : 1);

    m_label = new QGraphicsSimpleTextItem(labelText(), this);
    m_label->setBrush(Qt::white);
    m_label->setPos(14, 13);
}

QString BlockItem::blockType() const
{
    return m_type;
}

bool BlockItem::isLoop() const
{
    return m_type == "loop";
}

int BlockItem::loopCount() const
{
    return m_loopCount;
}

void BlockItem::setLoopCount(int count)
{
    const int clamped = std::max(1, count);
    if (m_loopCount == clamped) {
        return;
    }
    m_loopCount = clamped;
    refreshLabel();
}

QRectF BlockItem::bodySceneRect() const
{
    return mapRectToScene(bodyRect());
}

QPointF BlockItem::slotScenePos(int index) const
{
    return mapToScene(slotLocalPos(index));
}

QPointF BlockItem::slotSceneCenter(int index) const
{
    return slotScenePos(index) + QPointF(ActionBlockWidth / 2, ActionBlockHeight / 2);
}

void BlockItem::resizeLoopForSlotCount(int slotCount)
{
    if (!isLoop()) {
        return;
    }

    const int visibleSlots = std::max(1, slotCount);
    const qreal contentHeight = SlotTopPadding + visibleSlots * ActionBlockHeight +
                                (visibleSlots - 1) * SlotGap + SlotTopPadding;
    const qreal newHeight = std::max(LoopMinHeight, LoopHeaderHeight + contentHeight + LoopBottomPadding);

    if (qFuzzyCompare(rect().height(), newHeight)) {
        return;
    }

    prepareGeometryChange();
    setRect(0, 0, LoopBlockWidth, newHeight);
}

void BlockItem::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    Q_UNUSED(option)
    Q_UNUSED(widget)

    painter->setRenderHint(QPainter::Antialiasing);
    painter->setBrush(colorForBlock(m_type));
    painter->setPen(QPen(isSelected() ? QColor("#1f6feb") : QColor("#28313d"),
                         isSelected() ? 3 : 1.5));
    painter->drawRoundedRect(rect(), 8, 8);

    if (isLoop()) {
        painter->setBrush(QColor(255, 255, 255, 35));
        painter->setPen(QPen(QColor(255, 255, 255, 180), 2, Qt::DashLine));
        painter->drawRoundedRect(bodyRect(), 6, 6);

        painter->setBrush(QColor(255, 255, 255, 24));
        painter->setPen(QPen(QColor(255, 255, 255, 110), 1.5, Qt::DashLine));
        const int slotCount = visibleSlotCount();
        for (int i = 0; i < slotCount; ++i) {
            const QPointF pos = slotLocalPos(i);
            painter->drawRoundedRect(QRectF(pos, QSizeF(ActionBlockWidth, ActionBlockHeight)), 6, 6);
        }
    }
}

void BlockItem::mouseDoubleClickEvent(QGraphicsSceneMouseEvent *event)
{
    if (!isLoop()) {
        QGraphicsRectItem::mouseDoubleClickEvent(event);
        return;
    }

    bool accepted = false;
    const int count = QInputDialog::getInt(nullptr, QStringLiteral("Loop Count"),
                                           QStringLiteral("Number of iterations:"), m_loopCount,
                                           1, 999, 1, &accepted);
    if (accepted) {
        setLoopCount(count);
    }

    event->accept();
}

QString BlockItem::labelText() const
{
    if (isLoop()) {
        return QStringLiteral("Loop x%1").arg(m_loopCount);
    }
    return m_title;
}

void BlockItem::refreshLabel()
{
    if (m_label) {
        m_label->setText(labelText());
    }
    update();
}

QPointF BlockItem::slotLocalPos(int index) const
{
    const QRectF body = bodyRect();
    const qreal x = body.left() + (body.width() - ActionBlockWidth) / 2;
    const qreal y = body.top() + SlotTopPadding + index * (ActionBlockHeight + SlotGap);
    return QPointF(x, y);
}

int BlockItem::visibleSlotCount() const
{
    const qreal usableHeight = bodyRect().height() - SlotTopPadding * 2 + SlotGap;
    return std::max(1, static_cast<int>(std::floor(usableHeight / (ActionBlockHeight + SlotGap))));
}

QRectF BlockItem::bodyRect() const
{
    if (!isLoop()) {
        return rect();
    }

    return QRectF(16, LoopHeaderHeight, rect().width() - 32,
                  rect().height() - LoopHeaderHeight - LoopBottomPadding);
}

} // namespace QtStudy
