#include "PathNodeView.h"
#include <utility>

PathNodeView::PathNodeView(const std::shared_ptr<Camera> &camera, float worldX, float worldY, const std::map<Direction, std::pair<float, float>> &neighbours, bool walkAbleByPacman)
: ModelView(camera, worldX, worldY) {
    auto hasNeighbour = [](const std::map<Direction, std::pair<float, float>> &neighbours, Direction dir) {
        return neighbours.at(dir) != std::make_pair(0.f, 0.f);
    };

    int width = 1;
    int height = 1;
    if (hasNeighbour(neighbours, Direction::right)) {
        width = (int)neighbours.at(Direction::right).first;
    }
    if (hasNeighbour(neighbours, Direction::down)) {
        height = (int)neighbours.at(Direction::down).second;
    }

    sf::RenderTexture renderTexture;
    renderTexture.create(width, height);

    sf::Color color = sf::Color::Cyan;
    float left = 0;
    float right = 1;
    float top = 0;
    float bottom =1;

    if (!walkAbleByPacman) {
        sf::RectangleShape rect(sf::Vector2f(1, 1));
        rect.setPosition(left, top);
        rect.setFillColor(color);
        renderTexture.draw(rect);
    }

    if (!hasNeighbour(neighbours, Direction::up)) {
        sf::Vertex baseLine[] = {
                sf::Vertex(sf::Vector2f(left, top), color),
                sf::Vertex(sf::Vector2f(right, top), color),
        };
        renderTexture.draw(baseLine, 2, sf::Lines);
    }
    if (!hasNeighbour(neighbours, Direction::left)) {
        sf::Vertex baseLine[] = {
                sf::Vertex(sf::Vector2f(left, bottom), color),
                sf::Vertex(sf::Vector2f(left, top), color),
        };
        renderTexture.draw(baseLine, 2, sf::Lines);
    }
    if (!hasNeighbour(neighbours, Direction::down)) {
        sf::Vertex baseLine[] = {
                sf::Vertex(sf::Vector2f(left, bottom), color),
                sf::Vertex(sf::Vector2f(right, bottom), color),
        };
        renderTexture.draw(baseLine, 2, sf::Lines);
    } else {
        float lineDistance = neighbours.at(Direction::down).second - worldY - 1;
        sf::Vertex leftLine[] = {
                sf::Vertex(sf::Vector2f(left, bottom), color),
                sf::Vertex(sf::Vector2f(left, bottom + lineDistance), color),
        };
        renderTexture.draw(leftLine, 2, sf::Lines);
        sf::Vertex rightLine[] = {
                sf::Vertex(sf::Vector2f(right, bottom), color),
                sf::Vertex(sf::Vector2f(right, bottom + lineDistance), color),
        };
        renderTexture.draw(rightLine, 2, sf::Lines);
    }
    if (!hasNeighbour(neighbours, Direction::right)) {
        sf::Vertex baseLine[] = {
                sf::Vertex(sf::Vector2f(right, bottom), color),
                sf::Vertex(sf::Vector2f(right, top), color),
        };
        renderTexture.draw(baseLine, 2, sf::Lines);
    } else {
        float lineDistance = neighbours.at(Direction::right).first - worldX - 1;
        sf::Vertex topLine[] = {
                sf::Vertex(sf::Vector2f(right, top), color),
                sf::Vertex(sf::Vector2f(right + lineDistance, top), color),
        };
        renderTexture.draw(topLine, 2, sf::Lines);
        sf::Vertex bottomLine[] = {
                sf::Vertex(sf::Vector2f(right, bottom), color),
                sf::Vertex(sf::Vector2f(right + lineDistance, bottom), color),
        };
        renderTexture.draw(bottomLine, 2, sf::Lines);
    }

    texture = renderTexture.getTexture();
    this->camera->setTexture(sprite, texture, width, height);
    this->camera->setPosition(sprite, worldX, worldY);
}

void PathNodeView::draw(sf::RenderTarget &target) {
    target.draw(sprite);
}


