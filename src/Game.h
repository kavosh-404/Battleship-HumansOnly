//
// Created by mfbut on 5/3/2026.
//



#ifndef ECS36BBATTLESHIPHUMANSONLY_GAME_H
#define ECS36BBATTLESHIPHUMANSONLY_GAME_H

#include <string>
#include <vector>
#include "Ship.h"
#include <memory>
#include "Player.h"

namespace BattleShip {

        class Game {
        private:
                int rows;
                int cols;
                std::vector<Ship> ships;
                std::unique_ptr<Player> player1;
                std::unique_ptr<Player> player2;
                void setup_player_ships(Player& player);
                void take_turn(Player& attacker, Player& defender);
                bool has_lost(Player& player);

        public:
                Game(const std::string& config_path);
                int get_rows() const;
                int get_cols() const;
                const std::vector<Ship>& get_ships() const;
                void setup_players();
                void play();
        };

} // BattleShip

#endif // ECS36BBATTLESHIPHUMANSONLY_GAME_H
