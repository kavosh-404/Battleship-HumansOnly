
#include "Board.h"
#include "Ship.h"
#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include "rapidcheck/gtest.h"


// Test name group: ShipTests
// Specific test name: NewShipStoresSymbolAndLength
// 1. Create a Ship with symbol 'H' and length 2.
// 2. Check that get_symbol() returns 'H'.
// 3. Check that get_length() returns 2.

TEST(ShipTests,NewShipStoresSymbolAndLength) {
    BattleShip::Ship ship('H', 2);

    EXPECT_EQ(ship.get_symbol(), 'H');
    EXPECT_EQ(ship.get_length(),2);

}
// Group: ShipTests
// Name: NewShipIsNotDestroyed
// 1. Create a Ship with length 2.
// 2. Check that isDestroyed() is false before any hits.
TEST(ShipTests, NewShipIsNotDestroyed) {
    BattleShip::Ship ship('H', 2);
    EXPECT_FALSE(ship.isDestroyed());

}

// Group: ShipTests
// Name: ShipDestroyedAfterEnoughHits
//
// 1. Create a Ship with length 2.
// 2. Hit it once.
// 3. Check it is not destroyed yet.
// 4. Hit it a second time.
// 5. Check it is destroyed now.

TEST(ShipTests, ShipDestroyedAfterHits) {
    BattleShip::Ship ship('H', 2);
    ship.hit();
    EXPECT_EQ(ship.isDestroyed(),0);
    ship.hit();
    EXPECT_EQ(ship.isDestroyed(), 1);
}


// 1. Create a Board with 3 rows and 4 columns.
// 2. Set cell (1, 2) to 'H'.
// 3. Expect get_cell(1, 2) to return 'H'.

TEST(BoardTests, SetCellChangesCellValue) {
    BattleShip::Board board(3,4);
    board.set_cell(1,2,'H');
    EXPECT_EQ(board.get_cell(1,2),'H');
}

// Create Board(3, 4)
// Check that (0, 0) is valid
// Check that (2, 3) is valid
TEST(BoardTests, ValidCoordinatesReturnTrue) {
    BattleShip::Board board(3,4);
    EXPECT_EQ(board.is_valid(0,0),1);
    EXPECT_EQ(board.is_valid(2,3),1);

}
// Create Board(3, 4)
// Check that (3, 0) is invalid
// Check that (0, 4) is invalid
// Check that (-1, 0) is invalid
// Check that (0, -1) is invalid
TEST(BoardTests, InvalidCoordinatesReturnFalse) {
    BattleShip::Board board(3,4);
    EXPECT_FALSE(board.is_valid(3,0));
    EXPECT_FALSE(board.is_valid(0,4));
    EXPECT_FALSE(board.is_valid(-1,0));
    EXPECT_FALSE(board.is_valid(0,-1));


}


TEST(BoardTests, CanPlaceHorizontalShipWhenEnoughSpace) {
    BattleShip::Board board(3, 4);
    BattleShip::Ship ship('H', 3);

    EXPECT_TRUE(board.can_place_ship(ship, 0, 1, 'H'));
}


TEST(BoardTests, CannotPlaceHorizontalShipOffBoard) {
    // create board
    BattleShip::Board board(3,4);

    // create ship
    BattleShip::Ship ship('H',3);
    // EXPECT_FALSE(board.can_place_ship(...))
    EXPECT_FALSE(board.can_place_ship(ship,0,2,'H'));
}

// A ship cannot overlap another ship.

TEST(BoardTests,CannotPlaceHorizontalShipOnOccupiedCell) {
    BattleShip::Board board(3,4);

    BattleShip::Ship ship('H',3);

    board.set_cell(0,2,'Y');

    EXPECT_FALSE(board.can_place_ship(ship,0,1,'H'));



}


// 1. Write a test for vertical placement.
// 2. Run it and see it fail.
// 3. Update can_place_ship() to support vertical.
// 4. Run the test again and see it pass.

TEST(BoardTests,CannotPlaceVerticalShipOffBoard) {
    BattleShip::Board board(3,4);
    BattleShip::Ship ship('V',3);

    EXPECT_FALSE(board.can_place_ship(ship,1,3,'V'));
}

TEST(BoardTests,CanPlaceVerticalShipWhenEnoughSpace) {
    BattleShip::Board board(3,4);
    BattleShip::Ship ship('A',2);

    EXPECT_TRUE(board.can_place_ship(ship,1,3,'V'));

}