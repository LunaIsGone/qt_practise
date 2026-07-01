#pragma once

#include <QFrame>
#include <QPoint>
#include <QString>

class QMouseEvent;
class QPaintEvent;
class QWidget;

namespace QtStudy {

class PaletteBlock : public QFrame
{
public:
    PaletteBlock(const QString &type, QWidget *parent = nullptr);

protected:
    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void paintEvent(QPaintEvent *event) override;

private:
    QString m_type;
    QPoint m_dragStart;
};

QWidget *createPalette();

} // namespace QtStudy
