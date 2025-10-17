#include "Board.h"

Board::Board(int width, int height) 
    : width_(width), height_(height) {
}

bool Board::isInBounds(int x, int y) const {
    return x >= 0 && x < width_ && y >= 0 && y < height_;
}

