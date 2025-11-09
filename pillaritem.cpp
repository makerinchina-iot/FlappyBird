#include "pillaritem.h"

#include <QRandomGenerator>
#include <QGraphicsScene>

#include <spdlog/spdlog.h>

PillarItem::PillarItem() : 
    topPillarItem(new QGraphicsPixmapItem(QPixmap(":/res/pic/pillar.png"))),
    bottomPillarItem(new QGraphicsPixmapItem(QPixmap(":/res/pic/pillar.png"))),
    passedBird(false)
{

    topPillarItem->setPos(QPointF(0, 0) - QPointF(topPillarItem->boundingRect().width() / 2, topPillarItem->boundingRect().height() + 60));
    bottomPillarItem->setPos(QPointF(0,0)+QPointF(-bottomPillarItem->boundingRect().width()/2, 60));

    this->addToGroup(topPillarItem);
    this->addToGroup(bottomPillarItem);

    yPos = QRandomGenerator::global()->bounded(150);
    int xRandomizer = QRandomGenerator::global()->bounded(500);

    this->setPos(QPointF(0, 0) + QPointF(260+xRandomizer, yPos));

    xAnimation = new QPropertyAnimation(this, "x", this);
    xAnimation->setStartValue(260 + xRandomizer);
    xAnimation->setEndValue(-260);
    xAnimation->setEasingCurve(QEasingCurve::Linear);
    xAnimation->setDuration(2500);

    //delete the PillarItem when the animation is finished
    connect(xAnimation, &QPropertyAnimation::finished, [=](){
        this->scene()->removeItem(this);
        delete this;
    });

    xAnimation->start();


    spdlog::info("PillarItem created");
}

PillarItem::~PillarItem()
{
    delete topPillarItem;
    delete bottomPillarItem;

    spdlog::info("PillarItem destroyed");
}

qreal PillarItem::x() const
{
    return m_x;
}

bool PillarItem::colliWithBird()
{
    auto topColliItems = topPillarItem->collidingItems();
    auto bottomColliItems = bottomPillarItem->collidingItems();
    QList<QGraphicsItem *> colliItems = topColliItems + bottomColliItems;
    foreach(QGraphicsItem *item, colliItems){
        BirdItem *birdItem = dynamic_cast<BirdItem *>(item);
        if(birdItem) {
            return true;
        }
    }

    return false;
}

void PillarItem::freezeToGround()
{
    xAnimation->stop();
}

void PillarItem::setX(qreal x)
{
    m_x = x;

    if((x<0) && (!passedBird)){
        passedBird = true;

        auto myScene = dynamic_cast<Scene *>(this->scene());
        if(myScene){
            myScene->addScore();

            spdlog::info("passed pillar");
        }
    }

    if(colliWithBird()){
        emit colliDetected();
    }

    this->setPos(QPointF(0, 0) + QPointF(x, yPos));
}