#include "CanvasScene.h"

#include "BlockDefinitions.h"
#include "BlockItem.h"

#include <QAction>
#include <QGraphicsItem>
#include <QGraphicsSceneContextMenuEvent>
#include <QGraphicsSceneDragDropEvent>
#include <QGraphicsSceneMouseEvent>
#include <QMenu>
#include <QMimeData>
#include <QPainter>
#include <QPen>
#include <QTextEdit>
#include <QTransform>

#include <algorithm>
#include <cmath>

namespace QtStudy {

CanvasScene::CanvasScene(QObject *parent)
    : QGraphicsScene(parent)
{
    resetSceneRect();
}

void CanvasScene::runFlow(QTextEdit *output)
{
    output->clear();

    if (m_mainStack.isEmpty()) {
        output->append("Drop some blocks onto the canvas, then run the flow.");
        return;
    }

    output->append("Running flow:");
    for (BlockItem *block : m_mainStack) {
        executeBlock(block, output, 0);
    }
}

void CanvasScene::clearFlow()
{
    clearTrackedLoopDrag();
    m_mainStack.clear();
    m_loopChildren.clear();
    QGraphicsScene::clear();
    resetSceneRect();
}

void CanvasScene::dragEnterEvent(QGraphicsSceneDragDropEvent *event)
{
    acceptBlockDrag(event);
}

void CanvasScene::dragMoveEvent(QGraphicsSceneDragDropEvent *event)
{
    acceptBlockDrag(event);
}

void CanvasScene::dropEvent(QGraphicsSceneDragDropEvent *event)
{
    if (!event->mimeData()->hasFormat(BlockMimeType)) {
        event->ignore();
        return;
    }

    const QString type = QString::fromUtf8(event->mimeData()->data(BlockMimeType));
    auto *block = new BlockItem(type);
    block->setPos(event->scenePos() - QPointF(block->rect().width() / 2, block->rect().height() / 2));
    addItem(block);

    placeBlockInNearestStack(block);
    layoutStacks();

    event->setDropAction(Qt::CopyAction);
    event->accept();
}

void CanvasScene::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
    clearTrackedLoopDrag();

    if (event->button() == Qt::LeftButton) {
        m_draggedBlock = blockAt(event->scenePos());
        if (m_draggedBlock && m_draggedBlock->isLoop()) {
            m_draggedLoop = m_draggedBlock;
            m_draggedLoopChildren = m_loopChildren.value(m_draggedLoop);
            m_previousLoopPos = m_draggedLoop->scenePos();
        }
    }

    QGraphicsScene::mousePressEvent(event);
}

void CanvasScene::mouseMoveEvent(QGraphicsSceneMouseEvent *event)
{
    QGraphicsScene::mouseMoveEvent(event);
    moveTrackedLoopChildren();
}

void CanvasScene::mouseReleaseEvent(QGraphicsSceneMouseEvent *event)
{
    QGraphicsScene::mouseReleaseEvent(event);

    moveTrackedLoopChildren();
    if (m_draggedBlock) {
        placeBlockInNearestStack(m_draggedBlock);
    }

    layoutStacks();
    clearTrackedLoopDrag();
}

void CanvasScene::contextMenuEvent(QGraphicsSceneContextMenuEvent *event)
{
    BlockItem *block = blockAt(event->scenePos());
    if (!block) {
        QGraphicsScene::contextMenuEvent(event);
        return;
    }

    QMenu menu;
    QAction *deleteAction = menu.addAction(block->isLoop() ? QStringLiteral("Delete Loop")
                                                           : QStringLiteral("Delete Block"));
    if (menu.exec(event->screenPos()) == deleteAction) {
        deleteBlock(block);
    }

    event->accept();
}

void CanvasScene::drawBackground(QPainter *painter, const QRectF &rect)
{
    painter->fillRect(rect, QColor("#f6f8fb"));

    painter->setPen(QPen(QColor("#d8dee9"), 1));
    constexpr int gridSize = 24;

    const int left = static_cast<int>(std::floor(rect.left() / gridSize)) * gridSize;
    const int top = static_cast<int>(std::floor(rect.top() / gridSize)) * gridSize;

    for (int x = left; x < rect.right(); x += gridSize) {
        painter->drawLine(QPointF(x, rect.top()), QPointF(x, rect.bottom()));
    }

    for (int y = top; y < rect.bottom(); y += gridSize) {
        painter->drawLine(QPointF(rect.left(), y), QPointF(rect.right(), y));
    }
}

void CanvasScene::acceptBlockDrag(QGraphicsSceneDragDropEvent *event)
{
    if (event->mimeData()->hasFormat(BlockMimeType)) {
        event->setDropAction(Qt::CopyAction);
        event->accept();
    } else {
        event->ignore();
    }
}

BlockItem *CanvasScene::blockAt(const QPointF &scenePos) const
{
    QGraphicsItem *item = itemAt(scenePos, QTransform());
    while (item) {
        if (auto *block = dynamic_cast<BlockItem *>(item)) {
            return block;
        }
        item = item->parentItem();
    }
    return nullptr;
}

void CanvasScene::placeBlockInNearestStack(BlockItem *block)
{
    removeBlockFromStacks(block);

    if (block->isLoop()) {
        if (!m_loopChildren.contains(block)) {
            m_loopChildren.insert(block, {});
        }
        insertIntoMainStack(block, mainInsertionIndex(block));
        return;
    }

    BlockItem *targetLoop = nullptr;
    int targetIndex = 0;
    if (nearestLoopInsertion(block, targetLoop, targetIndex)) {
        m_loopChildren[targetLoop].insert(targetIndex, block);
        return;
    }

    insertIntoMainStack(block, mainInsertionIndex(block));
}

