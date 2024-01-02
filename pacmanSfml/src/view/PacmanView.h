#ifndef PACMANSFML_PACMANVIEW_H
#define PACMANSFML_PACMANVIEW_H

#include "SpriteView.h"
#include <pacmanLogic/model/Pacman.h>
#include <memory>

class PacmanView: public SpriteView {
private:
    bool moved;
    sf::Texture texture;
    std::shared_ptr<Pacman> pacman;
public:
    PacmanView(const sf::Texture &texture, const std::shared_ptr<Pacman> &pacman);
public:
    void handleEvent(SubjectEvent event) override;
    void draw(sf::RenderWindow &window) override;
};


#endif //PACMANSFML_PACMANVIEW_H
