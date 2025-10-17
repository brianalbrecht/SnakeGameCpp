#ifndef RENDERER_H
#define RENDERER_H

#include <vector>
#include "Position.h"

class Renderer {
public:
    Renderer(int width, int height);
    
    void clear();
    void render(const std::vector<Position>& snakeBody, const Position& food, int score);
    void renderGameOver(int finalScore);
    void hideCursor();
    void showCursor();

private:
    int width_;
    int height_;
    
    void clearScreen();
    void moveCursor(int x, int y);
};

#endif // RENDERER_H

