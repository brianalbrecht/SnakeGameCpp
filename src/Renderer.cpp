/**
 * Renderer.cpp - Implementation of the Renderer class
 * 
 * This file handles all visual output to the console. It contains lots of
 * platform-specific code because Windows and Unix/Mac handle console
 * manipulation very differently.
 * 
 * Key concepts:
 * - Windows uses the Console API (GetStdHandle, SetConsoleCursorPosition, etc.)
 * - Unix/Mac use ANSI escape codes (special strings that control the terminal)
 * - We use #ifdef to compile different code for each platform
 */

#include "Renderer.h"
#include <iostream>   // For std::cout
#include <algorithm>  // For std::find

/**
 * Platform-specific includes
 * 
 * #ifdef WINDOWS_PLATFORM checks if we're compiling for Windows.
 * This is set by CMake based on the detected platform.
 */
#ifdef WINDOWS_PLATFORM
    #include <windows.h>  // Windows Console API
#else
    #include <unistd.h>   // For Unix/Mac (not used directly here, but good to have)
#endif

/**
 * Constructor - creates a renderer and hides the cursor
 * 
 * Hiding the cursor makes the game look cleaner - you don't see
 * a blinking cursor in the middle of the game board.
 */
Renderer::Renderer(int width, int height) 
    : width_(width), height_(height) {
    hideCursor();
}

/**
 * Clear the screen
 * 
 * Simple wrapper around clearScreen(). Having this public method
 * keeps the implementation details hidden.
 */
void Renderer::clear() {
    clearScreen();
}

/**
 * Render the game state to the console
 * 
 * This draws the entire game board from scratch each frame:
 * 1. Clear the screen
 * 2. Draw top border
 * 3. Draw each row of the game board
 * 4. Draw bottom border
 * 5. Draw score and instructions
 * 
 * The algorithm loops through every position on the board and decides
 * what to draw:
 * - 'O' for snake head
 * - 'o' for snake body
 * - '*' for food
 * - ' ' for empty space
 */
void Renderer::render(const std::vector<Position>& snakeBody, const Position& food, int score) {
    clearScreen();
    
    // Print top border
    std::cout << "+";  // Left corner
    for (int x = 0; x < width_; ++x) {
        std::cout << "-";  // Horizontal line
    }
    std::cout << "+\n";  // Right corner and newline
    
    /**
     * Print game area - the main loop
     * 
     * For each row (y coordinate):
     *   Print left border '|'
     *   For each column (x coordinate):
     *     Decide what to draw at this position
     *   Print right border '|' and newline
     */
    for (int y = 0; y < height_; ++y) {
        std::cout << "|";  // Left border
        
        for (int x = 0; x < width_; ++x) {
            Position currentPos(x, y);
            
            /**
             * Determine what to draw at this position
             * 
             * We check in order of priority:
             * 1. Is it the snake head? (first element of snakeBody)
             * 2. Is it part of the snake body? (any other element)
             * 3. Is it the food?
             * 4. Otherwise, it's empty space
             */
            if (!snakeBody.empty() && currentPos == snakeBody.front()) {
                std::cout << "O";  // Snake head
            } else if (std::find(snakeBody.begin() + 1, snakeBody.end(), currentPos) != snakeBody.end()) {
                /**
                 * std::find searches for an element in a range
                 * 
                 * - snakeBody.begin() + 1 starts from the second element (skipping head)
                 * - snakeBody.end() is the end of the vector
                 * - currentPos is what we're searching for
                 * 
                 * If find() returns snakeBody.end(), it means the element wasn't found.
                 * If it returns anything else, the element was found.
                 */
                std::cout << "o";  // Snake body
            } else if (currentPos == food) {
                std::cout << "*";  // Food
            } else {
                std::cout << " ";  // Empty space
            }
        }
        
        std::cout << "|\n";  // Right border and newline
    }
    
    // Print bottom border (same as top border)
    std::cout << "+";
    for (int x = 0; x < width_; ++x) {
        std::cout << "-";
    }
    std::cout << "+\n";
    
    // Print score and instructions below the board
    std::cout << "Score: " << score << "\n";
    std::cout << "Controls: W/A/S/D or Arrow Keys | Q to quit\n";
    
    /**
     * Flush the output buffer
     * 
     * cout normally buffers output for efficiency. flush() forces it to
     * display immediately. This is important for responsive game display.
     */
    std::cout.flush();
}

/**
 * Render the game over screen
 * 
 * Draws a nice ASCII box with the final score.
 * 
 * The box uses Unicode box-drawing characters:
 * - ╔ ╗ ╚ ╝ for corners
 * - ═ for horizontal lines
 * - ║ for vertical lines
 * 
 * These are part of the UTF-8 character set and work on most modern terminals.
 */
void Renderer::renderGameOver(int finalScore) {
    clearScreen();
    std::cout << "\n\n";
    std::cout << "  ╔═══════════════════════════════════╗\n";
    std::cout << "  ║         GAME OVER!                ║\n";
    std::cout << "  ║                                   ║\n";
    std::cout << "  ║  Final Score: " << finalScore;
    
    /**
     * Add padding to keep the box aligned
     * 
     * The score can be different lengths (10, 100, 1000), so we need
     * to add spaces to keep the right border aligned.
     * 
     * std::to_string converts a number to a string so we can get its length.
     * 
     * Example: If score is 100 (3 digits), we need 16 spaces (19 - 3).
     */
    int padding = 19 - std::to_string(finalScore).length();
    for (int i = 0; i < padding; ++i) {
        std::cout << " ";
    }
    std::cout << "║\n";
    std::cout << "  ║                                   ║\n";
    std::cout << "  ║  Press any key to exit...         ║\n";
    std::cout << "  ╚═══════════════════════════════════╝\n";
    std::cout << "\n\n";
    std::cout.flush();
}

