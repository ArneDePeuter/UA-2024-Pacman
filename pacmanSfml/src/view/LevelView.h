#ifndef PACMANSFML_LEVELVIEW_H
#define PACMANSFML_LEVELVIEW_H

#include "PacmanView.h"
#include <pacmanLogic/Level.h>

class LevelView: public View {
private:
    std::shared_ptr<PacmanView> pacmanView;
public:
    LevelView() = default;
public:
    void draw(sf::RenderWindow &window) override;
public:
    void setPacmanView(const std::shared_ptr<PacmanView> &newPacmanView);
};


#endif //PACMANSFML_LEVELVIEW_H
