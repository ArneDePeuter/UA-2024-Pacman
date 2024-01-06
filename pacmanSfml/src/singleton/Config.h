#ifndef PACMANSFML_CONFIG_H
#define PACMANSFML_CONFIG_H

#include <string>

class Config {
private:
    int screenWidth;
    int screenHeight;
private:
    explicit Config() = default;
    virtual ~Config() = default;
public:
    Config(const Config&) = delete;
    Config& operator=(const Config&) = delete;
public:
    static Config &getInstance();
public:
    [[nodiscard]] int getScreenWidth() const;
    [[nodiscard]] int getScreenHeight() const;
public:
    void setScreenHeight(int screenHeight);
};


#endif //PACMANSFML_CONFIG_H
