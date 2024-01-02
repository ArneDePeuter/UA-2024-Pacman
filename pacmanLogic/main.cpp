#include "./include/pacmanLogic/factory/LevelFactory.h"
#include <string>

class VF: public ViewFactory {
public:
    VF() = default;
public:
    void createPacmanView(const std::shared_ptr<Pacman> &pacman) override {};
    void createBlinkyView(const std::shared_ptr<Blinky> &blinky) override {};
    void createDotView(const std::shared_ptr<Dot> &dot) override {};
    void createPowerDotView(const std::shared_ptr<PowerDot> &powerDot) override {};
    void createPathNodeView(const std::shared_ptr<PathNode> &pathNode) override {};
};

int main() {
    VF vf;
    Level l = LevelFactory::fromJson("./test.json", &vf);
    l.tick(1000);
    return 0;
}