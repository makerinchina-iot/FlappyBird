#include "widget.h"
#include "./ui_widget.h"

#include <QGraphicsPixmapItem>
#include <QGraphicsView>

#include "birditem.h"

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);

    this->setWindowTitle("Flappy Bird");

    scene = new Scene(this);
    scene->setSceneRect(-250, -300, 500, 600);

    // scene->addLine(-400, 0, 400, 0, QPen(Qt::blue));
    // scene->addLine(0, -400, 0, 400, QPen(Qt::blue));

    ui->graphicsView->setScene(scene);

    ui->startGameButton->setFocusPolicy(Qt::NoFocus);
}

void Widget::on_startGameButton_clicked()
{
    scene->startGame();
}

Widget::~Widget()
{
    delete ui;
}

