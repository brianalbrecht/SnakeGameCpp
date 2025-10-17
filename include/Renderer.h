#ifndef RENDERER_H
#define RENDERER_H

#include <vector>
#include "Position.h"

/**
 * Renderer class - handles all visual output to the console
 * 
 * This class is responsible for:
 * - Drawing the game board, snake, and food
 * - Clearing and updating the screen
 * - Showing the game over screen
 * - Managing cursor visibility
 * 
 * This demonstrates Separation of Concerns - the rendering logic is
 * completely separate from game logic. We could replace this with a
 * GUI renderer without changing any other classes.
 * 
 * Platform-specific code is hidden in the implementation file (.cpp).
 */
class Renderer {
public:
    /**
     * Constructor - creates a renderer for a board of given size
     * 
     * @param width  The width of the game board
     * @param height The height of the game board
     */
    Renderer(int width, int height);
    
    /**
     * Clear the screen
     * 
     * This is called at the start of each frame to prepare for new rendering.
     */
    void clear();
    
    /**
     * Render the current game state
     * 
     * This draws:
     * - The border around the game board
     * - The snake (head as 'O', body as 'o')
     * - The food (as '*')
     * - The current score
     * - Control instructions
     * 
     * @param snakeBody The snake's body positions
     * @param food      The food position
     * @param score     The current score
     */
    void render(const std::vector<Position>& snakeBody, const Position& food, int score);
    
    /**
     * Render the game over screen
     * 
     * Shows a nice ASCII art box with the final score.
     * 
     * @param finalScore The player's final score
     */
    void renderGameOver(int finalScore);
    
    /**
     * Hide the console cursor
     * 
     * Called at game start to make the game look cleaner.
     * Uses platform-specific console commands.
     */
    void hideCursor();
    
    /**
     * Show the console cursor
     * 
     * Called when the game ends to restore normal console behavior.
     */
    void showCursor();

private:
    /**
     * Board dimensions - stored so we know how big to draw the game
     */
    int width_;
    int height_;
    
    /**
     * Clear the entire console screen
     * 
     * Private helper function that uses platform-specific code
     * (different on Windows vs Mac/Linux).
     */
    void clearScreen();
    
    /**
     * Move the console cursor to a specific position
     * 
     * @param x The column to move to
     * @param y The row to move to
     * 
     * Not currently used, but useful for optimization if we want
     * to update only part of the screen instead of redrawing everything.
     */
    void moveCursor(int x, int y);
};

#endif // RENDERER_H

