#ifndef FOOD_H
#define FOOD_H

#include <vector>
#include "Position.h"

class Food {
public:
    Food();
    
    void spawn(int boardWidth, int boardHeight, const std::vector<Position>& snakeBody);
    const Position& getPosition() const { return position_; }
    bool isEaten(const Position& snakeHead) const;

private:
    Position position_;
};

#endif // FOOD_H

