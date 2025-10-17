# Snake Game in C++

A classic snake game implementation in C++ with cross-platform support for Windows and macOS.

## Features

- Classic snake gameplay
- Cross-platform support (Windows and macOS)
- Smooth controls using WASD or Arrow keys
- Score tracking
- Clean, modular architecture following SOLID principles
- **Extensively commented for educational purposes** - perfect for learning C++!

## 📚 For Students

This project is **extensively commented** to help new C++ programmers learn. Every file includes detailed explanations of:
- C++ language features (smart pointers, lambdas, const correctness, etc.)
- Modern C++ best practices (C++11/14/17 features)
- Design patterns and architecture principles
- Platform-specific programming techniques
- Algorithms and data structures

**See [LEARNING_GUIDE.md](LEARNING_GUIDE.md)** for a comprehensive guide on how to study this codebase and what you can learn from each file.

## Prerequisites

- CMake 3.10 or higher
- C++17 compatible compiler:
  - **macOS**: Clang (comes with Xcode Command Line Tools)
  - **Windows**: MSVC (Visual Studio) or MinGW

### Installing Prerequisites

**macOS:**
```bash
# Install Xcode Command Line Tools
xcode-select --install

# Install CMake via Homebrew (if not already installed)
brew install cmake
```

**Windows:**
- Install [Visual Studio](https://visualstudio.microsoft.com/) with C++ development tools
- Or install [MinGW-w64](https://www.mingw-w64.org/)
- Install [CMake](https://cmake.org/download/)

## Building the Game

### macOS / Linux

```bash
# Create build directory
mkdir build
cd build

# Generate build files
cmake ..

# Build the project
cmake --build .

# Run the game
./SnakeGame
```

### Windows (Visual Studio)

```bash
# Create build directory
mkdir build
cd build

# Generate Visual Studio project files
cmake ..

# Build the project
cmake --build . --config Release

# Run the game
Release\SnakeGame.exe
```

### Windows (MinGW)

```bash
# Create build directory
mkdir build
cd build

# Generate MinGW Makefiles
cmake -G "MinGW Makefiles" ..

# Build the project
cmake --build .

# Run the game
SnakeGame.exe
```

## How to Play

### Controls
- **W** or **Up Arrow**: Move up
- **S** or **Down Arrow**: Move down
- **A** or **Left Arrow**: Move left
- **D** or **Right Arrow**: Move right
- **Q**: Quit game

### Objective
- Control the snake to eat food (*)
- Each food item increases your score by 10 points
- Avoid hitting the walls
- Avoid running into yourself
- Try to achieve the highest score!

### Game Elements
- **O**: Snake head
- **o**: Snake body
- **\***: Food

## Project Structure

```
SnakeGameCpp/
├── CMakeLists.txt          # Build configuration
├── README.md               # This file
├── include/                # Header files
│   ├── Board.h
│   ├── Direction.h
│   ├── Food.h
│   ├── Game.h
│   ├── InputHandler.h
│   ├── Position.h
│   ├── Renderer.h
│   └── Snake.h
└── src/                    # Source files
    ├── Board.cpp
    ├── Food.cpp
    ├── Game.cpp
    ├── InputHandler.cpp
    ├── Renderer.cpp
    ├── Snake.cpp
    └── main.cpp
```

## Architecture

The game follows clean code principles and is organized into modular components:

- **Game**: Main game loop and coordination
- **Snake**: Snake movement and collision detection
- **Food**: Food spawning and consumption
- **Board**: Game board boundaries
- **Renderer**: Cross-platform console rendering
- **InputHandler**: Cross-platform keyboard input

## Troubleshooting

### macOS
- If you get "command not found: cmake", install it via Homebrew: `brew install cmake`
- If the terminal doesn't respond to keypresses, try running in a different terminal application

### Windows
- Make sure to run in Command Prompt or PowerShell, not in PowerShell ISE
- If arrow keys don't work, try using WASD keys instead
- Ensure your console supports the required character set

## Future Enhancements

Possible improvements for the future:
- High score persistence
- Multiple difficulty levels
- Special food items with different effects
- Sound effects
- Color support
- Menu system

## License

This project is open source and available for educational purposes.