void CanvasScene::deleteBlock(BlockItem *block)
{
    if (!block) {
        return;
    }

    clearTrackedLoopDrag();

    if (block->isLoop()) {
        const QVector<BlockItem *> children = m_loopChildren.value(block);
        for (BlockItem *child : children) {
            removeBlockFromStacks(child);
            removeItem(child);
            delete child;
        }
        m_loopChildren.remove(block);
    }

    removeBlockFromStacks(block);
    removeItem(block);
    delete block;

    layoutStacks();
}

void CanvasScene::insertIntoMainStack(BlockItem *block, int index)
{
    index = std::clamp(index, 0, static_cast<int>(m_mainStack.size()));
    m_mainStack.insert(index, block);
}

void CanvasScene::removeBlockFromStacks(BlockItem *block)
{
    m_mainStack.removeAll(block);

    for (auto it = m_loopChildren.begin(); it != m_loopChildren.end(); ++it) {
        it.value().removeAll(block);
    }
}

int CanvasScene::mainInsertionIndex(BlockItem *block) const
{
    const qreal blockCenterY = block->sceneBoundingRect().center().y();
    for (int i = 0; i < m_mainStack.size(); ++i) {
        if (blockCenterY < m_mainStack[i]->sceneBoundingRect().center().y()) {
            return i;
        }
    }
    return static_cast<int>(m_mainStack.size());
}

bool CanvasScene::nearestLoopInsertion(BlockItem *block, BlockItem *&targetLoop, int &targetIndex) const
{
    qreal bestDistance = SnapDistance;
    bool found = false;
    const QPointF blockCenter = block->sceneBoundingRect().center();

    for (BlockItem *candidate : m_mainStack) {
        if (!candidate->isLoop()) {
            continue;
        }

        const QRectF generousBody = candidate->bodySceneRect().adjusted(-SnapDistance, -SnapDistance,
                                                                        SnapDistance, SnapDistance);
        const bool nearLoopBody = generousBody.contains(blockCenter);
        const QVector<BlockItem *> children = m_loopChildren.value(candidate);

        for (int index = 0; index <= children.size(); ++index) {
            const QPointF delta = blockCenter - candidate->slotSceneCenter(index);
            const qreal distance = std::hypot(delta.x(), delta.y());
            if ((nearLoopBody || distance <= SnapDistance) && (!found || distance < bestDistance)) {
                bestDistance = distance;
                targetLoop = candidate;
                targetIndex = index;
                found = true;
            }
        }
    }

    return found;
}

void CanvasScene::layoutStacks()
{
    qreal y = MainStackTop;

    for (BlockItem *block : m_mainStack) {
        if (block->isLoop()) {
            layoutLoop(block, QPointF(MainStackX, y));
        } else {
            block->setPos(MainStackX, y);
        }

        y += block->rect().height() + MainStackGap;
    }

    updateSceneRectForContent();
}

void CanvasScene::layoutLoop(BlockItem *loop, const QPointF &pos)
{
    QVector<BlockItem *> &children = m_loopChildren[loop];
    loop->resizeLoopForSlotCount(children.size() + 1);
    loop->setPos(pos);

    for (int i = 0; i < children.size(); ++i) {
        children[i]->setPos(loop->slotScenePos(i));
    }

    loop->update();
}

void CanvasScene::moveTrackedLoopChildren()
{
    if (!m_draggedLoop) {
        return;
    }

    const QPointF currentLoopPos = m_draggedLoop->scenePos();
    const QPointF delta = currentLoopPos - m_previousLoopPos;
    if (qFuzzyIsNull(delta.x()) && qFuzzyIsNull(delta.y())) {
        return;
    }

    for (BlockItem *child : m_draggedLoopChildren) {
        if (child && !child->isSelected()) {
            child->setPos(child->pos() + delta);
        }
    }

    m_previousLoopPos = currentLoopPos;
}

void CanvasScene::clearTrackedLoopDrag()
{
    m_draggedBlock = nullptr;
    m_draggedLoop = nullptr;
    m_draggedLoopChildren.clear();
    m_previousLoopPos = QPointF();
}

void CanvasScene::executeBlock(BlockItem *block, QTextEdit *output, int depth)
{
    const QString indent(depth * 2, ' ');

    if (!block->isLoop()) {
        output->append(indent + "- " + titleForBlock(block->blockType()));
        return;
    }

    const int count = block->loopCount();
    output->append(indent + "- Loop x" + QString::number(count));

    for (int i = 1; i <= count; ++i) {
        output->append(indent + "  iteration " + QString::number(i));
        for (BlockItem *child : m_loopChildren.value(block)) {
            executeBlock(child, output, depth + 2);
        }
    }
}

void CanvasScene::resetSceneRect()
{
    setSceneRect(0, 0, MinSceneWidth, MinSceneHeight);
}

void CanvasScene::updateSceneRectForContent()
{
    QRectF contentRect = itemsBoundingRect().adjusted(0, 0, SceneMargin, SceneMargin);
    contentRect = contentRect.united(QRectF(0, 0, MinSceneWidth, MinSceneHeight));
    contentRect.setLeft(0);
    contentRect.setTop(0);

    setSceneRect(contentRect);
}

} // namespace QtStudy
