#ifndef PILLARITEM_H
#define PILLARITEM_H

#include <QObject>
#include <QGraphicsItemGroup>
#include <QPropertyAnimation>

#include "birditem.h"
#include "scene.h"

class PillarItem : public QObject, public QGraphicsItemGroup
{
    Q_OBJECT
    Q_PROPERTY(qreal x READ x WRITE setX);

public:
    explicit PillarItem();
    ~PillarItem();

    qreal x() const;

    bool colliWithBird();

    void freezeToGround();

signals:
    void colliDetected();

public slots:
    void setX(qreal x);

private:
    QGraphicsPixmapItem *topPillarItem;
    QGraphicsPixmapItem *bottomPillarItem;
    QPropertyAnimation *xAnimation;

    qreal m_x;
    int yPos;

    bool passedBird;
};

#endif // PILLARITEM_H
