#include "Config.h"

Config &Config::getInstance() {
    static Config instance;
    return instance;
}

int Config::getScreenWidth() const {
    return screenWidth;
}

int Config::getScreenHeight() const {
    return screenHeight;
}

void Config::setScreenHeight(int screenHeight) {
    Config::screenHeight = screenHeight;
    Config::screenWidth = int((float(screenHeight)/1080.f) * 1920.f);
}

const std::string &Config::getAssetsFolder() const {
    return assetsFolder;
}

void Config::setAssetsFolder(const std::string &assetsFolder) {
    Config::assetsFolder = assetsFolder;
}
