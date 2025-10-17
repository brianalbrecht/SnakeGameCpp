/**
 * InputHandler.cpp - Implementation of the InputHandler class
 * 
 * This is the most complex file in the project because keyboard input
 * handling is VERY different on Windows vs Unix/Mac.
 * 
 * Key concepts:
 * - Blocking vs Non-blocking input
 * - Terminal modes (canonical vs raw)
 * - Escape sequences for special keys
 * - File descriptors (Unix) vs Handles (Windows)
 * 
 * Normal terminal behavior (what we're changing):
 * - Canonical mode: waits for Enter before giving input to program
 * - Echo: shows what you type on screen
 * - Blocking: program stops and waits for input
 * 
 * What we need for the game:
 * - Raw mode: give input immediately, character by character
 * - No echo: don't show keys on screen (we draw everything ourselves)
 * - Non-blocking: check for input without stopping the game
 */

#include "InputHandler.h"
#include <cstdlib>  // For exit()

/**
 * Platform-specific includes
 * 
 * Windows and Unix have completely different APIs for terminal/console control.
 */
#ifdef WINDOWS_PLATFORM
    #include <windows.h>  // Windows Console API
    #include <conio.h>    // _kbhit() and _getch()
#else
    #include <termios.h>     // Terminal I/O settings (tcgetattr, tcsetattr)
    #include <unistd.h>      // POSIX API (read, STDIN_FILENO)
    #include <fcntl.h>       // File control (fcntl, O_NONBLOCK)
    #include <sys/select.h>  // select() for checking input availability
#endif

/**
 * Constructor - initializes platform-specific variables
 * 
 * On Windows, we need to store the console handle and original mode
 * so we can restore them later. On Unix, we don't need member variables
 * because terminal settings are stored in the kernel.
 */
InputHandler::InputHandler() {
#ifdef WINDOWS_PLATFORM
    hStdin_ = nullptr;       // Will be set in setupNonBlockingInput()
    originalMode_ = 0;       // Will store original console mode
#endif
    // Unix doesn't need initialization here
}

/**
 * Destructor - ensures input mode is restored
 * 
 * The destructor is called automatically when the object is destroyed.
 * We use it to guarantee the terminal is restored to normal, even if
 * something goes wrong.
 */
InputHandler::~InputHandler() {
    cleanup();
}

/**
 * Initialize input handling
 * 
 * Public method that sets up non-blocking input. Must be called
 * before using getInput().
 */
void InputHandler::init() {
    setupNonBlockingInput();
}

/**
 * Clean up and restore normal input mode
 * 
 * Called when done with the game. Restores the terminal to its
 * original state so normal command-line interaction works again.
 */
void InputHandler::cleanup() {
    restoreInput();
}

/**
 * Get current keyboard input
 * 
 * Checks if a key has been pressed and converts it to a Direction.
 * Returns Direction::NONE if no relevant key is pressed.
 * 
 * Supports:
 * - WASD keys (case-insensitive)
 * - Arrow keys
 * - Q to quit
 * 
 * This function is complex because arrow keys are handled differently
 * on each platform.
 */
