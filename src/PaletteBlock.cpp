#include "PaletteBlock.h"

#include "BlockDefinitions.h"

#include <QApplication>
#include <QDrag>
#include <QLabel>
#include <QMimeData>
#include <QMouseEvent>
#include <QPainter>
#include <QPen>
#include <QVBoxLayout>
#include <QWidget>

namespace QtStudy {

PaletteBlock::PaletteBlock(const QString &type, QWidget *parent)
    : QFrame(parent),
      m_type(type)
{
    setFixedSize(type == "loop" ? QSize(190, 76) : QSize(150, 52));
    setCursor(Qt::OpenHandCursor);
    setToolTip("Drag to the canvas");
}

void PaletteBlock::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        m_dragStart = event->pos();
        setCursor(Qt::ClosedHandCursor);
    }
}

void PaletteBlock::mouseReleaseEvent(QMouseEvent *event)
{
    Q_UNUSED(event)
    setCursor(Qt::OpenHandCursor);
}

void PaletteBlock::mouseMoveEvent(QMouseEvent *event)
{
    if (!(event->buttons() & Qt::LeftButton)) {
        return;
    }

    if ((event->pos() - m_dragStart).manhattanLength() < QApplication::startDragDistance()) {
        return;
    }

    auto *mime = new QMimeData;
    mime->setData(BlockMimeType, m_type.toUtf8());

    auto *drag = new QDrag(this);
    drag->setMimeData(mime);
    drag->setPixmap(grab());
    drag->setHotSpot(event->pos());
    drag->exec(Qt::CopyAction);
    setCursor(Qt::OpenHandCursor);
}

void PaletteBlock::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event)

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setBrush(colorForBlock(m_type));
    painter.setPen(QPen(QColor("#28313d"), 1.5));
    painter.drawRoundedRect(rect().adjusted(1, 1, -2, -2), 8, 8);

    painter.setPen(Qt::white);
    painter.setFont(QFont("Segoe UI", 10, QFont::DemiBold));
    painter.drawText(rect().adjusted(12, 0, -12, 0), Qt::AlignVCenter | Qt::AlignLeft,
                     titleForBlock(m_type));

    if (m_type == "loop") {
        painter.setPen(QPen(QColor(255, 255, 255, 180), 1.5, Qt::DashLine));
        painter.drawRoundedRect(rect().adjusted(14, 36, -14, -12), 5, 5);
    }
}

QWidget *createPalette()
{
    auto *panel = new QWidget;
    auto *layout = new QVBoxLayout(panel);
    layout->setContentsMargins(16, 16, 16, 16);
    layout->setSpacing(12);

    auto *title = new QLabel("Actions");
    title->setStyleSheet("font-weight: 700; color: #1f2937;");
    layout->addWidget(title);

    layout->addWidget(new PaletteBlock("move"));
    layout->addWidget(new PaletteBlock("wait"));
    layout->addWidget(new PaletteBlock("print"));

    auto *flowTitle = new QLabel("Flow Control");
    flowTitle->setStyleSheet("font-weight: 700; color: #1f2937; margin-top: 12px;");
    layout->addWidget(flowTitle);

    layout->addWidget(new PaletteBlock("loop"));
    layout->addStretch();

    panel->setMinimumWidth(230);
    panel->setStyleSheet("background: #eef2f7;");
    return panel;
}

} // namespace QtStudy
