#ifndef PACMANSFML_CAMERA_H
#define PACMANSFML_CAMERA_H

#include <utility>
#include <SFML/Graphics.hpp>


class Camera {
private:
    float x;
    float y;
    float screenWidth;
    float screenHeight;
    std::pair<float,float> viewCellDims;
public:
    Camera(float x, float y, float screenWidth, float screenHeight, int mapWidth, int mapHeight);
public:
    void setTexture(sf::Sprite &sprite, const sf::Texture &texture) const;
public:
    [[nodiscard]] std::pair<float,float> getViewPos(float worldX, float worldY) const;
    [[nodiscard]] std::pair<float,float> getSpriteScale(float textureWidth, float textureHeight) const;
    [[nodiscard]] const std::pair<float, float> &getViewCellDims() const;
    [[nodiscard]] float getScreenWidth() const;
    [[nodiscard]] float getScreenHeight() const;
    [[nodiscard]] float getX() const;
    [[nodiscard]] float getY() const;
};


#endif //PACMANSFML_CAMERA_H
