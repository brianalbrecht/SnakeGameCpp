# Architecture Overview

## Design Principles

This Snake Game implementation follows clean code principles and SOLID design patterns:

### Single Responsibility Principle (SRP)
Each class has one well-defined responsibility:
- **Game**: Orchestrates the game loop and coordinates between components
- **Snake**: Manages snake state, movement, and collision detection
- **Food**: Handles food spawning and consumption logic
- **Board**: Maintains game board boundaries
- **Renderer**: Handles all visual output
- **InputHandler**: Manages keyboard input across platforms

### Don't Repeat Yourself (DRY)
- Platform-specific code is isolated using preprocessor directives
- Common data structures (Position, Direction) are defined once and reused
- Rendering and input logic are centralized in dedicated classes

### Modularity and Separation of Concerns
The codebase is organized into clear layers:
1. **Data Structures** (`Position.h`, `Direction.h`): Simple types used throughout
2. **Game Logic** (`Snake`, `Food`, `Board`): Pure game mechanics
3. **I/O Layer** (`Renderer`, `InputHandler`): Platform-specific I/O
4. **Coordination** (`Game`): Ties everything together

## Class Responsibilities

### Game Class
```cpp
Responsibilities:
- Main game loop execution
- Frame rate management
- Coordination between all components
- Game state management (running/game over)
```

### Snake Class
```cpp
Responsibilities:
- Snake body position management
- Movement logic
- Growth mechanics
- Self-collision detection
- Direction validation (preventing 180° turns)
```

### Food Class
```cpp
Responsibilities:
- Random food placement
- Ensuring food doesn't spawn on snake
- Food consumption detection
```

### Board Class
```cpp
Responsibilities:
- Game board dimensions
- Boundary validation
```

### Renderer Class
```cpp
Responsibilities:
- Console clearing and drawing
- Cross-platform screen management
- Cursor visibility control
- Game over screen rendering
```

### InputHandler Class
```cpp
Responsibilities:
- Non-blocking keyboard input
- Cross-platform input handling
- Key mapping (WASD, Arrow keys)
```

## Cross-Platform Strategy

The game supports both Windows and macOS through conditional compilation:

### Preprocessor Directives
- `WINDOWS_PLATFORM`: Set by CMake on Windows
- `MACOS_PLATFORM`: Set by CMake on macOS

### Platform-Specific Code Locations
1. **Renderer.cpp**: Console manipulation APIs differ
   - Windows: Uses Win32 Console API (`SetConsoleCursorPosition`, etc.)
   - Unix/Mac: Uses ANSI escape codes

2. **InputHandler.cpp**: Keyboard input APIs differ
   - Windows: Uses `_kbhit()` and `_getch()` from `<conio.h>`
   - Unix/Mac: Uses `termios` and `fcntl` for non-blocking input

## Data Flow

```
User Input → InputHandler → Game → Snake (movement)
                                  ↓
                            Check Collisions
                                  ↓
                         Update Food if eaten
                                  ↓
                         Renderer (display)
```

## Build System

**CMake** is used for cross-platform builds:
- Detects platform automatically
- Sets appropriate compiler definitions
- Manages include directories
- Links platform-specific libraries

## Testing Considerations

The modular design makes the code highly testable:
- **Snake** logic can be tested without any I/O
- **Food** spawning can be tested with mock snake positions
- **Board** boundary checks are pure functions
- **Game** coordination can be tested with mock components

## Performance Characteristics

- **Time Complexity**: O(n) per frame, where n is snake length
- **Space Complexity**: O(n) for snake body storage
- **Frame Rate**: Configurable, defaults to 10 FPS for playable speed
- **Memory**: Minimal allocation after initialization

## Future Extensibility

The architecture supports easy extensions:
1. **New Game Modes**: Inherit from Game class
2. **Different Renderers**: Implement Renderer interface (e.g., GUI version)
3. **AI Players**: Replace InputHandler with AI decision maker
4. **Network Play**: Add network layer between InputHandler and Game
5. **High Scores**: Add persistence layer to Game class

## Code Quality Metrics

- **File Size**: All files under 200 lines (following user guidelines)
- **Function Size**: Most functions under 20 lines
- **Cyclomatic Complexity**: Low, with clear single paths through functions
- **Coupling**: Minimal, components interact through clear interfaces
- **Cohesion**: High, each class has related functionality

