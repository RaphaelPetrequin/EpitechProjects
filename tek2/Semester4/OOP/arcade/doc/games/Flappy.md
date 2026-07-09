# Flappy Game Documentation

## 🐤 Overview

**Flappy** is a simple side-scrolling game where you control a bird trying to fly between sets of pipes without hitting them. The game is inspired by the classic Flappy Bird and is part of the **Arcade** project, a modular C++ gaming platform.

---

## 🎮 How to Play

- The bird automatically falls due to gravity.
- Press the **UP arrow** to make the bird jump upward.
- The goal is to **dodge the pipes** scrolling from right to left.
- Every set of pipes you successfully pass **increases your score**.
- If the bird hits a pipe or goes off-screen vertically, the game is over.
- After a game over, press **SPACE** to restart.

---

## 🎯 Features

- Smooth vertical movement with gravity and jumping.
- Randomly generated pipes with dynamic gaps.
- Live score display and best score saving.

---

## 🧱 Project Structure


### Key Classes and Files

- **`Flappy.hpp`**: Contains the `Flappy` class definition, including game logic methods.
- **`Flappy.cpp`**: Implements movement, spawning, collision handling, and rendering logic.
- **`Core.cpp`**: Provides the interface for Arcade to instantiate the game.
- **`Makefile`**: Compiles the game into a dynamic shared object (`lib/arcade_flappy.so`) to be loaded by the Arcade engine.

---

## ⚙️ Build Instructions

The Flappy game module is built by the main Makefile using `make`, `make re` or `make games`.