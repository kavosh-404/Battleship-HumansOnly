//
// Created by kavosh H on 5/24/26.
//

#include "Player.h"

namespace BattleShip {

    Player::Player(const std::string& name, int rows, int cols,
        const std::vector<Ship>& ships):name(name),
    placement_board(rows,cols),firing_board(rows,cols),
    ships(ships) {

    }

    const std::string &Player::get_name() const {
        return name;
    }

    std::vector<Ship> &Player::get_ships() {
        return ships;
    }

    Board &Player::get_firing_board() {
        return firing_board;
    }

    Board &Player::get_placement_board() {
        return placement_board;
    }
} // BattleShip