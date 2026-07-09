# Snake Game Documentation

## 🐍 Overview

**Snake** is a classic arcade-style game where you control a growing snake that eats apples and avoids collisions. This implementation is part of the **Arcade** modular C++ gaming project, designed to work with multiple graphical backends (Ncurses, SFML, SDL2...).

---

## 🎮 How to Play

- Control the snake using the arrow keys:
  - **UP arrow**: Move up
  - **DOWN arrow**: Move down
  - **LEFT arrow**: Move left
  - **RIGHT arrow**: Move right
- The snake grows each time it eats an apple.
- Avoid running into walls or into your own tail.
- Press **SPACE** to restart the game after a game over.
- The longer you survive and the more apples you eat, the higher your **score**.

---

## 🎯 Features

- Smooth, grid-based movement with four-directional input.
- Random apple spawning while avoiding collisions with the snake.
- Real-time game updates based on elapsed time.
- Live score and persistent best score tracking.

---

## 🧱 Project Structure

### Key Classes and Files

- **`Snake.hpp`**: Header for the `Snake` class, defining all logic, state variables, and game functions.
- **`Snake.cpp`**: Implementation of movement, apple spawning, collision detection, and rendering logic.
- **`Core.cpp`**: Entry point used by the Arcade engine to create and manage a Snake instance.
- **`Makefile`**: Builds the `lib/arcade_snake.so` shared library to be dynamically loaded by the Arcade engine.

---

## ⚙️ Build Instructions

The Snake game module is built by the main Makefile using `make`, `make re` or `make games`.
