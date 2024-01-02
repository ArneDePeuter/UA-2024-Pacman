#include "PathNodeView.h"

PathNodeView::PathNodeView(const std::shared_ptr<Camera> &camera, const std::shared_ptr<PathNode> &pathNode)
: View(camera), pathNode(pathNode) {}

void PathNodeView::draw(sf::RenderWindow &window) {
    Pos pos = pathNode->getPos();
    std::pair<float,float> vPos = camera->getViewPos(pos.getX(), pos.getY());
    std::pair<float,float> vDims = camera->getViewCellDims();

    float left = vPos.first;
    float right = vPos.first + vDims.first;
    float top = vPos.second;
    float bottom =vPos.second + vDims.second;

    sf::Vertex leftLine[] = {
            sf::Vertex(sf::Vector2f(left, top), sf::Color::Cyan),
            sf::Vertex(sf::Vector2f(left, bottom), sf::Color::Cyan),
    };
    window.draw(leftLine, 2, sf::Lines);

    sf::Vertex rightLine[] = {
            sf::Vertex(sf::Vector2f(right, top), sf::Color::Red),
            sf::Vertex(sf::Vector2f(right, bottom), sf::Color::Red),
    };
    window.draw(rightLine, 2, sf::Lines);
}

void PathNodeView::handleEvent(SubjectEvent event) {}