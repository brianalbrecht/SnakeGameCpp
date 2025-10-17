/**
 * Snake.cpp - Implementation of the Snake class
 * 
 * This file contains the core snake movement logic and collision detection.
 * It demonstrates vector manipulation and the classic snake movement algorithm.
 */

#include "Snake.h"

/**
 * Constructor - creates a snake starting at the given position
 * 
 * The snake starts with 3 segments, moving right:
 * - Head at startPosition
 * - Body segment 1 to the left of the head
 * - Body segment 2 to the left of segment 1
 * 
 * Example: If startPosition is (10, 10), the snake looks like:
 *   (8,10) (9,10) (10,10)  -->  moving right
 *   tail   body   head
 * 
 * We initialize:
 * - direction_ to RIGHT (snake starts moving right)
 * - shouldGrow_ to false (snake doesn't grow until it eats)
 */
Snake::Snake(const Position& startPosition) 
    : direction_(Direction::RIGHT), shouldGrow_(false) {
    // Add head first (index 0)
    body_.push_back(startPosition);
    // Add two more segments to the left
    body_.push_back(Position(startPosition.x - 1, startPosition.y));
    body_.push_back(Position(startPosition.x - 2, startPosition.y));
}

/**
 * Move the snake one step in its current direction
 * 
 * The classic snake movement algorithm:
 * 1. Calculate where the new head should be (based on current direction)
 * 2. Add the new head to the front of the body
 * 3. If not growing, remove the tail
 * 
 * This creates the illusion of movement - we add a segment at the front
 * and remove one from the back. When growing, we skip removing the tail,
 * making the snake one segment longer.
 */
void Snake::move() {
    // Start with a copy of the current head position
    Position newHead = body_.front();  // front() returns the first element
    
    /**
     * Switch statement - like multiple if/else but cleaner
     * 
     * It checks the value of direction_ and executes the matching case.
     * Each case must end with 'break' to prevent fall-through.
     * 
     * We modify newHead based on direction:
     * - UP: decrease y (y gets smaller going up)
     * - DOWN: increase y (y gets larger going down)
     * - LEFT: decrease x (x gets smaller going left)
     * - RIGHT: increase x (x gets larger going right)
     */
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
            // Don't move if direction is NONE
            break;
    }
    
    /**
     * Add the new head to the front of the body
     * 
     * body_.insert(body_.begin(), newHead) inserts newHead at position 0,
     * shifting all other elements one position to the right.
     * 
     * This is the key to snake movement!
     */
    body_.insert(body_.begin(), newHead);
    
    /**
     * Remove the tail (last segment) unless the snake should grow
     * 
     * If shouldGrow_ is false:
     * - Remove the last segment (tail) with pop_back()
     * - This maintains constant length (added head, removed tail)
     * 
     * If shouldGrow_ is true:
     * - Don't remove the tail, so the snake gets one segment longer
     * - Reset shouldGrow_ to false (only grow for one move)
     */
    if (!shouldGrow_) {
        body_.pop_back();  // Remove the last element
    } else {
        shouldGrow_ = false;  // Reset the flag after growing
    }
}

/**
 * Mark the snake to grow on the next move
 * 
 * Called when the snake eats food. The actual growth happens in move()
 * when it skips removing the tail.
 * 
 * We use a flag instead of growing immediately because growth should
 * happen on the next move, not right away.
 */
void Snake::grow() {
    shouldGrow_ = true;
}

/**
 * Set the snake's direction
 * 
 * This validates the direction change before applying it:
 * 1. Ignore Direction::NONE (no input)
 * 2. Prevent 180-degree turns (can't go from UP to DOWN instantly)
 * 
 * Preventing opposite directions is crucial - without it, the snake
 * could instantly collide with its own body.
 */
void Snake::setDirection(Direction newDirection) {
    // Only change direction if it's valid and not opposite to current direction
    if (newDirection != Direction::NONE && !isOppositeDirection(newDirection)) {
        direction_ = newDirection;
    }
}

/**
 * Check if the snake has collided with itself
 * 
 * Self-collision happens when the head position matches any body segment.
 * 
 * Algorithm:
 * - Get the head position (first element)
 * - Check it against all other segments (starting from index 1)
 * - If any match, return true (collision detected)
 * 
 * Note: size_t is an unsigned integer type used for sizes and indices.
 * It's the return type of vector::size().
 */
bool Snake::checkSelfCollision() const {
    const Position& head = body_.front();
    
    // Loop through all body segments except the head (i starts at 1, not 0)
    for (size_t i = 1; i < body_.size(); ++i) {
        if (head == body_[i]) {
            return true;  // Collision! Head hit a body segment
        }
    }
    
    return false;  // No collision
}

/**
 * Check if a direction is opposite to the current direction
 * 
 * Private helper function used by setDirection().
 * 
 * Returns true if:
 * - Currently UP and new direction is DOWN (or vice versa)
 * - Currently LEFT and new direction is RIGHT (or vice versa)
 * 
 * The || operator returns true if ANY condition is true.
 * We check all four opposite pairs.
 */
bool Snake::isOppositeDirection(Direction newDir) const {
    return (direction_ == Direction::UP && newDir == Direction::DOWN) ||
           (direction_ == Direction::DOWN && newDir == Direction::UP) ||
           (direction_ == Direction::LEFT && newDir == Direction::RIGHT) ||
           (direction_ == Direction::RIGHT && newDir == Direction::LEFT);
}

