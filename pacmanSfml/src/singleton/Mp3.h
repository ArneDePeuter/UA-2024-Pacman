#ifndef PACMANSFML_MP3_H
#define PACMANSFML_MP3_H

#include <SFML/Audio.hpp>

class Mp3 {
private:
    bool enabled;
    sf::SoundBuffer buffer;
    sf::Music music;
    sf::Sound eatSound;
    sf::Sound gameOverSound;
    sf::Sound gameWonSound;
public:

};


#endif //PACMANSFML_MP3_H
