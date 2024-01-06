#ifndef PACMANSFML_PATHNODEVIEW_H
#define PACMANSFML_PATHNODEVIEW_H

#include "ModelView.h"
#include <pacmanLogic/model/PathNode.h>

class PathNodeView: public ModelView {
public:
    std::map<Direction, std::pair<float, float>> neighbours;
    bool walkAbleByPacman;
public:
    PathNodeView(const std::shared_ptr<Camera> &camera, float worldX, float worldY, const std::map<Direction, std::pair<float, float>> &neighbours, bool walkAbleByPacman);
public:
    void draw(sf::RenderTarget &target) override;
};


#endif //PACMANSFML_PATHNODEVIEW_H
