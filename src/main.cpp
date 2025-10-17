#include "Game.h"
#include <iostream>

int main() {
    try {
        Game game(40, 20);
        game.run();
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}

