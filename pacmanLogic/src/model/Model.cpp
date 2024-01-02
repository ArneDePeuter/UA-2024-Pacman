#include "../../include/pacmanLogic/model/Model.h"

Model::Model(const Pos &pos): Subject(), pos(pos) {}

const Pos &Model::getPos() const {
    return pos;
}

float Model::getDist(const Model &other) {
    return pos.getDist(other.pos);
}
