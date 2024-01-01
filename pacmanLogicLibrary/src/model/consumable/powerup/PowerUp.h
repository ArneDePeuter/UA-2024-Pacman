#ifndef PACMANSFMLLIBRARY_POWERUP_H
#define PACMANSFMLLIBRARY_POWERUP_H

#include "model/consumable/Consumable.h"

class PowerUp: public Consumable {
private:
    float duration;
public:
    PowerUp(const Pos &pos, float value, float duration);
};


#endif //PACMANSFMLLIBRARY_POWERUP_H
