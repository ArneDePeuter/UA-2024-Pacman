#include "PathNodeView.h"
#include <utility>

PathNodeView::PathNodeView(std::shared_ptr<Camera> camera, std::shared_ptr<PathNode> pathNode)
: View(std::move(camera)), pathNode(std::move(pathNode)) {}

void PathNodeView::draw(sf::RenderTarget &target) {
    Pos pos = pathNode->getPos();
    std::pair<float,float> vPos = camera->getViewPos(pos.getX(), pos.getY());
    std::pair<float,float> vDims = camera->getViewCellDims();

    sf::Color color = sf::Color::Cyan;
    float left = vPos.first;
    float right = vPos.first + vDims.first;
    float top = vPos.second;
    float bottom =vPos.second + vDims.second;

    if (!pathNode->isWalkableByPacman()) {
        sf::RectangleShape rect(sf::Vector2f(vDims.first, vDims.second));
        rect.setPosition(left, top);
        rect.setFillColor(color);
        target.draw(rect);
    }

    if (pathNode->getNeighbour(Direction::up) == nullptr) {
        sf::Vertex baseLine[] = {
                sf::Vertex(sf::Vector2f(left, top), color),
                sf::Vertex(sf::Vector2f(right, top), color),
        };
        target.draw(baseLine, 2, sf::Lines);
    }
    if (pathNode->getNeighbour(Direction::left) == nullptr) {
        sf::Vertex baseLine[] = {
                sf::Vertex(sf::Vector2f(left, bottom), color),
                sf::Vertex(sf::Vector2f(left, top), color),
        };
        target.draw(baseLine, 2, sf::Lines);
    }
    if (pathNode->getNeighbour(Direction::down) == nullptr) {
        sf::Vertex baseLine[] = {
                sf::Vertex(sf::Vector2f(left, bottom), color),
                sf::Vertex(sf::Vector2f(right, bottom), color),
        };
        target.draw(baseLine, 2, sf::Lines);
    } else {
        float lineDistance = pathNode->getDist(*pathNode->getNeighbour(Direction::down)) - 1;
        sf::Vertex leftLine[] = {
                sf::Vertex(sf::Vector2f(left, bottom), color),
                sf::Vertex(sf::Vector2f(left, bottom + lineDistance * vDims.second), color),
        };
        target.draw(leftLine, 2, sf::Lines);
        sf::Vertex rightLine[] = {
                sf::Vertex(sf::Vector2f(right, bottom), color),
                sf::Vertex(sf::Vector2f(right, bottom + lineDistance * vDims.second), color),
        };
        target.draw(rightLine, 2, sf::Lines);
    }
    if (pathNode->getNeighbour(Direction::right) == nullptr) {
        sf::Vertex baseLine[] = {
                sf::Vertex(sf::Vector2f(right, bottom), color),
                sf::Vertex(sf::Vector2f(right, top), color),
        };
        target.draw(baseLine, 2, sf::Lines);
    } else {
        float lineDistance = pathNode->getDist(*pathNode->getNeighbour(Direction::right)) - 1;
        sf::Vertex topLine[] = {
                sf::Vertex(sf::Vector2f(right, top), color),
                sf::Vertex(sf::Vector2f(right + lineDistance * vDims.first, top), color),
        };
        target.draw(topLine, 2, sf::Lines);
        sf::Vertex bottomLine[] = {
                sf::Vertex(sf::Vector2f(right, bottom), color),
                sf::Vertex(sf::Vector2f(right + lineDistance * vDims.first, bottom), color),
        };
        target.draw(bottomLine, 2, sf::Lines);
    }
}

void PathNodeView::handleEvent(SubjectEvent event) {}