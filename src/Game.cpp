/**
 * Game.cpp - Implementation of the Game class
 * 
 * This is the "brain" of the application. It coordinates all other components
 * and implements the classic game loop pattern:
 * 1. Process input
 * 2. Update game state
 * 3. Render the frame
 * 4. Maintain consistent frame rate
 * 
 * This demonstrates several advanced C++ concepts:
 * - Smart pointers (unique_ptr)
 * - Modern timing (chrono library)
 * - Thread control (sleep_for)
 */

#include "Game.h"
#include <chrono>   // For timing and frame rate control
#include <thread>   // For std::this_thread::sleep_for

// Include unistd.h on Unix/Mac for read() in gameOver()
#ifndef WINDOWS_PLATFORM
    #include <unistd.h>
#endif

/**
 * Constructor - initializes the game
 * 
 * Creates all game objects using std::make_unique:
 * - make_unique (C++14) creates a unique_ptr to a new object
 * - It's safer than "new" because it's exception-safe and cleaner
 * - Syntax: std::make_unique<Type>(constructor args)
 * 
 * The objects are created in the initializer list for efficiency.
 * 
 * After creating objects, we:
 * 1. Initialize input handling
 * 2. Spawn the first food item
 */
Game::Game(int width, int height) 
    : board_(std::make_unique<Board>(width, height)),
      snake_(std::make_unique<Snake>(Position(width / 2, height / 2))),
      food_(std::make_unique<Food>()),
      renderer_(std::make_unique<Renderer>(width, height)),
      inputHandler_(std::make_unique<InputHandler>()),
      score_(0),
      isRunning_(true) {
    
    // Set up non-blocking input
    inputHandler_->init();
    
    // Place the first food item on the board
    food_->spawn(board_->getWidth(), board_->getHeight(), snake_->getBody());
}

/**
 * Destructor - cleans up when the game ends
 * 
 * Makes sure the cursor is visible again before the program exits.
 * 
 * The "if (renderer_)" check ensures renderer_ is not null before using it.
 * This is defensive programming - prevents crashes if something went wrong.
 * 
 * Note: unique_ptr automatically deletes all the objects we created,
 * so we don't need to manually delete anything!
 */
Game::~Game() {
    if (renderer_) {
        renderer_->showCursor();
    }
}

/**
 * Main game loop - runs until the game is over
 * 
 * This implements the Game Loop pattern, a fundamental concept in game development:
 * 
 * 1. Set target frame rate (10 FPS for snake - not too fast, not too slow)
 * 2. Loop while game is running:
 *    a. Record start time
 *    b. Process input
 *    c. Update game state
 *    d. Render frame
 *    e. Calculate how long the frame took
 *    f. Sleep to maintain consistent frame rate
 * 3. Show game over screen
 * 
 * Frame Rate Control:
 * Without sleeping, the game would run as fast as possible (thousands of FPS!).
 * We sleep to maintain a consistent 10 FPS, making the game playable.
 */
void Game::run() {
    // Target: 10 frames per second
    const int targetFPS = 10;
    
    // Calculate delay per frame: 1000ms / 10fps = 100ms per frame
    const int frameDelay = 1000 / targetFPS;
    
    // Main game loop - runs until isRunning_ becomes false
    while (isRunning_) {
        /**
         * Timing using std::chrono (C++11)
         * 
         * chrono is the modern C++ way to handle time.
         * high_resolution_clock::now() gets the current time with high precision.
         * 
         * The "auto" keyword lets the compiler figure out the type
         * (in this case, a complex time_point type).
         */
        auto frameStart = std::chrono::high_resolution_clock::now();
        
        // The three core game loop steps
        processInput();
        update();
        render();
        
        // Measure how long this frame took
        auto frameEnd = std::chrono::high_resolution_clock::now();
        
        /**
         * Calculate frame duration in milliseconds
         * 
         * duration_cast converts the time difference to milliseconds.
         * .count() gives us the numerical value.
         * 
         * This tells us how many milliseconds the frame took to process.
         */
        auto frameDuration = std::chrono::duration_cast<std::chrono::milliseconds>(
            frameEnd - frameStart).count();
        
        /**
         * Sleep to maintain target frame rate
         * 
         * If the frame took less time than our target delay:
         * - Sleep for the remaining time
         * - This keeps the game running at a consistent speed
         * 
         * Example: If the frame took 20ms and our target is 100ms,
         * we sleep for 80ms to reach 100ms total.
         */
        if (frameDuration < frameDelay) {
            std::this_thread::sleep_for(
                std::chrono::milliseconds(frameDelay - frameDuration));
        }
    }
    
    // When the loop ends (game over), show the game over screen
    gameOver();
}

