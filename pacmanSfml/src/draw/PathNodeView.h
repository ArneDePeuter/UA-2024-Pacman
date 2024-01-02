#ifndef PACMANSFML_PATHNODEVIEW_H
#define PACMANSFML_PATHNODEVIEW_H

#include "View.h"
#include <pacmanLogic/model/PathNode.h>

class PathNodeView: public View {
private:
    std::shared_ptr<PathNode> pathNode;
public:
    PathNodeView(const std::shared_ptr<Camera> &camera, const std::shared_ptr<PathNode> &pathNode);
public:
    void handleEvent(SubjectEvent event) override;
    void draw(sf::RenderWindow &window) override;
};


#endif //PACMANSFML_PATHNODEVIEW_H
