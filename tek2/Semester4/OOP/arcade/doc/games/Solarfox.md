# Solarfox Game Documentation

## 🌞 Overview

**Solarfox** is a dynamic space-themed arcade shooter where the player must collect obstacles while avoiding and countering enemy fire. It's part of the **Arcade** project, a modular C++ gaming platform supporting multiple graphical backends (Ncurses, SFML, SDL2...).

---

## 🎮 How to Play

- Move your ship using the arrow keys:
  - **UP arrow**: Move up
  - **DOWN arrow**: Move down
  - **LEFT arrow**: Move left
  - **RIGHT arrow**: Move right
- Press **SPACE** to shoot a projectile forward.
- Press **SPACE** after a game over to restart.
- Press **COMMA** to go faster!
- Avoid enemy projectiles and try to destroy all obstacles to win.
- Destroying projectiles or obstacles gives you points.

---

## 🎯 Features

- Grid-based directional movement with obstacle collection goals.
- Shooting mechanic with enemy and player projectiles.
- Four-directional enemy AI with periodic shooting.
- Dynamic map updates and colorful visuals.
- Live score tracking and persistent best score saving.

---

## 🧱 Project Structure

### Key Classes and Files

- **`Solarfox.hpp`**: Defines the `Solarfox` class, managing all game logic, state, and rendering functions.
- **`Solarfox.cpp`**: Implements core game mechanics: movement, collision, map updates, and event handling.
- **`Core.cpp`**: Interface for the Arcade engine to instantiate the game as a shared object.
- **`Makefile`**: Compiles the game into a dynamic shared library (`lib/arcade_solarfox.so`) for Arcade runtime loading.

---

## ⚙️ Build Instructions

The Solarfox game module is built by the main Makefile using `make`, `make re` or `make games`.
