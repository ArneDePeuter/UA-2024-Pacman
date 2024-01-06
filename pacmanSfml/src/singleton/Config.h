#ifndef PACMANSFML_CONFIG_H
#define PACMANSFML_CONFIG_H

#include <string>

class Config {
private:
    int screenWidth;
    int screenHeight;
    std::string assetsFolder;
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
    [[nodiscard]] const std::string &getAssetsFolder() const;
public:
    void setScreenHeight(int screenHeight);
    void setAssetsFolder(const std::string &assetsFolder);
};


#endif //PACMANSFML_CONFIG_H
