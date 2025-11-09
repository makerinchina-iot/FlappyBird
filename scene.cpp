#include "scene.h"

Scene::Scene(QObject *parent) : QGraphicsScene{parent},
                                gameOn(false),
                                score(0),
                                bestScore(0),
                                picGameOver(nullptr),
                                textScore(nullptr)
{
    setUpSky();
    setUpPillarTimer();
    addBird();
}

void Scene::setUpSky()
{
    QGraphicsPixmapItem *pixItem = new QGraphicsPixmapItem(QPixmap(":/res/pic/sky.png"));
    pixItem->setPos(QPointF(0, 0) - QPointF(pixItem->boundingRect().width() / 2, pixItem->boundingRect().height() / 2));
    this->addItem(pixItem);
}

void Scene::setUpPillarTimer()
{

    pillarTimer = new QTimer(this);
    connect(pillarTimer, &QTimer::timeout, [=]()
    {

        //when timeout add one new pillar
        PillarItem *pillar = new PillarItem();

        connect(pillar, &PillarItem::colliDetected, [=]() {
            pillarTimer->stop();

            //freeze bird and pillar
            freezeToGround();

            gameOn = false;

            showGameOverInfo();

            spdlog::debug("score : {}, best socre : {}", score, bestScore);

        });

        this->addItem(pillar); 
    });

    // pillarTimer->start(1000);
}

void Scene::addBird()
{
    bird = new BirdItem(QPixmap(":/res/pic/bird_up.png"));
    this->addItem(bird);
}

void Scene::startGame()
{
    bird->startFlying();

    gameOn = true;

    cleanPillars();

    hideGameOverInfo();

    pillarTimer->start(2000);

    score = 0;
}

void Scene::freezeToGround()
{
    bird->freezeToGround();

    QList<QGraphicsItem *> items = this->items();
    foreach (QGraphicsItem *item, items)
    {
        PillarItem *pillar = dynamic_cast<PillarItem *>(item);
        if (pillar)
        {
            pillar->freezeToGround();
        }
    }
}

void Scene::cleanPillars()
{
    QList<QGraphicsItem *> items = this->items();
    foreach (QGraphicsItem *item, items)
    {
        PillarItem *pillar = dynamic_cast<PillarItem *>(item);
        if (pillar)
        {
            this->removeItem(pillar);
            delete pillar;
        }
    }
}

void Scene::addScore()
{
    score++;

    if(score > bestScore){
        bestScore = score;
    }
}

void Scene::showGameOverInfo()
{
    picGameOver = new QGraphicsPixmapItem(QPixmap(":/res/pic/gameOver.png"));
    picGameOver->setPos(QPointF(0, 0) - QPointF(picGameOver->boundingRect().width() / 2, picGameOver->boundingRect().height() / 2));
    addItem(picGameOver);

    textScore = new QGraphicsTextItem();
    QString htmlText = QString( "<div style='color: #caa80dff;font-size: 28px;'>SCORE: <b>%1</b><br>BEST SCORE: <b>%2</b></div>").arg(score).arg(bestScore);
    textScore->setHtml(htmlText);
    textScore->setPos(QPointF(0, 0) - QPointF(textScore->boundingRect().width() / 2, -picGameOver->boundingRect().height()));
    addItem(textScore);

}

void Scene::hideGameOverInfo()
{
    if(picGameOver){
        removeItem(picGameOver);
        delete picGameOver;
    }
    if(textScore){
        removeItem(textScore);
        delete textScore;
    }
}

void Scene::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Space)
    {
        if (gameOn)
        {
            bird->shootUp();
        }
    }

    QGraphicsScene::keyPressEvent(event);
}

void Scene::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
    if (event->button() == Qt::LeftButton)
    {
        if (gameOn)
        {
            bird->shootUp();
        }
    }

    QGraphicsScene::mousePressEvent(event);
}