/**
 * Hide the console cursor
 * 
 * This uses platform-specific code:
 * 
 * Windows:
 * - GetStdHandle gets a handle to the console output
 * - CONSOLE_CURSOR_INFO struct holds cursor information
 * - SetConsoleCursorInfo applies the settings
 * 
 * Unix/Mac:
 * - "\033[?25l" is an ANSI escape code
 * - \033 is the escape character (ESC)
 * - [?25l means "hide cursor"
 */
void Renderer::hideCursor() {
#ifdef WINDOWS_PLATFORM
    // Windows implementation using Console API
    HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 100;         // Cursor size (doesn't matter when hidden)
    info.bVisible = FALSE;     // Make cursor invisible
    SetConsoleCursorInfo(consoleHandle, &info);
#else
    /**
     * Unix/Mac implementation using ANSI escape codes
     * 
     * ANSI escape codes are special sequences that control the terminal.
     * Format: ESC [ <command>
     * 
     * Common codes:
     * - [?25l - hide cursor
     * - [?25h - show cursor
     * - [2J - clear screen
     * - [H - move cursor to home (top-left)
     */
    std::cout << "\033[?25l";
    std::cout.flush();
#endif
}

/**
 * Show the console cursor
 * 
 * Reverse of hideCursor(). Called when the game ends to restore
 * normal terminal behavior.
 */
void Renderer::showCursor() {
#ifdef WINDOWS_PLATFORM
    // Windows implementation
    HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 100;
    info.bVisible = TRUE;      // Make cursor visible
    SetConsoleCursorInfo(consoleHandle, &info);
#else
    // Unix/Mac implementation - ANSI code to show cursor
    std::cout << "\033[?25h";
    std::cout.flush();
#endif
}

/**
 * Clear the entire console screen
 * 
 * This is called every frame to erase the previous frame before drawing the new one.
 * 
 * Platform-specific implementations:
 * 
 * Windows:
 * Uses a complex sequence of Console API calls:
 * 1. Get console info (size and attributes)
 * 2. Fill entire screen with spaces (FillConsoleOutputCharacter)
 * 3. Fill screen with default attributes (FillConsoleOutputAttribute)
 * 4. Move cursor to top-left (SetConsoleCursorPosition)
 * 
 * Unix/Mac:
 * Uses ANSI escape codes:
 * - \033[2J - clear entire screen
 * - \033[1;1H - move cursor to position (1,1) - top-left
 */
void Renderer::clearScreen() {
#ifdef WINDOWS_PLATFORM
    /**
     * Windows Console API implementation
     * 
     * This is more complex than the Unix version because we need to
     * manually fill the screen with spaces and reset attributes.
     */
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD coordScreen = {0, 0};  // Top-left corner
    DWORD cCharsWritten;         // Number of characters written (output parameter)
    CONSOLE_SCREEN_BUFFER_INFO csbi;  // Console information
    DWORD dwConSize;             // Total console size

    // Get console dimensions
    GetConsoleScreenBufferInfo(hConsole, &csbi);
    dwConSize = csbi.dwSize.X * csbi.dwSize.Y;  // Width * Height
    
    // Fill entire screen with spaces
    FillConsoleOutputCharacter(hConsole, (TCHAR)' ', dwConSize, coordScreen, &cCharsWritten);
    
    // Get console info again (might have changed)
    GetConsoleScreenBufferInfo(hConsole, &csbi);
    
    // Reset attributes (colors, etc.) to default
    FillConsoleOutputAttribute(hConsole, csbi.wAttributes, dwConSize, coordScreen, &cCharsWritten);
    
    // Move cursor to top-left
    SetConsoleCursorPosition(hConsole, coordScreen);
#else
    /**
     * Unix/Mac ANSI escape code implementation
     * 
     * Much simpler! Two escape codes do everything:
     * - \033[2J clears the screen
     * - \033[1;1H moves cursor to row 1, column 1 (top-left)
     */
    std::cout << "\033[2J\033[1;1H";
#endif
}

/**
 * Move the console cursor to a specific position
 * 
 * Not currently used in the game, but included for completeness.
 * Could be useful for optimizations (updating only changed parts of the screen).
 * 
 * @param x Column (0-based)
 * @param y Row (0-based)
 */
void Renderer::moveCursor(int x, int y) {
#ifdef WINDOWS_PLATFORM
    // Windows implementation
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    
    /**
     * COORD is a Windows struct with X and Y fields (both SHORT type)
     * 
     * static_cast<SHORT>(x) converts int to SHORT (smaller integer type).
     * This is explicit type conversion (safer than implicit conversion).
     */
    COORD pos = {static_cast<SHORT>(x), static_cast<SHORT>(y)};
    SetConsoleCursorPosition(hConsole, pos);
#else
    /**
     * Unix/Mac implementation using ANSI escape code
     * 
     * Format: ESC [ row ; column H
     * Note: ANSI coordinates are 1-based, not 0-based, so we add 1
     */
    std::cout << "\033[" << (y + 1) << ";" << (x + 1) << "H";
#endif
}
