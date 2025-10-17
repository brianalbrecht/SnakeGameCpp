#include "Renderer.h"
#include <iostream>
#include <algorithm>

#ifdef WINDOWS_PLATFORM
    #include <windows.h>
#else
    #include <unistd.h>
#endif

Renderer::Renderer(int width, int height) 
    : width_(width), height_(height) {
    hideCursor();
}

void Renderer::clear() {
    clearScreen();
}

void Renderer::render(const std::vector<Position>& snakeBody, const Position& food, int score) {
    clearScreen();
    
    // Print top border
    std::cout << "+";
    for (int x = 0; x < width_; ++x) {
        std::cout << "-";
    }
    std::cout << "+\n";
    
    // Print game area
    for (int y = 0; y < height_; ++y) {
        std::cout << "|";
        for (int x = 0; x < width_; ++x) {
            Position currentPos(x, y);
            
            if (!snakeBody.empty() && currentPos == snakeBody.front()) {
                std::cout << "O";  // Snake head
            } else if (std::find(snakeBody.begin() + 1, snakeBody.end(), currentPos) != snakeBody.end()) {
                std::cout << "o";  // Snake body
            } else if (currentPos == food) {
                std::cout << "*";  // Food
            } else {
                std::cout << " ";
            }
        }
        std::cout << "|\n";
    }
    
    // Print bottom border
    std::cout << "+";
    for (int x = 0; x < width_; ++x) {
        std::cout << "-";
    }
    std::cout << "+\n";
    
    // Print score
    std::cout << "Score: " << score << "\n";
    std::cout << "Controls: W/A/S/D or Arrow Keys | Q to quit\n";
    std::cout.flush();
}

void Renderer::renderGameOver(int finalScore) {
    clearScreen();
    std::cout << "\n\n";
    std::cout << "  ╔═══════════════════════════════════╗\n";
    std::cout << "  ║         GAME OVER!                ║\n";
    std::cout << "  ║                                   ║\n";
    std::cout << "  ║  Final Score: " << finalScore;
    
    // Pad the score display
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

void Renderer::hideCursor() {
#ifdef WINDOWS_PLATFORM
    HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 100;
    info.bVisible = FALSE;
    SetConsoleCursorInfo(consoleHandle, &info);
#else
    std::cout << "\033[?25l";
    std::cout.flush();
#endif
}

void Renderer::showCursor() {
#ifdef WINDOWS_PLATFORM
    HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 100;
    info.bVisible = TRUE;
    SetConsoleCursorInfo(consoleHandle, &info);
#else
    std::cout << "\033[?25h";
    std::cout.flush();
#endif
}

void Renderer::clearScreen() {
#ifdef WINDOWS_PLATFORM
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD coordScreen = {0, 0};
    DWORD cCharsWritten;
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    DWORD dwConSize;

    GetConsoleScreenBufferInfo(hConsole, &csbi);
    dwConSize = csbi.dwSize.X * csbi.dwSize.Y;
    FillConsoleOutputCharacter(hConsole, (TCHAR)' ', dwConSize, coordScreen, &cCharsWritten);
    GetConsoleScreenBufferInfo(hConsole, &csbi);
    FillConsoleOutputAttribute(hConsole, csbi.wAttributes, dwConSize, coordScreen, &cCharsWritten);
    SetConsoleCursorPosition(hConsole, coordScreen);
#else
    std::cout << "\033[2J\033[1;1H";
#endif
}

void Renderer::moveCursor(int x, int y) {
#ifdef WINDOWS_PLATFORM
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD pos = {static_cast<SHORT>(x), static_cast<SHORT>(y)};
    SetConsoleCursorPosition(hConsole, pos);
#else
    std::cout << "\033[" << (y + 1) << ";" << (x + 1) << "H";
#endif
}

