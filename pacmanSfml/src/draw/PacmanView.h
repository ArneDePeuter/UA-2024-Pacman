#ifndef PACMANSFML_PACMANVIEW_H
#define PACMANSFML_PACMANVIEW_H

#include "View.h"
#include <pacmanLogic/model/Pacman.h>
#include <memory>
#include "Animator.h"

class PacmanView: public View {
public:
    enum AnimationName {
        up,
        down,
        left,
        right,
        none
    };
private:
    bool updatePosition;
    bool updateAnimation;
    sf::Sprite sprite;
    Animator animator;
    std::shared_ptr<Pacman> pacman;
public:
    PacmanView(std::shared_ptr<Camera> camera, Animator animator, std::shared_ptr<Pacman> pacman);
public:
    void update(float deltaTimeSeconds);
    void handleEvent(SubjectEvent event) override;
    void draw(sf::RenderTarget &target) override;
};

#endif //PACMANSFML_PACMANVIEW_H
