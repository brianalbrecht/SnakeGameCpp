#ifndef INPUT_HANDLER_H
#define INPUT_HANDLER_H

#include "Direction.h"

/**
 * InputHandler class - handles keyboard input across different platforms
 * 
 * This class is responsible for:
 * - Setting up non-blocking input (so the game doesn't pause waiting for keys)
 * - Reading keyboard input
 * - Converting keys to Direction values
 * - Restoring normal input when done
 * 
 * This is one of the most platform-specific parts of the code.
 * Windows and Unix/Mac handle console input very differently.
 * 
 * Non-blocking input means we can check for keys without stopping the game.
 * If no key is pressed, hasInput() returns false and the game continues.
 */
class InputHandler {
public:
    /**
     * Constructor - creates the input handler
     * 
     * Initializes platform-specific variables.
     */
    InputHandler();
    
    /**
     * Destructor - cleans up when the object is destroyed
     * 
     * The ~ symbol indicates a destructor. This is called automatically
     * when the object goes out of scope or is deleted.
     * 
     * We use it to ensure input settings are restored properly.
     */
    ~InputHandler();
    
    /**
     * Initialize the input system
     * 
     * Sets up non-blocking input mode. Must be called before getInput().
     */
    void init();
    
    /**
     * Clean up and restore normal input mode
     * 
     * Should be called when done with the game to restore the console
     * to its original state.
     */
    void cleanup();
    
    /**
     * Get the current input direction
     * 
     * Checks if a key is pressed and converts it to a Direction.
     * Supports both WASD and arrow keys.
     * 
     * @return The direction corresponding to the pressed key,
     *         or Direction::NONE if no relevant key is pressed
     */
    Direction getInput();
    
    /**
     * Check if any input is available
     * 
     * Non-blocking check - returns immediately.
     * 
     * @return true if a key has been pressed, false otherwise
     */
    bool hasInput();

private:
    /**
     * Set up non-blocking input mode
     * 
     * Private helper function that does the platform-specific work.
     */
    void setupNonBlockingInput();
    
    /**
     * Restore the original input mode
     * 
     * Called by cleanup() to undo changes made by setupNonBlockingInput().
     */
    void restoreInput();
    
    /**
     * Platform-specific variables for Windows
     * 
     * These are only compiled on Windows (due to #ifdef).
     * - hStdin_: Handle to the standard input
     * - originalMode_: Stores original console mode so we can restore it
     * 
     * void* is used instead of the Windows-specific HANDLE type to avoid
     * including Windows headers in this header file.
     */
#ifdef WINDOWS_PLATFORM
    void* hStdin_;
    unsigned long originalMode_;
#endif
    // Note: Unix/Mac don't need to store state here, as the terminal
    // state is managed through system calls in the .cpp file
};

#endif // INPUT_HANDLER_H

