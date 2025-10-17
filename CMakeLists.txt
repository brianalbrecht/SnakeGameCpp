cmake_minimum_required(VERSION 3.10)
project(SnakeGame VERSION 1.0 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Source files
set(SOURCES
    src/main.cpp
    src/Game.cpp
    src/Snake.cpp
    src/Food.cpp
    src/Board.cpp
    src/Renderer.cpp
    src/InputHandler.cpp
)

# Header files
set(HEADERS
    include/Game.h
    include/Snake.h
    include/Food.h
    include/Board.h
    include/Renderer.h
    include/InputHandler.h
    include/Position.h
    include/Direction.h
)

# Include directories
include_directories(${PROJECT_SOURCE_DIR}/include)

# Create executable
add_executable(SnakeGame ${SOURCES} ${HEADERS})

# Platform-specific settings
if(WIN32)
    # Windows specific settings
    target_compile_definitions(SnakeGame PRIVATE WINDOWS_PLATFORM)
elseif(APPLE)
    # macOS specific settings
    target_compile_definitions(SnakeGame PRIVATE MACOS_PLATFORM)
endif()

# Compiler warnings
if(MSVC)
    target_compile_options(SnakeGame PRIVATE /W4)
else()
    target_compile_options(SnakeGame PRIVATE -Wall -Wextra -Wpedantic)
endif()