/**
 * Process keyboard input
 * 
 * Gets input from the input handler and updates the snake's direction.
 * If no key is pressed, Direction::NONE is returned and we do nothing.
 */
void Game::processInput() {
    Direction newDirection = inputHandler_->getInput();
    if (newDirection != Direction::NONE) {
        snake_->setDirection(newDirection);
    }
}

/**
 * Update game state
 * 
 * This is where the game logic happens:
 * 1. Move the snake
 * 2. Check for collisions (wall or self)
 * 3. Handle food consumption (if snake ate food)
 * 
 * Order matters! We check collisions after moving but before growing.
 */
void Game::update() {
    snake_->move();
    checkCollisions();
    handleFoodConsumption();
}

/**
 * Render the current frame
 * 
 * Delegates all rendering to the renderer object.
 * This is Separation of Concerns - Game doesn't need to know
 * HOW to render, just WHAT to render.
 */
void Game::render() {
    renderer_->render(snake_->getBody(), food_->getPosition(), score_);
}

/**
 * Check for all collision types
 * 
 * Two types of collisions end the game:
 * 1. Wall collision: snake head goes out of bounds
 * 2. Self collision: snake head hits its own body
 * 
 * If either happens, we set isRunning_ to false, ending the game loop.
 * 
 * The "return" after setting isRunning_ = false is optional but good
 * practice - no point checking more conditions if we already know it's game over.
 */
void Game::checkCollisions() {
    const Position& head = snake_->getHead();
    
    // Check wall collision - did the snake hit the edge?
    if (!board_->isInBounds(head.x, head.y)) {
        isRunning_ = false;
        return;  // Exit early, no need to check more
    }
    
    // Check self collision - did the snake hit itself?
    if (snake_->checkSelfCollision()) {
        isRunning_ = false;
        return;
    }
}

/**
 * Handle food consumption
 * 
 * If the snake's head is on the food:
 * 1. Make the snake grow (it will grow on the next move)
 * 2. Increase the score by 10 points
 * 3. Spawn new food at a random location
 * 
 * This is called every frame, but food is only eaten occasionally.
 */
void Game::handleFoodConsumption() {
    if (food_->isEaten(snake_->getHead())) {
        snake_->grow();
        score_ += 10;
        food_->spawn(board_->getWidth(), board_->getHeight(), snake_->getBody());
    }
}

/**
 * Handle game over sequence
 * 
 * 1. Show the game over screen with final score
 * 2. Wait for any key press (poll every 100ms)
 * 3. Consume the key press to clear it
 * 4. Show the cursor again (cleanup)
 * 
 * Polling with sleep is more efficient than busy-waiting.
 * We check every 100ms instead of constantly checking thousands of times per second.
 */
void Game::gameOver() {
    renderer_->renderGameOver(score_);
    
    // Wait for any key press (non-blocking poll)
    while (!inputHandler_->hasInput()) {
        // Sleep for 100ms between checks (prevents busy-waiting)
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
    
    // Consume the key press so it doesn't leak to the terminal
    inputHandler_->getInput();
    
    // Restore cursor visibility
    renderer_->showCursor();
}

