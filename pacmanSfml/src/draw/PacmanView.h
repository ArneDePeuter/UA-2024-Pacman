#ifndef PACMANSFML_PACMANVIEW_H
#define PACMANSFML_PACMANVIEW_H

#include "View.h"
#include <pacmanLogic/model/Pacman.h>
#include <memory>

class PacmanView: public View {
private:
    bool moved;
    sf::Sprite sprite;
    std::shared_ptr<Pacman> pacman;
public:
    PacmanView(const std::shared_ptr<Camera> &camera, const sf::Texture &texture, const std::shared_ptr<Pacman> &pacman);
public:
    void handleEvent(SubjectEvent event) override;
    void draw(sf::RenderWindow &window) override;
};


#endif //PACMANSFML_PACMANVIEW_H
