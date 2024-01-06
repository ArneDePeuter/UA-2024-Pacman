#include "ModelView.h"
#include <utility>

ModelView::ModelView(std::shared_ptr<Camera> camera, float worldX, float worldY)
: DrawAble(), camera(std::move(camera)), worldX(worldX), worldY(worldY) {}
