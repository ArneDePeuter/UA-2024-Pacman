#include "Mp3.h"
#include "../exc/SFMLOpenError.h"

Mp3 &Mp3::getInstance() {
    static Mp3 instance;
    return instance;
}

void Mp3::enable() {
    enabled = true;
}

void Mp3::disable() {
    enabled = false;
}

void Mp3::load(const std::string &folder) {
    if (!music.openFromFile(folder + "/music.mp3")) {
        throw SFMLOpenError(folder + "/music.mp3");
    }

    if (!victoryBuffer.loadFromFile(folder + "/victory.wav")) {
        throw SFMLOpenError(folder + "/victory.wav");
    }
    victorySound.setBuffer(victoryBuffer);

    if (!lossBuffer.loadFromFile(folder + "/loss.wav")) {
        throw SFMLOpenError(folder + "/loss.wav");
    }
    lossSound.setBuffer(lossBuffer);
}

void Mp3::startMusic() {
    if (!enabled) return;

    music.play();
    music.setLoop(true);
}

void Mp3::stopMusic() {
    music.stop();
}

void Mp3::playVictory() {
    if (!enabled) return;

    victorySound.play();
}

void Mp3::playLoss() {
    if (!enabled) return;

    lossSound.play();
}

void Mp3::setVolume(float volume) {
    music.setVolume(volume/2);
    lossSound.setVolume(volume);
    victorySound.setVolume(volume);
}
