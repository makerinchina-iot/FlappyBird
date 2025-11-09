#ifndef SCENE_H
#define SCENE_H

#include <QObject>
#include <QGraphicsScene>
#include <QGraphicsPixmapItem>
#include <QTimer>
#include <QKeyEvent>
#include <QGraphicsSceneMouseEvent>

#include "pillaritem.h"
#include "birditem.h"

class Scene : public QGraphicsScene
{
    Q_OBJECT
public:
    explicit Scene(QObject *parent = nullptr);

    void setUpSky();
    void setUpPillarTimer();
    void addBird();

    void startGame();
    void freezeToGround();
    void cleanPillars();

    void addScore();

    void showGameOverInfo();
    void hideGameOverInfo();

    void keyPressEvent(QKeyEvent *event);
    void mousePressEvent(QGraphicsSceneMouseEvent *event);

signals:

private:
    QTimer *pillarTimer;
    BirdItem *bird;
    bool gameOn;

    uint64_t score;
    uint64_t bestScore;

    QGraphicsPixmapItem *picGameOver;
    QGraphicsTextItem *textScore;
};

#endif // SCENE_H
