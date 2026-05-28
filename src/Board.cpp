//
// Created by kavosh H on 5/20/26.
//
#include "Board.h"
#include <iostream>


namespace BattleShip {
    // 1. store the parameter rows into the private rows variable
    // 2. store the parameter cols into the private cols variable
    // 3. create a grid with rows rows
    // 4. make each row contain cols characters
    // 5. fill every cell with '*'
    Board::Board(int rows,int cols) {
        this->rows = rows;
        this->cols = cols;

        for (int i = 0; i < rows; i++) {
            std::vector<char> row;

            for (int j = 0; j < cols; j++) {
                row.push_back('*');
            }

            grid.push_back(row);
        }
    }

    // Return type: void
    // Class name: Board::
    // Function name: print
    // const: yes
    //
    // outer loop: i from 0 to rows - 1
    // inner loop: j from 0 to cols - 1
    // print grid[i][j]
    // after inner loop, print newline

    int Board::get_rows() const
    {
        return rows;
    }

    int Board::get_cols() const {
        return cols;
    }

    void Board::print() const {
        for (int i=0;i<rows;i++) {
            for (int j=0;j<cols;j++) {
                std::cout<<grid[i][j]<<" ";
            }
            std::cout<<std::endl;
        }
    }

    bool Board::is_valid(int row, int col) const {
        if (row< rows && col<cols
            && row>=0 && col>=0) {
            return true;
            }
        else {
            return false;
        }

    }

    char Board::get_cell(int row, int col) const {
        return grid[row][col];
    }

    void Board::set_cell(int row, int col, char value) {
        grid[row][col] = value;
    }

    bool Board::can_place_ship(const Ship& ship, int row, int col, char direction) const {
        int length = ship.get_length();

        if (direction != 'H' && direction != 'V') {
            return false;
        }

        for (int i = 0; i < length; i++) {
            int check_row;
            int check_col;

            if (direction == 'H') {
                check_row = row;
                check_col = col + i;
            }
            else if (direction == 'V') {
                check_row = row + i;
                check_col = col;
            }

            if (!is_valid(check_row, check_col)) {
                return false;
            }

            if (get_cell(check_row, check_col) != '*') {
                return false;
            }
        }

        return true;
    }
    // 1. If can_place_ship(...) is false, do nothing.
    // 2. Get the ship length.
    // 3. Get the ship symbol.
    // 4. Loop through every ship segment.
    // 5. Compute the correct row and column.
    // 6. Set that cell to the ship symbol.

    void Board::place_ship(const Ship& ship, int row, int col, char direction) {
        if (Board::can_place_ship(ship,row,col,direction)!=true) {
            return;
        }

        int length = ship.get_length();
        char symbol = ship.get_symbol();

        for (int i = 0; i<length; i++) {
            int check_row;
            int check_col;
            if (direction=='H') {
                check_row = row;
                check_col = col+i;

            }
            if (direction=='V') {
                check_row = row+i;
                check_col = col;
            }

        set_cell(check_row,check_col,symbol);
        }
    }
}


 // Battleship