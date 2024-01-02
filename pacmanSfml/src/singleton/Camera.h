#ifndef PACMANSFML_CAMERA_H
#define PACMANSFML_CAMERA_H

#include <utility>

struct WindowContext {
    float playX;
    float playY;
    float playWidth;
    float playHeight;
    int mapWidth;
    int mapHeight;

    WindowContext(float playX, float playY, float playWidth, float playHeight, int mapWidth, int mapHeight);
    WindowContext() = default;
};

class Camera {
private:
    WindowContext windowContext;
public:
    static Camera &getInstance();
public:
    void setWindowContext(const WindowContext &newWindowContext);
    [[nodiscard]] std::pair<float,float> getViewPos(float worldX, float worldY);
    [[nodiscard]] std::pair<float,float> getSpriteScale(float textureWidth, float textureHeight);
private:
    explicit Camera() = default;
    virtual ~Camera() = default;
public:
    Camera(const Camera&) = delete;
    Camera& operator=(const Camera&) = delete;
};


#endif //PACMANSFML_CAMERA_H
