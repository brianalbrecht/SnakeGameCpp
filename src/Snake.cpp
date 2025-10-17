#include "Snake.h"

Snake::Snake(const Position& startPosition) 
    : direction_(Direction::RIGHT), shouldGrow_(false) {
    body_.push_back(startPosition);
    body_.push_back(Position(startPosition.x - 1, startPosition.y));
    body_.push_back(Position(startPosition.x - 2, startPosition.y));
}

void Snake::move() {
    Position newHead = body_.front();
    
    switch (direction_) {
        case Direction::UP:
            newHead.y--;
            break;
        case Direction::DOWN:
            newHead.y++;
            break;
        case Direction::LEFT:
            newHead.x--;
            break;
        case Direction::RIGHT:
            newHead.x++;
            break;
        case Direction::NONE:
            break;
    }
    
    body_.insert(body_.begin(), newHead);
    
    if (!shouldGrow_) {
        body_.pop_back();
    } else {
        shouldGrow_ = false;
    }
}

void Snake::grow() {
    shouldGrow_ = true;
}

void Snake::setDirection(Direction newDirection) {
    if (newDirection != Direction::NONE && !isOppositeDirection(newDirection)) {
        direction_ = newDirection;
    }
}

bool Snake::checkSelfCollision() const {
    const Position& head = body_.front();
    for (size_t i = 1; i < body_.size(); ++i) {
        if (head == body_[i]) {
            return true;
        }
    }
    return false;
}

bool Snake::isOppositeDirection(Direction newDir) const {
    return (direction_ == Direction::UP && newDir == Direction::DOWN) ||
           (direction_ == Direction::DOWN && newDir == Direction::UP) ||
           (direction_ == Direction::LEFT && newDir == Direction::RIGHT) ||
           (direction_ == Direction::RIGHT && newDir == Direction::LEFT);
}

