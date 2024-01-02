#ifndef PACMAN4_MODEL_H
#define PACMAN4_MODEL_H

#include "../datastruct/Pos.h"
#include "../Subject.h"

class Model: public Subject {
protected:
    Pos pos;
public:
    explicit Model(const Pos &pos);
public:
    /**
     * Get the position of the model
     * @return
     */
    [[nodiscard]] const Pos &getPos() const;
    /**
     * Get euclidean distance between 2 models
     * @param other
     * @return
     */
    [[nodiscard]] float getDist(const Model &other);
};


#endif //PACMAN4_MODEL_H
