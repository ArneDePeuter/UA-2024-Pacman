#ifndef PACMANSFML_ENTITYVIEW_H
#define PACMANSFML_ENTITYVIEW_H

#include <pacmanLogic/listener/MoveListener.h>
#include <pacmanLogic/listener/ChangedDirectionListener.h>
#include "ModelView.h"

class EntityView: public ModelView, public MoveListener, public ChangedDirectionListener {
protected:
    Direction direction_;
public:
    EntityView(const std::shared_ptr<Camera> &camera, float worldX, float worldY, Direction direction);
public:
    bool onMove(float x, float y) override;
    bool onChangedDirection(Direction direction) override;
};


#endif //PACMANSFML_ENTITYVIEW_H
