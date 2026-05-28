//
// 1. Header guard
// 2. namespace BattleShip
// 3. class Ship
// 4. private variables:
//    - symbol
//    - length
//    - hits
// 5. public function declarations:
//    - constructor
//    - get symbol
//    - get length
//    - hit
//    - isDestroyed
//

#ifndef ECS36BBATTLESHIPHUMANSONLY_SHIP_H
#define ECS36BBATTLESHIPHUMANSONLY_SHIP_H

namespace BattleShip {

    class Ship {
    private:
        char symbol;
        int length;
        int hits;

    public:
        Ship(char symbol, int length);
        [[nodiscard]] char get_symbol() const;
        [[nodiscard]] int get_length() const;
        void hit();
        [[nodiscard]] bool isDestroyed() const;
    };

} // BattleShip

#endif // ECS36BBATTLESHIPHUMANSONLY_SHIP_H
