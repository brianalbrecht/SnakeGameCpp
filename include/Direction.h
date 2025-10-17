#ifndef DIRECTION_H
#define DIRECTION_H

/**
 * Direction enum - represents the direction the snake is moving
 * 
 * "enum class" (introduced in C++11) creates a strongly-typed enumeration.
 * This is better than a regular enum because:
 * 1. Values don't pollute the outer scope
 * 2. You must use Direction::UP (not just UP)
 * 3. No implicit conversion to integers
 * 4. Better type safety
 * 
 * Example usage:
 *   Direction dir = Direction::UP;
 *   if (dir == Direction::LEFT) { ... }
 */
enum class Direction {
    UP,      // Moving upward (y decreases)
    DOWN,    // Moving downward (y increases)
    LEFT,    // Moving left (x decreases)
    RIGHT,   // Moving right (x increases)
    NONE     // Not moving (used when no input is received)
};

#endif // DIRECTION_H

