#pragma once

#include <QGraphicsScene>
#include <QHash>
#include <QPointF>
#include <QVector>

class QGraphicsSceneContextMenuEvent;
class QGraphicsSceneDragDropEvent;
class QGraphicsSceneMouseEvent;
class QPainter;
class QTextEdit;

namespace QtStudy {

class BlockItem;

class CanvasScene : public QGraphicsScene
{
public:
    explicit CanvasScene(QObject *parent = nullptr);

    void runFlow(QTextEdit *output);
    void clearFlow();

protected:
    void dragEnterEvent(QGraphicsSceneDragDropEvent *event) override;
    void dragMoveEvent(QGraphicsSceneDragDropEvent *event) override;
    void dropEvent(QGraphicsSceneDragDropEvent *event) override;
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
    void mouseMoveEvent(QGraphicsSceneMouseEvent *event) override;
    void mouseReleaseEvent(QGraphicsSceneMouseEvent *event) override;
    void contextMenuEvent(QGraphicsSceneContextMenuEvent *event) override;
    void drawBackground(QPainter *painter, const QRectF &rect) override;

private:
    void acceptBlockDrag(QGraphicsSceneDragDropEvent *event);
    BlockItem *blockAt(const QPointF &scenePos) const;
    void placeBlockInNearestStack(BlockItem *block);
    void deleteBlock(BlockItem *block);
    void insertIntoMainStack(BlockItem *block, int index);
    void removeBlockFromStacks(BlockItem *block);
    int mainInsertionIndex(BlockItem *block) const;
    bool nearestLoopInsertion(BlockItem *block, BlockItem *&targetLoop, int &targetIndex) const;
    void layoutStacks();
    void layoutLoop(BlockItem *loop, const QPointF &pos);
    void moveTrackedLoopChildren();
    void clearTrackedLoopDrag();
    void executeBlock(BlockItem *block, QTextEdit *output, int depth);
    void resetSceneRect();
    void updateSceneRectForContent();

    QVector<BlockItem *> m_mainStack;
    QHash<BlockItem *, QVector<BlockItem *>> m_loopChildren;
    BlockItem *m_draggedBlock = nullptr;
    BlockItem *m_draggedLoop = nullptr;
    QVector<BlockItem *> m_draggedLoopChildren;
    QPointF m_previousLoopPos;
};

} // namespace QtStudy
