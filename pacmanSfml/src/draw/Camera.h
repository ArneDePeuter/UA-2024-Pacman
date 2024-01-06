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
    void setTexture(sf::Sprite &sprite, const sf::Texture &texture, int cellsHorizontal = 1, int cellsVertical = 1) const;
    void setPosition(sf::Sprite &sprite, float worldX, float worldY) const;
public:
    [[nodiscard]] std::pair<float,float> getViewPos(float worldX, float worldY) const;
    [[nodiscard]] float translateX(float worldX) const;
    [[nodiscard]] float translateY(float worldY) const;
    [[nodiscard]] const std::pair<float, float> &getViewCellDims() const;
    [[nodiscard]] std::pair<float,float> getSpriteScale(float textureWidth, float textureHeight) const;
};


#endif //PACMANSFML_CAMERA_H
