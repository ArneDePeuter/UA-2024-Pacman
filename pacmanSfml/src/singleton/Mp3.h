#ifndef PACMANSFML_MP3_H
#define PACMANSFML_MP3_H

#include <SFML/Audio.hpp>

class Mp3 {
private:
    bool enabled;
    sf::Music music;
    sf::SoundBuffer victoryBuffer;
    sf::Sound victorySound;
    sf::SoundBuffer lossBuffer;
    sf::Sound lossSound;
private:
    explicit Mp3() = default;
    virtual ~Mp3() = default;
public:
    Mp3(const Mp3&) = delete;
    Mp3& operator=(const Mp3&) = delete;
public:
    static Mp3 &getInstance();
public:
    void enable();
    void disable();
    void setVolume(float volume);
    void load(const std::string &folder);
    void startMusic();
    void stopMusic();
    void playVictory();
    void playLoss();
};


#endif //PACMANSFML_MP3_H