Direction InputHandler::getInput() {
#ifdef WINDOWS_PLATFORM
    /**
     * Windows implementation using conio.h
     * 
     * _kbhit() checks if a key has been pressed (non-blocking)
     * _getch() reads the key without echoing it
     */
    if (_kbhit()) {
        int ch = _getch();
        
        /**
         * Handle arrow keys
         * 
         * On Windows, arrow keys generate TWO characters:
         * 1. First: 0 or 224 (signals "special key coming")
         * 2. Second: the actual key code
         * 
         * Key codes:
         * - 72: Up arrow
         * - 80: Down arrow
         * - 75: Left arrow
         * - 77: Right arrow
         */
        if (ch == 0 || ch == 224) {
            ch = _getch();  // Read the second character
            switch (ch) {
                case 72: return Direction::UP;
                case 80: return Direction::DOWN;
                case 75: return Direction::LEFT;
                case 77: return Direction::RIGHT;
            }
        }
        
        /**
         * Handle WASD and Q
         * 
         * We check both lowercase and uppercase to be user-friendly.
         * exit(0) terminates the program immediately.
         */
        switch (ch) {
            case 'w':
            case 'W':
                return Direction::UP;
            case 's':
            case 'S':
                return Direction::DOWN;
            case 'a':
            case 'A':
                return Direction::LEFT;
            case 'd':
            case 'D':
                return Direction::RIGHT;
            case 'q':
            case 'Q':
                exit(0);  // Quit the program
        }
    }
#else
    /**
     * Unix/Mac implementation using raw terminal reads
     */
    if (hasInput()) {
        char ch;
        read(STDIN_FILENO, &ch, 1);  // Read one character from standard input
        
        /**
         * Handle arrow keys (escape sequences)
         * 
         * On Unix/Mac, arrow keys generate ESCAPE SEQUENCES:
         * - Format: ESC [ <letter>
         * - ESC is character 27
         * - Then comes '[' (ASCII 91)
         * - Then a letter identifying which arrow key
         * 
         * Example: Up arrow is: ESC [ A (three characters: 27, 91, 65)
         * 
         * Key codes:
         * - A: Up arrow
         * - B: Down arrow
         * - C: Right arrow (note: opposite of what you might expect!)
         * - D: Left arrow
         */
        if (ch == 27) {  // ESC character
            char seq[2];
            
            // Try to read the next two characters of the escape sequence
            if (read(STDIN_FILENO, &seq[0], 1) == 1 && seq[0] == '[') {
                if (read(STDIN_FILENO, &seq[1], 1) == 1) {
                    switch (seq[1]) {
                        case 'A': return Direction::UP;
                        case 'B': return Direction::DOWN;
                        case 'D': return Direction::LEFT;
                        case 'C': return Direction::RIGHT;
                    }
                }
            }
        }
        
        /**
         * Handle WASD and Q (same as Windows)
         */
        switch (ch) {
            case 'w':
            case 'W':
                return Direction::UP;
            case 's':
            case 'S':
                return Direction::DOWN;
            case 'a':
            case 'A':
                return Direction::LEFT;
            case 'd':
            case 'D':
                return Direction::RIGHT;
            case 'q':
            case 'Q':
                exit(0);
        }
    }
#endif
    
    // No relevant key was pressed
    return Direction::NONE;
}

/**
 * Check if input is available
 * 
 * Non-blocking check - returns immediately without waiting.
 * Returns true if a key has been pressed, false otherwise.
 */
bool InputHandler::hasInput() {
#ifdef WINDOWS_PLATFORM
    /**
     * Windows implementation
     * 
     * _kbhit() returns non-zero if a key is in the buffer, 0 otherwise.
     * We convert to bool (0 becomes false, non-zero becomes true).
     */
    return _kbhit() != 0;
#else
    /**
     * Unix/Mac implementation using select()
     * 
     * select() is a Unix system call that can check if file descriptors
     * are ready for reading, writing, or have errors.
     * 
     * We use it to check if STDIN (keyboard) has data available.
     * 
     * File descriptor sets:
     * - fd_set is a set of file descriptors
     * - FD_ZERO clears the set
     * - FD_SET adds a file descriptor to the set
     * - STDIN_FILENO is the file descriptor for standard input (usually 0)
     */
    fd_set readfds;
    FD_ZERO(&readfds);              // Clear the set
    FD_SET(STDIN_FILENO, &readfds); // Add stdin to the set
    
    /**
     * Timeout structure
     * 
     * struct timeval specifies how long to wait:
     * - tv_sec: seconds
     * - tv_usec: microseconds
     * 
     * Setting both to 0 means "don't wait at all" (non-blocking)
     */
    struct timeval tv;
    tv.tv_sec = 0;
    tv.tv_usec = 0;
    
    /**
     * Call select()
     * 
     * Parameters:
     * 1. STDIN_FILENO + 1: highest file descriptor number + 1
     * 2. &readfds: set of file descriptors to check for reading
     * 3. nullptr: we don't check for writing
     * 4. nullptr: we don't check for errors
     * 5. &tv: timeout (0 = return immediately)
     * 
     * Returns:
     * - > 0: number of ready file descriptors (input is available!)
     * - 0: timeout occurred, no input available
     * - < 0: error occurred
     */
    return select(STDIN_FILENO + 1, &readfds, nullptr, nullptr, &tv) > 0;
#endif
}

