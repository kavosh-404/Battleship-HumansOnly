//
// Created by kavosh H on 5/24/26.
//

#ifndef ECS36BBATTLESHIPHUMANSONLY_PLAYER_H
#define ECS36BBATTLESHIPHUMANSONLY_PLAYER_H

#include <string>
#include <vector>
#include "Board.h"
#include "Ship.h"

namespace BattleShip {

    class Player {
    private:
        std::string name;
        Board placement_board;
        Board firing_board;
        std::vector<Ship> ships;

    public:
        Player(const std::string& name, int rows, int cols, const std::vector<Ship>& ships);

        const std::string& get_name() const;
        Board& get_placement_board();
        Board& get_firing_board();
        std::vector<Ship>& get_ships();
    };

} // BattleShip

#endif // ECS36BBATTLESHIPHUMANSONLY_PLAYER_H