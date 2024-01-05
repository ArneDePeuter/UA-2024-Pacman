#include "ModelView.h"

ModelView::ModelView(const std::shared_ptr<Camera> &camera, float worldX, float worldY)
: camera(camera), worldX(worldX), worldY(worldY) {}
