#include "birditem.h"

BirdItem::BirdItem(QPixmap pixmap) :
    wingPosition(WingPosition::WingPositionUp),
    wingDirection(WingDirection::WingDirectionUp)
{

    this->setPixmap(pixmap);

    QTimer *birdWingTimer = new QTimer(this);
    connect(birdWingTimer, &QTimer::timeout, [=](){
        updatePixmap();
    });
    birdWingTimer->start(100);

    groundPos = this->scenePos().y() + 290;

    animationYposition = new QPropertyAnimation(this, "y",this);
    animationYposition->setStartValue(scenePos().y());
    animationYposition->setEndValue(groundPos);
    animationYposition->setEasingCurve(QEasingCurve::InQuad);
    animationYposition->setDuration(1000);
    // animationYposition->start();

    animationRotation = new QPropertyAnimation(this, "rotation",this);

    // rotateTo(90, 1500, QEasingCurve::InQuad);

    spdlog::info("BirdItem Created");
}

void BirdItem::updatePixmap()
{

    if(wingPosition == WingPosition::WingPositionMiddle) {
        // next to up or down
        if(wingDirection == WingDirection::WingDirectionUp){
            //next to down
            setPixmap(QPixmap(":/res/pic/bird_down.png"));
            wingDirection = WingDirection::WingDirectionDown;
            wingPosition = WingPosition::WingPositionDown;
        }else{
            //next to up
            setPixmap(QPixmap(":/res/pic/bird_up.png"));
            wingDirection = WingDirection::WingDirectionUp;
            wingPosition = WingPosition::WingPositionUp;
        }
    }else{
        //next to middle
        wingPosition = WingPosition::WingPositionMiddle;
        setPixmap(QPixmap(":/res/pic/bird_middle.png"));
    }

}

void BirdItem::setRotation(qreal rotation)
{
    m_rotation = rotation;

    QPointF c = boundingRect().center();

    QTransform t;
    t.translate(c.x(), c.y());
    t.rotate(rotation);
    t.translate(-c.x(), -c.y());
    setTransform(t);
}

BirdItem::~BirdItem()
{
    spdlog::info("BirdItem Destroyed");
}

qreal BirdItem::y() const
{
    return m_y;
}

qreal BirdItem::rotation() const
{
    return m_rotation;
}

void BirdItem::startFlying()
{

    animationYposition->start();
    rotateTo(90, 1500, QEasingCurve::InQuad);
}

void BirdItem::freezeToGround()
{
    animationYposition->stop();
    animationRotation->stop();
}

void BirdItem::rotateTo(const qreal end, const qreal duration, const QEasingCurve & curve)
{
    animationRotation->setStartValue(this->rotation());
    animationRotation->setEndValue(end);
    animationRotation->setDuration(duration);
    animationRotation->setEasingCurve(curve);

    animationRotation->start();
}

void BirdItem::shootUp()
{
    animationYposition->stop();
    animationRotation->stop();

    qreal curPosY = this->y();
    animationYposition->setStartValue(curPosY);
    animationYposition->setEndValue(curPosY - scene()->height() / 16);
    animationYposition->setDuration(285);
    animationYposition->setEasingCurve(QEasingCurve::OutQuad);

    connect(animationYposition, &QVariantAnimation::finished, [this]() {
        fallDownToGrouondIfNecessary();
    });
    
    animationYposition->start();

    rotateTo(20, 200, QEasingCurve::OutCubic);
}

void BirdItem::fallDownToGrouondIfNecessary()
{
    if(y() < groundPos){
        animationRotation->stop();
        // animationYposition->stop();

        animationYposition->setStartValue(y());
        animationYposition->setEndValue(groundPos);
        animationYposition->setEasingCurve(QEasingCurve::InQuad);
        animationYposition->setDuration(1200);
        animationYposition->start();

        rotateTo(90, 1100, QEasingCurve::InCubic);
    }
}

void BirdItem::setY(qreal y)
{
    moveBy(0, y - m_y);
    m_y = y;
}


