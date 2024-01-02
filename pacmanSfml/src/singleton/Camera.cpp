#include "Camera.h"

WindowContext::WindowContext(float playX, float playY, float playWidth, float playHeight, int mapWidth, int mapHeight)
: playX(playX), playY(playY), playWidth(playWidth), playHeight(playHeight), mapWidth(mapWidth), mapHeight(mapHeight) {}

Camera &Camera::getInstance() {
    static Camera instance;
    return instance;
}

void Camera::setWindowContext(const WindowContext &newWindowContext) {
    windowContext = newWindowContext;
}

std::pair<float, float> Camera::getViewPos(float worldX, float worldY) {
    return {0.0f, 0.0f};
}

std::pair<float, float> Camera::getSpriteScale(float textureWidth, float textureHeight) {
    return {0.0f, 0.0f};
}