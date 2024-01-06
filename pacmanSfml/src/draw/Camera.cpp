#include "Camera.h"

Camera::Camera(float x, float y, float screenWidth, float screenHeight, int mapWidth, int mapHeight)
: x(x), y(y), screenWidth(screenWidth), screenHeight(screenHeight) {
    viewCellDims = {screenWidth/(float)mapWidth, screenHeight/(float)mapHeight};
}

std::pair<float, float> Camera::getViewPos(float worldX, float worldY) const {
    return {translateX(worldX), translateY(worldY)};
}

std::pair<float, float> Camera::getSpriteScale(float textureWidth, float textureHeight) const {
    return {viewCellDims.first/textureWidth, viewCellDims.second/textureHeight};
}

void Camera::setTexture(sf::Sprite &sprite, const sf::Texture &texture, int cellsHorizontal, int cellsVertical) const {
    sprite.setTexture(texture);
    sf::Vector2<unsigned int> textureSize = texture.getSize();
    std::pair<float,float> spriteScale = getSpriteScale((float)textureSize.x/(float)cellsHorizontal, (float)textureSize.y/(float)cellsVertical);
    sprite.setScale(spriteScale.first, spriteScale.second);
}

void Camera::setPosition(sf::Sprite &sprite, float worldX, float worldY) const {
    std::pair<float, float> vPos = getViewPos(worldX, worldY);
    sprite.setPosition(vPos.first, vPos.second);
}

const std::pair<float, float> &Camera::getViewCellDims() const {
    return viewCellDims;
}

float Camera::translateX(float worldX) const {
    return x+worldX*viewCellDims.first;
}

float Camera::translateY(float worldY) const {
    return y+worldY*viewCellDims.second;
}