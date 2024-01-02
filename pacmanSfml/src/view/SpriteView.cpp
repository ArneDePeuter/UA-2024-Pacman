#include "SpriteView.h"
#include "../singleton/Camera.h"

void SpriteView::move(float worldX, float worldY) {
    std::pair<float,float> viewPos = Camera::getInstance().getViewPos(worldX, worldY);
    sprite.setPosition(viewPos.first, viewPos.second);
}

void SpriteView::setTexture(const sf::Texture& texture) {
    sprite.setTexture(texture);
    sf::Vector2<unsigned int> textureSize = texture.getSize();
    std::pair<float,float> spriteScale = Camera::getInstance().getSpriteScale((float)textureSize.x, (float)textureSize.y);
    sprite.setScale(spriteScale.first, spriteScale.second);
}