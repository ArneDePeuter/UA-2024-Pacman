#include "Camera.h"

WindowContext::WindowContext(int screenWidth, int screenHeight, int mapWidth, int mapHeight)
: screenWidth(screenWidth), screenHeight(screenHeight), mapWidth(mapWidth), mapHeight(mapHeight) {
    factor = {screenWidth/mapWidth, screenHeight/mapHeight};
}

Camera &Camera::getInstance() {
    static Camera instance;
    return instance;
}

void Camera::setWindowContext(const WindowContext &newWindowContext) {
    windowContext = newWindowContext;
}

std::pair<float, float> Camera::getViewPos(float worldX, float worldY) const {
    return {worldX*windowContext.factor.first, worldY*windowContext.factor.second};
}

std::pair<float, float> Camera::getSpriteScale(float textureWidth, float textureHeight) const {
    return {windowContext.factor.first/textureWidth, windowContext.factor.second/textureHeight};
}

void Camera::setTexture(sf::Sprite &sprite, const sf::Texture &texture) const {
    sprite.setTexture(texture);
    sf::Vector2<unsigned int> textureSize = texture.getSize();
    std::pair<float,float> spriteScale = getSpriteScale((float)textureSize.x, (float)textureSize.y);
    sprite.setScale(spriteScale.first, spriteScale.second);
}