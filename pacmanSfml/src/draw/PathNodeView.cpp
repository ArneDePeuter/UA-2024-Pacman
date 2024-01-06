#include "PathNodeView.h"
#include <utility>

PathNodeView::PathNodeView(const std::shared_ptr<Camera> &camera, float worldX, float worldY, const std::map<Direction, std::pair<float, float>> &neighbours, bool walkAbleByPacman)
: ModelView(camera, worldX, worldY), neighbours(neighbours), walkAbleByPacman(walkAbleByPacman) {}

void PathNodeView::draw(sf::RenderTarget &target) {
    auto hasNeighbour = [this](Direction dir) {
        return neighbours.at(dir) != std::make_pair(0.f, 0.f);
    };

    std::pair<float,float> vDims = camera->getViewCellDims();

    sf::Color color = sf::Color::Black;
    float left = camera->translateX(worldX);
    float right = left + vDims.first;
    float top = camera->translateY(worldY);
    float bottom = top + vDims.second;

    if (!walkAbleByPacman) {
        sf::RectangleShape rect(sf::Vector2f(vDims.first, vDims.second));
        rect.setPosition(left, top);
        rect.setFillColor(color);
        target.draw(rect);
    }

    if (!hasNeighbour(Direction::up)) {
        sf::Vertex baseLine[] = {
                sf::Vertex(sf::Vector2f(left, top), color),
                sf::Vertex(sf::Vector2f(right, top), color),
        };
        target.draw(baseLine, 2, sf::Lines);
    }
    if (!hasNeighbour(Direction::left)) {
        sf::Vertex baseLine[] = {
                sf::Vertex(sf::Vector2f(left, bottom), color),
                sf::Vertex(sf::Vector2f(left, top), color),
        };
        target.draw(baseLine, 2, sf::Lines);
    }
    if (!hasNeighbour(Direction::down)) {
        sf::Vertex baseLine[] = {
                sf::Vertex(sf::Vector2f(left, bottom), color),
                sf::Vertex(sf::Vector2f(right, bottom), color),
        };
        target.draw(baseLine, 2, sf::Lines);
    } else {
        float lineDistance = neighbours.at(Direction::down).second - worldY - 1;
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
    if (!hasNeighbour(Direction::right)) {
        sf::Vertex baseLine[] = {
                sf::Vertex(sf::Vector2f(right, bottom), color),
                sf::Vertex(sf::Vector2f(right, top), color),
        };
        target.draw(baseLine, 2, sf::Lines);
    } else {
        float lineDistance = neighbours.at(Direction::right).first - worldX - 1;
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


