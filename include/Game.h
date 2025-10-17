#ifndef GAME_H
#define GAME_H

#include <memory>
#include "Board.h"
#include "Snake.h"
#include "Food.h"
#include "Renderer.h"
#include "InputHandler.h"

class Game {
public:
    Game(int width = 40, int height = 20);
    ~Game();
    
    void run();

private:
    std::unique_ptr<Board> board_;
    std::unique_ptr<Snake> snake_;
    std::unique_ptr<Food> food_;
    std::unique_ptr<Renderer> renderer_;
    std::unique_ptr<InputHandler> inputHandler_;
    
    int score_;
    bool isRunning_;
    
    void processInput();
    void update();
    void render();
    void checkCollisions();
    void handleFoodConsumption();
    void gameOver();
};

#endif // GAME_H

