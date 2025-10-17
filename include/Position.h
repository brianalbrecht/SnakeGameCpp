#ifndef POSITION_H
#define POSITION_H

/**
 * Position struct - represents a 2D coordinate in the game
 * 
 * This is a simple data structure (struct) that holds x and y coordinates.
 * We use this throughout the game to track where things are on the board.
 */
struct Position {
    // Member variables - the actual x and y coordinates
    int x;
    int y;

    /**
     * Constructor - creates a new Position
     * 
     * The "= 0" syntax provides default values, so you can create a Position
     * in multiple ways:
     *   Position p1;           // x=0, y=0 (uses defaults)
     *   Position p2(5, 10);    // x=5, y=10
     *   Position p3(7);        // x=7, y=0 (uses default for y)
     * 
     * The ": x(x), y(y)" part is called an initializer list.
     * It initializes the member variables before the constructor body runs.
     */
    Position(int x = 0, int y = 0) : x(x), y(y) {}

    /**
     * Equality operator overload (==)
     * 
     * This allows us to compare two Position objects easily:
     *   if (pos1 == pos2) { ... }
     * 
     * const Position& means we pass by reference (efficient) but won't modify it
     * The trailing const means this function won't modify the current object
     */
    bool operator==(const Position& other) const {
        return x == other.x && y == other.y;
    }

    /**
     * Inequality operator overload (!=)
     * 
     * Instead of duplicating logic, we define != in terms of ==
     * The *this refers to the current object
     */
    bool operator!=(const Position& other) const {
        return !(*this == other);
    }
};

#endif // POSITION_H

