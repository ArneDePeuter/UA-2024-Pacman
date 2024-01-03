#ifndef PACMANSFML_GHOSTVIEW_H
#define PACMANSFML_GHOSTVIEW_H

#include "View.h"
#include <pacmanLogic/model/Ghost.h>

class GhostView: public View {
public:
    bool moved;
    sf::Sprite sprite;
    std::shared_ptr<Ghost> ghost;
public:
    GhostView(std::shared_ptr<Camera> camera, const sf::Texture &texture, std::shared_ptr<Ghost> ghost);
public:
    void handleEvent(SubjectEvent event) override;
    void draw(sf::RenderWindow &window) override;
};

#endif //PACMANSFML_GHOSTVIEW_H
