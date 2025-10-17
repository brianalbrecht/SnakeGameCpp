#include "Food.h"
#include <random>
#include <algorithm>

Food::Food() : position_(0, 0) {
}

void Food::spawn(int boardWidth, int boardHeight, const std::vector<Position>& snakeBody) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> disX(0, boardWidth - 1);
    std::uniform_int_distribution<> disY(0, boardHeight - 1);
    
    bool validPosition = false;
    while (!validPosition) {
        position_ = Position(disX(gen), disY(gen));
        
        validPosition = std::none_of(snakeBody.begin(), snakeBody.end(),
            [this](const Position& segment) {
                return segment == position_;
            });
    }
}

bool Food::isEaten(const Position& snakeHead) const {
    return position_ == snakeHead;
}

