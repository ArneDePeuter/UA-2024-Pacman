#include <iostream>

// Everything UI related
namespace View {
    class UI {
    public:
        void prompt(std::string s) {
            std::cout << s << std::endl;
        }
        void prompt(int i) {
            std::cout << i << std::endl;
        }
        int getInput() {
            int x;
            std::cin >> x;
            return x;
        }
    };
}

// Everything that is storage related
namespace Model {
    class Storage {

    };
}

// Everything that is logic related
namespace Controller {

}

int main() {
    std::cout << "Hello, World!" << std::endl;
    return 0;
}