/**
 * Set up non-blocking, raw input mode
 * 
 * This changes the terminal/console to:
 * - Read keys immediately (no waiting for Enter)
 * - Don't echo keys to screen
 * - Don't block waiting for input
 * 
 * We save the original settings so we can restore them later.
 */
void InputHandler::setupNonBlockingInput() {
#ifdef WINDOWS_PLATFORM
    /**
     * Windows Console API implementation
     * 
     * Console Mode flags (what we're disabling):
     * - ENABLE_ECHO_INPUT: echo typed characters
     * - ENABLE_LINE_INPUT: wait for Enter before giving input to program
     * 
     * By disabling these, we get raw, immediate input.
     */
    hStdin_ = GetStdHandle(STD_INPUT_HANDLE);  // Get handle to standard input
    
    // Get and save the original console mode
    GetConsoleMode(hStdin_, &originalMode_);
    
    /**
     * Set new console mode
     * 
     * The & ~(...) syntax is a bit operation:
     * - & is bitwise AND
     * - ~ is bitwise NOT
     * - This clears specific flags while keeping others
     * 
     * In plain English: "Use the original mode, but turn off echo and line input"
     */
    SetConsoleMode(hStdin_, originalMode_ & ~(ENABLE_ECHO_INPUT | ENABLE_LINE_INPUT));
#else
    /**
     * Unix/Mac implementation using termios
     * 
     * termios is a struct that controls terminal behavior.
     * tcgetattr() reads current settings.
     * tcsetattr() applies new settings.
     * 
     * Flags we're disabling (in c_lflag - local flags):
     * - ICANON: canonical mode (line-buffered input)
     * - ECHO: echo input characters
     * 
     * By disabling these, keys are available immediately without echoing.
     */
    struct termios newSettings;
    
    // Get current terminal settings
    tcgetattr(STDIN_FILENO, &newSettings);
    
    // Disable canonical mode and echo
    newSettings.c_lflag &= ~(ICANON | ECHO);
    
    // Apply the new settings immediately (TCSANOW = "now")
    tcsetattr(STDIN_FILENO, TCSANOW, &newSettings);
    
    /**
     * Set non-blocking mode using fcntl
     * 
     * fcntl() controls file descriptor properties.
     * - F_GETFL: get file status flags
     * - F_SETFL: set file status flags
     * - O_NONBLOCK: non-blocking mode flag
     * 
     * We get current flags, add O_NONBLOCK, and set them back.
     */
    int flags = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, flags | O_NONBLOCK);
#endif
}

/**
 * Restore normal input mode
 * 
 * Undoes the changes made by setupNonBlockingInput().
 * This is crucial - if we don't do this, the terminal will be
 * in a weird state after the game ends!
 */
void InputHandler::restoreInput() {
#ifdef WINDOWS_PLATFORM
    /**
     * Windows: restore the original console mode we saved
     */
    if (hStdin_) {
        SetConsoleMode(hStdin_, originalMode_);
    }
#else
    /**
     * Unix/Mac: re-enable canonical mode, echo, and blocking input
     * 
     * This is the reverse of what we did in setupNonBlockingInput().
     */
    struct termios newSettings;
    
    // Get current settings
    tcgetattr(STDIN_FILENO, &newSettings);
    
    // Re-enable canonical mode and echo (|= sets bits)
    newSettings.c_lflag |= (ICANON | ECHO);
    
    // Apply the settings
    tcsetattr(STDIN_FILENO, TCSANOW, &newSettings);
    
    // Remove non-blocking flag (&~ clears the bit)
    int flags = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, flags & ~O_NONBLOCK);
#endif
}
