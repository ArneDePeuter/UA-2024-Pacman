#include "EntityView.h"

EntityView::EntityView(const std::shared_ptr<Camera> &camera, float worldX, float worldY, Direction direction)
: ModelView(camera, worldX, worldY), direction_(direction) {}

bool EntityView::onMove(float x, float y) {
    worldX = x;
    worldY = y;
    return true;
}

bool EntityView::onChangedDirection(Direction direction) {
    direction_ = direction;
    return true;
}
