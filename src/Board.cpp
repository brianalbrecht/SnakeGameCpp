/**
 * Board.cpp - Implementation of the Board class
 * 
 * This file contains the implementation of the Board class methods.
 * It's simple because Board is just a data container with one utility function.
 */

#include "Board.h"

/**
 * Constructor implementation
 * 
 * The initializer list (: width_(width), height_(height)) is the preferred
 * way to initialize member variables. It's more efficient than assigning
 * values in the constructor body because it initializes variables directly
 * rather than first default-constructing them and then assigning.
 * 
 * The empty body {} is fine - all the work happens in the initializer list.
 */
Board::Board(int width, int height) 
    : width_(width), height_(height) {
}

/**
 * Check if a position is within the board boundaries
 * 
 * Valid positions are:
 * - x: 0 to width-1 (inclusive)
 * - y: 0 to height-1 (inclusive)
 * 
 * Uses short-circuit evaluation: if x < 0, the rest of the conditions
 * aren't even checked (efficient!).
 * 
 * The && operator returns true only if ALL conditions are true.
 */
bool Board::isInBounds(int x, int y) const {
    return x >= 0 && x < width_ && y >= 0 && y < height_;
}

