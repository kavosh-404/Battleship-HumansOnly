#include <iostream>
#include "Game.h"

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cout << "Usage: " << argv[0] << " <config_file>" << std::endl;
        return 1;
    }

    BattleShip::Game game(argv[1]);
    game.play();

    return 0;
}