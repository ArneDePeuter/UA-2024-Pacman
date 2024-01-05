#ifndef PACMANLOGIC_MOVELISTENER_H
#define PACMANLOGIC_MOVELISTENER_H


class MoveListener {
public:
    virtual bool onMove(float x, float y)=0;
};


#endif //PACMANLOGIC_MOVELISTENER_H
