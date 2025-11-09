#ifndef BIRDITEM_H
#define BIRDITEM_H

#include <QObject>
#include <QGraphicsPixmapItem>
#include <QTimer>
#include <spdlog/spdlog.h>

#include <QPropertyAnimation>
#include <QGraphicsScene>

class BirdItem : public QObject, public QGraphicsPixmapItem
{
    Q_OBJECT

    Q_PROPERTY(qreal y READ y WRITE setY);
    Q_PROPERTY(qreal rotation READ rotation WRITE setRotation);

public:
    explicit BirdItem(QPixmap pixmap);
    ~BirdItem();

    qreal y() const;
    qreal rotation() const;

    void startFlying();
    void freezeToGround();

    void rotateTo(const qreal end, const qreal duration, const QEasingCurve &curve);
    void shootUp();
    void fallDownToGrouondIfNecessary();

    enum WingPosition
    {
        WingPositionUp,
        WingPositionDown,
        WingPositionMiddle
    };

    enum WingDirection
    {
        WingDirectionUp,
        WingDirectionDown
    };

private:
    void updatePixmap();

public slots:
    void setY(qreal y);
    void setRotation(qreal rotation);

private:
    WingPosition wingPosition;
    WingDirection wingDirection;

    qreal m_y;
    qreal m_rotation;
    qreal groundPos;

    QPropertyAnimation *animationYposition;
    QPropertyAnimation *animationRotation;
};

#endif
