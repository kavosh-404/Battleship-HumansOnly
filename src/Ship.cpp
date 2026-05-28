//
// 1. constructor
// 2. get_symbol
// 3. get_length
// 4. hit
// 5. isDestroyed
// //

#include "Ship.h"

namespace BattleShip {
    Ship::Ship(char symbol, int length) {
        // store the parameter symbol into the private variable symbol
        // store the parameter length into the private variable length
        // set hits to 0

        this->symbol = symbol;
        this->length = length;
        this->hits = 0;
    }

    char Ship::get_symbol() const {
        return symbol;
    }

    int Ship::get_length() const {
        return length;
    }

    // Return type: void
    // Class name: Ship::
    // Function name: hit
    // const? No, because it changes the object
    // What should it do? Increase hits by 1
    void Ship::hit() {
        hits++;
    }

    // Return type: bool
    // Class name: Ship::
    // Function name: isDestroyed
    // const? Yes, because it only checks
    // What should it return? true if hits >= length

    bool Ship::isDestroyed() const {
        if (hits>=length) {
            return true;
        }
        else {
            return false;
        }
    }
} // BattleShip