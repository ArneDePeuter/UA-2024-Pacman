#include "Camera.h"

Camera::Camera(int screenWidth, int screenHeight, int mapWidth, int mapHeight)
: screenWidth(screenWidth), screenHeight(screenHeight) {
    viewCellDims = {screenWidth/mapWidth, screenHeight/mapHeight};
}

std::pair<float, float> Camera::getViewPos(float worldX, float worldY) const {
    return {worldX*viewCellDims.first, worldY*viewCellDims.second};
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

int Camera::getScreenWidth() const {
    return screenWidth;
}

int Camera::getScreenHeight() const {
    return screenHeight;
}
