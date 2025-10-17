#include "InputHandler.h"
#include <cstdlib>

#ifdef WINDOWS_PLATFORM
    #include <windows.h>
    #include <conio.h>
#else
    #include <termios.h>
    #include <unistd.h>
    #include <fcntl.h>
    #include <sys/select.h>
#endif

InputHandler::InputHandler() {
#ifdef WINDOWS_PLATFORM
    hStdin_ = nullptr;
    originalMode_ = 0;
#endif
}

InputHandler::~InputHandler() {
    cleanup();
}

void InputHandler::init() {
    setupNonBlockingInput();
}

void InputHandler::cleanup() {
    restoreInput();
}

Direction InputHandler::getInput() {
#ifdef WINDOWS_PLATFORM
    if (_kbhit()) {
        int ch = _getch();
        
        // Handle arrow keys (they come as two characters)
        if (ch == 0 || ch == 224) {
            ch = _getch();
            switch (ch) {
                case 72: return Direction::UP;
                case 80: return Direction::DOWN;
                case 75: return Direction::LEFT;
                case 77: return Direction::RIGHT;
            }
        }
        
        // Handle WASD and Q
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
#else
    if (hasInput()) {
        char ch;
        read(STDIN_FILENO, &ch, 1);
        
        // Handle escape sequences (arrow keys)
        if (ch == 27) {
            char seq[2];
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
        
        // Handle WASD and Q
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
    
    return Direction::NONE;
}

bool InputHandler::hasInput() {
#ifdef WINDOWS_PLATFORM
    return _kbhit() != 0;
#else
    fd_set readfds;
    FD_ZERO(&readfds);
    FD_SET(STDIN_FILENO, &readfds);
    
    struct timeval tv;
    tv.tv_sec = 0;
    tv.tv_usec = 0;
    
    return select(STDIN_FILENO + 1, &readfds, nullptr, nullptr, &tv) > 0;
#endif
}

void InputHandler::setupNonBlockingInput() {
#ifdef WINDOWS_PLATFORM
    hStdin_ = GetStdHandle(STD_INPUT_HANDLE);
    GetConsoleMode(hStdin_, &originalMode_);
    SetConsoleMode(hStdin_, originalMode_ & ~(ENABLE_ECHO_INPUT | ENABLE_LINE_INPUT));
#else
    struct termios newSettings;
    tcgetattr(STDIN_FILENO, &newSettings);
    newSettings.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newSettings);
    
    int flags = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, flags | O_NONBLOCK);
#endif
}

void InputHandler::restoreInput() {
#ifdef WINDOWS_PLATFORM
    if (hStdin_) {
        SetConsoleMode(hStdin_, originalMode_);
    }
#else
    struct termios newSettings;
    tcgetattr(STDIN_FILENO, &newSettings);
    newSettings.c_lflag |= (ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newSettings);
    
    int flags = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, flags & ~O_NONBLOCK);
#endif
}

