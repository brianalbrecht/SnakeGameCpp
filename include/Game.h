#ifndef GAME_H
#define GAME_H

#include <memory>  // For std::unique_ptr
#include "Board.h"
#include "Snake.h"
#include "Food.h"
#include "Renderer.h"
#include "InputHandler.h"

/**
 * Game class - the main game coordinator
 * 
 * This is the "controller" that ties everything together. It:
 * - Creates and owns all game objects
 * - Runs the main game loop
 * - Coordinates between objects (snake, food, board, etc.)
 * - Manages game state (score, running/not running)
 * 
 * This demonstrates the Game Loop pattern and Dependency Injection.
 * The Game class doesn't know HOW to render or handle input, it just
 * delegates to the appropriate objects.
 */
class Game {
public:
    /**
     * Constructor - creates a new game
     * 
     * @param width  Board width (default 40)
     * @param height Board height (default 20)
     * 
     * Default parameters (= 40, = 20) allow calling:
     *   Game game;           // Uses defaults: 40x20
     *   Game game(50, 25);   // Custom size: 50x25
     */
    Game(int width = 40, int height = 20);
    
    /**
     * Destructor - cleans up when the game ends
     * 
     * Makes sure the cursor is shown and terminal is restored.
     */
    ~Game();
    
    /**
     * Run the game
     * 
     * This is the main game loop. It runs until the game is over.
     * Each iteration:
     * 1. Processes input
     * 2. Updates game state
     * 3. Renders the frame
     * 4. Waits to maintain consistent frame rate
     */
    void run();

private:
    /**
     * Game objects - using std::unique_ptr for automatic memory management
     * 
     * unique_ptr is a "smart pointer" (C++11 feature) that:
     * - Automatically deletes the object when the pointer goes out of scope
     * - Prevents memory leaks
     * - Ensures only one owner of the object (can't copy, only move)
     * 
     * This is better than raw pointers (Board*) because we don't need to
     * manually delete them in the destructor.
     */
    std::unique_ptr<Board> board_;
    std::unique_ptr<Snake> snake_;
    std::unique_ptr<Food> food_;
    std::unique_ptr<Renderer> renderer_;
    std::unique_ptr<InputHandler> inputHandler_;
    
    /**
     * Game state variables
     */
    int score_;          // Current score (increases when eating food)
    bool isRunning_;     // True while game is active, false when game over
    
    /**
     * Private helper methods that break down the game loop
     * 
     * These follow the Single Responsibility Principle - each method
     * does one thing well. This makes the code easier to understand
     * and test.
     */
    
    /**
     * Process keyboard input
     * 
     * Checks for key presses and updates snake direction accordingly.
     */
    void processInput();
    
    /**
     * Update game state
     * 
     * Moves the snake, checks for collisions, handles food consumption.
     */
    void update();
    
    /**
     * Render the current frame
     * 
     * Draws everything to the screen.
     */
    void render();
    
    /**
     * Check for all types of collisions
     * 
     * Checks if the snake hit a wall or itself. If so, ends the game.
     */
    void checkCollisions();
    
    /**
     * Handle food being eaten
     * 
     * If the snake's head is on the food:
     * - Make the snake grow
     * - Increase the score
     * - Spawn new food
     */
    void handleFoodConsumption();
    
    /**
     * Handle game over
     * 
     * Shows the game over screen and waits for a key press to exit.
     */
    void gameOver();
};

#endif // GAME_H

