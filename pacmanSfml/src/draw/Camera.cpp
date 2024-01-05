#include "Camera.h"
#include "../draw2/Camera.h"


Camera::Camera(float x, float y, float screenWidth, float screenHeight, int mapWidth, int mapHeight)
: x(x), y(y), screenWidth(screenWidth), screenHeight(screenHeight) {
    viewCellDims = {screenWidth/(float)mapWidth, screenHeight/(float)mapHeight};
}

std::pair<float, float> Camera::getViewPos(float worldX, float worldY) const {
    return {x+worldX*viewCellDims.first, y+worldY*viewCellDims.second};
}

std::pair<float, float> Camera::getSpriteScale(float textureWidth, float textureHeight) const {
    return {viewCellDims.first/textureWidth, viewCellDims.second/textureHeight};
}

void Camera::setTexture(sf::Sprite &sprite, const sf::Texture &texture) const {
    sprite.setTexture(texture);
    sf::Vector2<unsigned int> textureSize = texture.getSize();
    std::pair<float,float> spriteScale = getSpriteScale((float)textureSize.x, (float)textureSize.y);
    sprite.setScale(spriteScale.first, spriteScale.second);
}

const std::pair<float, float> &Camera::getViewCellDims() const {
    return viewCellDims;
}

float Camera::getScreenWidth() const {
    return screenWidth;
}

float Camera::getScreenHeight() const {
    return screenHeight;
}

float Camera::getX() const {
    return x;
}

float Camera::getY() const {
    return y;
}
