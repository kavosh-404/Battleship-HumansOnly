//
// 1. Header guard or #pragma once
// 2. #include <vector>
// 3. namespace BattleShip
// 4. class Board
// 5. private:
// - int rows
// - int cols
// - std::vector<std::vector<char>> grid
// 6. public:
// - Board(int rows, int cols)
// - int get_rows() const
// - int get_cols() const
// - void print() const
//

#ifndef ECS36BBATTLESHIPHUMANSONLY_BOARD_H
#define ECS36BBATTLESHIPHUMANSONLY_BOARD_H

#include <vector>
#include "Ship.h"

namespace BattleShip {

    class Board {
    private:
        int rows;
        int cols;
        std::vector<std::vector<char>> grid;

    public:
        Board(int rows, int cols);
        int get_rows() const;
        int get_cols() const;
        void print() const;
        bool is_valid(int row,int col) const;
        char get_cell(int row, int col) const;
        void set_cell(int row, int col, char value);
        bool can_place_ship(const Ship& ship,int row,int col, char direction)const;
        void place_ship(const Ship& ship, int row, int col, char direction);

    };

} // BattleShip

#endif