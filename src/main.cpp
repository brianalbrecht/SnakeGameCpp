/**
 * main.cpp - Entry point for the Snake Game
 * 
 * This is where program execution begins. It creates a Game object
 * and runs it, with error handling to catch any problems.
 */

#include "Game.h"
#include <iostream>  // For std::cerr (error output)

/**
 * Main function - the program starts here
 * 
 * @return 0 if successful, 1 if an error occurred
 * 
 * This is the entry point for all C++ programs. When you run the executable,
 * this function is called first.
 */
int main() {
    /**
     * Try-catch block for exception handling
     * 
     * The try block contains code that might throw an exception (error).
     * If an exception is thrown, execution jumps to the catch block.
     * 
     * This is better than letting the program crash - we can display
     * a helpful error message instead.
     */
    try {
        // Create a game with a 40x20 board
        Game game(40, 20);
        
        // Run the game (this function doesn't return until the game ends)
        game.run();
        
    } catch (const std::exception& e) {
        // If any exception is thrown, we catch it here
        
        // std::cerr is for error output (like std::cout but for errors)
        // e.what() returns a description of the error
        std::cerr << "Error: " << e.what() << std::endl;
        
        // Return 1 to indicate an error occurred
        // In Unix/Linux, 0 means success, non-zero means failure
        return 1;
    }
    
    // Return 0 to indicate successful execution
    return 0;
}

