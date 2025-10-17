#ifndef SNAKE_H
#define SNAKE_H

#include <vector>         // For std::vector - dynamic array
#include "Position.h"     // For Position struct
#include "Direction.h"    // For Direction enum

/**
 * Snake class - represents the snake in the game
 * 
 * The snake is made up of multiple segments (its body). We store these
 * as a vector of Position objects. The first element is the head.
 * 
 * Key responsibilities:
 * - Managing the snake's body (all segments)
 * - Moving the snake in the current direction
 * - Growing when food is eaten
 * - Detecting self-collision
 */
class Snake {
public:
    /**
     * Constructor - creates a new snake at the starting position
     * 
     * @param startPosition Where the snake's head begins (passed by const reference)
     * 
     * Passing by const reference (const Position&) is efficient because:
     * - We don't copy the Position object (reference)
     * - We guarantee we won't modify it (const)
     */
    Snake(const Position& startPosition);
    
    /**
     * Move the snake one step in its current direction
     * 
     * This is called every game frame. It adds a new head position
     * and removes the tail (unless the snake is growing).
     */
    void move();
    
    /**
     * Mark the snake to grow on the next move
     * 
     * Called when the snake eats food. The next time move() is called,
     * the tail won't be removed, making the snake one segment longer.
     */
    void grow();
    
    /**
     * Change the snake's direction
     * 
     * @param newDirection The direction to change to
     * 
     * This method prevents the snake from going backwards (e.g., if moving
     * right, you can't suddenly move left, as that would cause instant collision).
     */
    void setDirection(Direction newDirection);
    
    /**
     * Get the entire snake body
     * 
     * Returns a const reference to the vector, which means:
     * - Efficient (no copying the entire vector)
     * - Safe (caller can't modify the snake's body)
     * 
     * @return A read-only reference to the vector of body positions
     */
    const std::vector<Position>& getBody() const { return body_; }
    
    /**
     * Get the snake's head position
     * 
     * The head is always the first element in the body vector.
     * front() is a vector method that returns the first element.
     * 
     * @return A read-only reference to the head position
     */
    const Position& getHead() const { return body_.front(); }
    
    /**
     * Get the current direction
     * 
     * @return The direction the snake is currently moving
     */
    Direction getDirection() const { return direction_; }
    
    /**
     * Check if the snake has collided with itself
     * 
     * This happens when the head position matches any body segment position.
     * 
     * @return true if the snake hit itself, false otherwise
     */
    bool checkSelfCollision() const;

private:
    /**
     * The snake's body - a vector of Position objects
     * 
     * std::vector is a dynamic array that can grow/shrink.
     * Index 0 is the head, and the last index is the tail.
     */
    std::vector<Position> body_;
    
    /**
     * Current movement direction
     */
    Direction direction_;
    
    /**
     * Flag indicating if the snake should grow on the next move
     * 
     * This is set to true when grow() is called, then reset to false
     * after the next move() completes.
     */
    bool shouldGrow_;
    
    /**
     * Helper function to check if a direction is opposite to the current one
     * 
     * Private helper functions are good practice - they keep the public
     * interface clean while organizing internal logic.
     * 
     * @param newDir The direction to check
     * @return true if newDir is 180 degrees from current direction
     */
    bool isOppositeDirection(Direction newDir) const;
};

#endif // SNAKE_H

