#ifndef SNAKE_H
#define SNAKE_H

#include <vector>
#include "Position.h"
#include "Direction.h"

class Snake {
public:
    Snake(const Position& startPosition);
    
    void move();
    void grow();
    void setDirection(Direction newDirection);
    
    const std::vector<Position>& getBody() const { return body_; }
    const Position& getHead() const { return body_.front(); }
    Direction getDirection() const { return direction_; }
    
    bool checkSelfCollision() const;

private:
    std::vector<Position> body_;
    Direction direction_;
    bool shouldGrow_;
    
    bool isOppositeDirection(Direction newDir) const;
};

#endif // SNAKE_H

