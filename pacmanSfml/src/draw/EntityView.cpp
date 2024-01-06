#include "EntityView.h"
#include <utility>

EntityView::EntityView(std::shared_ptr<Camera> camera, float worldX, float worldY, Direction direction)
: ModelView(std::move(camera), worldX, worldY), direction_(direction) {}

bool EntityView::onMove(float x, float y) {
    worldX = x;
    worldY = y;
    return true;
}

bool EntityView::onChangedDirection(Direction direction) {
    direction_ = direction;
    return true;
}
