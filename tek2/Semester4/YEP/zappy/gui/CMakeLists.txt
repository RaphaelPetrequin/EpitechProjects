cmake_minimum_required(VERSION 3.10)

project(zappy_gui)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

set(CMAKE_CXX_FLAGS_RELEASE "-O3 -march=native -DNDEBUG -g")
set(CMAKE_BUILD_TYPE Release)

# Source files
set(SOURCES
    src/Main.cpp
    src/GameState.cpp
    src/Interpreter.cpp
    src/Mediator.cpp
    src/NetworkClient.cpp
    src/Player.cpp
    src/Egg.cpp
    src/Tile.cpp
    src/Renderer.cpp
    src/Animation.cpp
)

set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -rdynamic")

add_executable(zappy_gui ${SOURCES})

# Include directories
target_include_directories(zappy_gui PRIVATE
    ${PROJECT_SOURCE_DIR}/src
    ${PROJECT_SOURCE_DIR}/include
)

# Find Raylib package
find_package(raylib REQUIRED)

# Link libraries
target_link_libraries(zappy_gui
    raylib
    m
    pthread
    dl
    rt
    X11
)