#ifndef PACMANSFML_CAMERA_H
#define PACMANSFML_CAMERA_H

#include <utility>
#include <SFML/Graphics.hpp>

struct WindowContext {
    int screenWidth;
    int screenHeight;
    int mapWidth;
    int mapHeight;
    std::pair<float,float> factor;

    WindowContext(int screenWidth, int screenHeight, int mapWidth, int mapHeight);
    WindowContext() = default;
};

class Camera {
private:
    WindowContext windowContext;
public:
    static Camera &getInstance();
public:
    void setWindowContext(const WindowContext &newWindowContext);
    [[nodiscard]] std::pair<float,float> getViewPos(float worldX, float worldY) const;
    [[nodiscard]] std::pair<float,float> getSpriteScale(float textureWidth, float textureHeight) const;
    void setTexture(sf::Sprite &sprite, const sf::Texture &texture) const;
private:
    explicit Camera() = default;
    virtual ~Camera() = default;
public:
    Camera(const Camera&) = delete;
    Camera& operator=(const Camera&) = delete;
};


#endif //PACMANSFML_CAMERA_H
