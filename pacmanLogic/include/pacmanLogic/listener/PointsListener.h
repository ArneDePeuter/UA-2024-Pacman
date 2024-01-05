#ifndef PACMANLOGIC_POINTSLISTENER_H
#define PACMANLOGIC_POINTSLISTENER_H


class PointsListener {
public:
    PointsListener() = default;
    virtual bool onPoints(float points)=0;
};


#endif //PACMANLOGIC_POINTSLISTENER_H
