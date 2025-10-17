#ifndef FOOD_H
#define FOOD_H

#include <vector>
#include "Position.h"

/**
 * Food class - represents food items in the game
 * 
 * Responsibilities:
 * - Storing the current food position
 * - Spawning food at random locations
 * - Checking if food has been eaten by the snake
 */
class Food {
public:
    /**
     * Constructor - creates a food object
     * 
     * The food starts at position (0,0) but will be moved to a random
     * location when spawn() is called.
     */
    Food();
    
    /**
     * Spawn food at a random location
     * 
     * The food must not spawn on any part of the snake's body, so we
     * need to pass in the snake's body to check for collisions.
     * 
     * @param boardWidth  The width of the game board
     * @param boardHeight The height of the game board
     * @param snakeBody   The snake's body (to avoid spawning on it)
     * 
     * This demonstrates good design: Food knows about Position and the
     * concept of a snake body, but doesn't need to know about the Snake class.
     */
    void spawn(int boardWidth, int boardHeight, const std::vector<Position>& snakeBody);
    
    /**
     * Get the current food position
     * 
     * @return A read-only reference to the food's position
     */
    const Position& getPosition() const { return position_; }
    
    /**
     * Check if the food has been eaten
     * 
     * Food is eaten when the snake's head occupies the same position.
     * 
     * @param snakeHead The position of the snake's head
     * @return true if the food is at the same position as the snake head
     */
    bool isEaten(const Position& snakeHead) const;

private:
    /**
     * Current position of the food
     */
    Position position_;
};

#endif // FOOD_H

