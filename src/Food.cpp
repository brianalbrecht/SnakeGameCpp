/**
 * Food.cpp - Implementation of the Food class
 * 
 * This file handles food spawning and collision detection.
 * It demonstrates C++11 random number generation and lambda functions.
 */

#include "Food.h"
#include <random>     // For random number generation (C++11)
#include <algorithm>  // For std::none_of

/**
 * Constructor - creates food at position (0,0)
 * 
 * This initial position doesn't matter because spawn() will be called
 * immediately to place the food at a proper random location.
 */
Food::Food() : position_(0, 0) {
}

/**
 * Spawn food at a random location that doesn't overlap with the snake
 * 
 * This function keeps trying random positions until it finds one that
 * doesn't overlap with any part of the snake's body.
 * 
 * Random Number Generation in C++11:
 * - random_device: Gets a seed from the system (truly random)
 * - mt19937: Mersenne Twister algorithm (high-quality random numbers)
 * - uniform_int_distribution: Ensures even distribution across the range
 * 
 * This is the modern C++ way, much better than the old rand() function.
 */
void Food::spawn(int boardWidth, int boardHeight, const std::vector<Position>& snakeBody) {
    // Step 1: Set up random number generation
    
    // random_device provides a seed (starting value) for the random number generator
    std::random_device rd;
    
    // mt19937 is a high-quality random number generator (Mersenne Twister)
    // We seed it with the random_device value
    std::mt19937 gen(rd());
    
    // Create distributions that will give us random numbers in the right range
    // disX generates random X coordinates from 0 to boardWidth-1
    std::uniform_int_distribution<> disX(0, boardWidth - 1);
    // disY generates random Y coordinates from 0 to boardHeight-1
    std::uniform_int_distribution<> disY(0, boardHeight - 1);
    
    // Step 2: Keep trying until we find a valid position
    bool validPosition = false;
    while (!validPosition) {
        // Generate a random position
        position_ = Position(disX(gen), disY(gen));
        
        /**
         * Check if this position is valid (not on the snake)
         * 
         * std::none_of checks if NONE of the elements in the range match a condition
         * - snakeBody.begin() to snakeBody.end() is the range to check
         * - The lambda function [this](const Position& segment) {...} is the condition
         * 
         * Lambda functions (C++11):
         * A lambda is an anonymous function you can define inline.
         * Syntax: [capture](parameters) { body }
         * - [this] means the lambda can access member variables of the current object
         * - (const Position& segment) is the parameter - each snake body segment
         * - { return segment == position_; } is the body - checks if positions match
         * 
         * So this line means: "Are none of the snake segments equal to position_?"
         * If true, the position is valid (not on the snake)
         */
        validPosition = std::none_of(snakeBody.begin(), snakeBody.end(),
            [this](const Position& segment) {
                return segment == position_;
            });
    }
    // Loop continues until validPosition is true
}

/**
 * Check if the food has been eaten
 * 
 * Food is eaten when the snake's head is at the same position as the food.
 * 
 * @param snakeHead The position of the snake's head
 * @return true if positions match (food is eaten)
 */
bool Food::isEaten(const Position& snakeHead) const {
    return position_ == snakeHead;
}

