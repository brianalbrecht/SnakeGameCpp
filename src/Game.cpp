#include "Game.h"
#include <chrono>
#include <thread>

#ifndef WINDOWS_PLATFORM
    #include <unistd.h>
#endif

Game::Game(int width, int height) 
    : board_(std::make_unique<Board>(width, height)),
      snake_(std::make_unique<Snake>(Position(width / 2, height / 2))),
      food_(std::make_unique<Food>()),
      renderer_(std::make_unique<Renderer>(width, height)),
      inputHandler_(std::make_unique<InputHandler>()),
      score_(0),
      isRunning_(true) {
    
    inputHandler_->init();
    food_->spawn(board_->getWidth(), board_->getHeight(), snake_->getBody());
}

Game::~Game() {
    if (renderer_) {
        renderer_->showCursor();
    }
}

void Game::run() {
    const int targetFPS = 10;
    const int frameDelay = 1000 / targetFPS;
    
    while (isRunning_) {
        auto frameStart = std::chrono::high_resolution_clock::now();
        
        processInput();
        update();
        render();
        
        auto frameEnd = std::chrono::high_resolution_clock::now();
        auto frameDuration = std::chrono::duration_cast<std::chrono::milliseconds>(
            frameEnd - frameStart).count();
        
        if (frameDuration < frameDelay) {
            std::this_thread::sleep_for(
                std::chrono::milliseconds(frameDelay - frameDuration));
        }
    }
    
    gameOver();
}

void Game::processInput() {
    Direction newDirection = inputHandler_->getInput();
    if (newDirection != Direction::NONE) {
        snake_->setDirection(newDirection);
    }
}

void Game::update() {
    snake_->move();
    checkCollisions();
    handleFoodConsumption();
}

void Game::render() {
    renderer_->render(snake_->getBody(), food_->getPosition(), score_);
}

void Game::checkCollisions() {
    const Position& head = snake_->getHead();
    
    // Check wall collision
    if (!board_->isInBounds(head.x, head.y)) {
        isRunning_ = false;
        return;
    }
    
    // Check self collision
    if (snake_->checkSelfCollision()) {
        isRunning_ = false;
        return;
    }
}

void Game::handleFoodConsumption() {
    if (food_->isEaten(snake_->getHead())) {
        snake_->grow();
        score_ += 10;
        food_->spawn(board_->getWidth(), board_->getHeight(), snake_->getBody());
    }
}

void Game::gameOver() {
    renderer_->renderGameOver(score_);
    
    // Wait for any key press
    while (!inputHandler_->hasInput()) {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
    
    // Consume the key press
    inputHandler_->getInput();
    
    renderer_->showCursor();
}

