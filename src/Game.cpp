//
// Created by mfbut on 5/3/2026.
//

#include "Game.h"
#include <fstream>
#include <iostream>
namespace BattleShip {

    Game::Game(const std::string& config_path) {
        std::ifstream config_file(config_path);

        config_file >> rows;
        config_file >> cols;

        int number_of_ships;
        config_file >> number_of_ships;

        for (int i = 0; i < number_of_ships; i++) {
            char symbol;
            int length;

            config_file >> symbol;
            config_file >> length;

            ships.push_back(Ship(symbol, length));
        }
        setup_players();
    } // constructor ends here

    int Game::get_rows() const {
        return rows;
    }

    int Game::get_cols() const {
        return cols;
    }

    const std::vector<Ship>& Game::get_ships() const {
        return ships;
    }

    void Game::setup_players() {
        std::string name1;
        std::string name2;

        std::cout << "Player 1, enter your name: ";
        std::cin >> name1;

        std::cout << "Player 2, enter your name: ";
        std::cin >> name2;

        player1 = std::make_unique<Player>(name1, rows, cols, ships);
        player2 = std::make_unique<Player>(name2, rows, cols, ships);

        setup_player_ships(*player1);
        setup_player_ships(*player2);
    }

    void Game::setup_player_ships(Player& player) {
        for (Ship& ship : player.get_ships()) {
            bool placed = false;

            while (!placed) {
                player.get_placement_board().print();

                std::cout << player.get_name() << ", place ship " << ship.get_symbol() << std::endl;

                char direction;

                // print prompt asking H/V
                std::cout<<"Enter H for Horizontal direction or V for vertical.";

                // read direction
                std::cin>> direction;
                int row;
                int col;

                std::cout << "Enter the row and column: ";
                std::cin >> row >> col;
                if (player.get_placement_board().can_place_ship(ship,row,col,direction)) {
                    player.get_placement_board().place_ship(ship,row,col,direction);
                    placed = true;
                }else {
                    std::cout<<"Invalid placement.Try again!"<<std::endl;
                }


            }


        }
    }


    void Game::take_turn(Player& attacker, Player& defender) {
        bool valid_move = false;
        int row;
        int col;

        while (!valid_move) {

            std::cout<<attacker.get_name()<<", enter row and column to fire at: ";
            std::cin>>row>>col;
            if (!attacker.get_firing_board().is_valid(row,col)) {
                std::cout<<" Invalid move, try again!"<<std::endl;
            }
            else if (attacker.get_firing_board().get_cell(row,col)!='*') {
                std::cout<<" Already fired there! "<<std::endl;
            }
            else {valid_move=true;}
        }

        char target = defender.get_placement_board().get_cell(row,col);

        if (target == '*') {
            defender.get_placement_board().set_cell(row,col,'O');
            attacker.get_firing_board().set_cell(row,col,'O');

            std::cout<< attacker.get_name()<< " Missed the shot!"<<std::endl;

        }

        else {
            defender.get_placement_board().set_cell(row, col, 'X');
            attacker.get_firing_board().set_cell(row, col, 'X');

            std::cout << attacker.get_name() << " hit "
                      << defender.get_name() << "'s ship!" << std::endl;

            for (Ship& ship : defender.get_ships()) {
                if (ship.get_symbol() == target) {
                    ship.hit();

                    if (ship.isDestroyed()) {
                        std::cout << defender.get_name() << "'s ship "
                                  << ship.get_symbol()
                                  << " was destroyed!" << std::endl;
                    }

                    break;
                }
            }
        }









    }

    bool Game::has_lost(Player& player) {
        for (Ship& ship : player.get_ships()) {
            if (!ship.isDestroyed()) {
                return false;
            }
        }

        return true;
    }

    void Game::play() {
        while (true){
            take_turn(*player1, *player2);

            if (has_lost(*player2)) {
                std::cout<<player1->get_name()<<" Wins!"<<std::endl;
                return;

            }

            take_turn(*player2, *player1);

            if (has_lost(*player1)) {
                std::cout<<player2->get_name()<<" Wins!"<<std::endl;
                return;
            }
        }
    }

} // BattleShip