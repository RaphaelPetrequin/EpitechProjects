# Pacman Game Documentation

## 🟡 Overview

**Pacman** is a classic arcade game where you control Pacman, navigating a maze to collect all the dots while avoiding enemies. This implementation is part of the **Arcade** modular C++ gaming project, designed to work with various graphical backends (Ncurses, SFML, SDL2...).

---

## 🎮 How to Play

- Control Pacman using the arrow keys:
  - **UP arrow**: Move up
  - **DOWN arrow**: Move down
  - **LEFT arrow**: Move left
  - **RIGHT arrow**: Move right
- Eat all the dots to clear the level.
- Avoid being caught by the enemies!
- Press **SPACE** to restart the game after a game over.
- Your score increases each time you eat a dot.

---

## 🎯 Features

- Grid-based maze navigation with collectible dots.
- Enemy AI with random movement.
- Dynamic score tracking with the best score saved.
- Real-time gameplay with continuous map updates.

---

## 🧱 Project Structure

### Key Classes and Files

- **`Pacman.hpp`**: Defines the `Pacman` class, managing game logic, enemy movement, score tracking, and rendering.
- **`Pacman.cpp`**: Implements the core gameplay mechanics including movement, collisions, enemy AI, and map updates.
- **`Core.cpp`**: Interface for the Arcade engine to instantiate the game as a shared object.
- **`Makefile`**: Compiles the game into a dynamic shared library (`lib/arcade_pacman.so`) for Arcade runtime loading.

---

## ⚙️ Build Instructions

The Pacman game module is built by the main Makefile using `make`, `make re` or `make games`.
