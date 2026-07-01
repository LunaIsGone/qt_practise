#include "CanvasScene.h"
#include "PaletteBlock.h"

#include <QApplication>
#include <QGraphicsView>
#include <QHBoxLayout>
#include <QMainWindow>
#include <QPushButton>
#include <QScrollBar>
#include <QSplitter>
#include <QTextEdit>
#include <QVBoxLayout>
#include <QWidget>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QMainWindow window;
    window.setWindowTitle("Qt Study - Block Flow");
    window.resize(1080, 720);

    auto *scene = new QtStudy::CanvasScene(&window);

    auto *view = new QGraphicsView(scene);
    view->setAcceptDrops(true);
    view->setRenderHint(QPainter::Antialiasing);
    view->setDragMode(QGraphicsView::RubberBandDrag);
    view->setViewportUpdateMode(QGraphicsView::BoundingRectViewportUpdate);
    view->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    view->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    view->setAlignment(Qt::AlignLeft | Qt::AlignTop);

    auto *runButton = new QPushButton("Run Flow");
    auto *clearButton = new QPushButton("Clear Canvas");
    auto *output = new QTextEdit;
    output->setReadOnly(true);
    output->setMinimumHeight(130);
    output->setPlaceholderText("Execution output appears here.");

    auto *toolbar = new QWidget;
    auto *toolbarLayout = new QHBoxLayout(toolbar);
    toolbarLayout->setContentsMargins(0, 0, 0, 0);
    toolbarLayout->addWidget(runButton);
    toolbarLayout->addWidget(clearButton);
    toolbarLayout->addStretch();

    auto *leftPanel = new QWidget;
    auto *leftLayout = new QVBoxLayout(leftPanel);
    leftLayout->setContentsMargins(12, 12, 12, 12);
    leftLayout->addWidget(toolbar);
    leftLayout->addWidget(view, 1);
    leftLayout->addWidget(output);

    auto *splitter = new QSplitter;
    splitter->addWidget(leftPanel);
    splitter->addWidget(QtStudy::createPalette());
    splitter->setStretchFactor(0, 1);
    splitter->setStretchFactor(1, 0);
    splitter->setSizes({820, 240});

    QObject::connect(runButton, &QPushButton::clicked, [scene, output]() {
        scene->runFlow(output);
    });

    QObject::connect(clearButton, &QPushButton::clicked, [scene, output]() {
        scene->clearFlow();
        output->clear();
    });

    window.setCentralWidget(splitter);
    window.show();
    view->horizontalScrollBar()->setValue(view->horizontalScrollBar()->minimum());
    view->verticalScrollBar()->setValue(view->verticalScrollBar()->minimum());

    return app.exec();
}
