#pragma once

#include <QGraphicsRectItem>
#include <QString>

class QGraphicsSimpleTextItem;
class QGraphicsSceneMouseEvent;
class QPainter;
class QStyleOptionGraphicsItem;
class QWidget;

namespace QtStudy {

class BlockItem : public QGraphicsRectItem
{
public:
    explicit BlockItem(const QString &type);

    QString blockType() const;
    bool isLoop() const;
    int loopCount() const;
    void setLoopCount(int count);
    QRectF bodySceneRect() const;
    QPointF slotScenePos(int index) const;
    QPointF slotSceneCenter(int index) const;
    void resizeLoopForSlotCount(int slotCount);

    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

protected:
    void mouseDoubleClickEvent(QGraphicsSceneMouseEvent *event) override;

private:
    QPointF slotLocalPos(int index) const;
    int visibleSlotCount() const;
    QRectF bodyRect() const;
    QString labelText() const;
    void refreshLabel();

    QString m_type;
    QString m_title;
    int m_loopCount = 3;
    QGraphicsSimpleTextItem *m_label = nullptr;
};

} // namespace QtStudy
