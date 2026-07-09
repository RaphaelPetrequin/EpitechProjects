# Ncurses Graphical Library Documentation

## 📊 Overview

**Ncurses** is a custom graphical library designed to provide terminal-based graphics for the Arcade project. It uses the Ncurses library to create a graphical interface for rendering and handling input in C++ games. This library will be compiled into a shared object (`lib/arcade_ncurses.so`) and can be dynamically loaded by the Arcade engine.

---

## 🎮 Features

- **Terminal-based Rendering**: Utilizes Ncurses to render text-based graphics and interfaces in the terminal.
- **Customizable UI**: The library allows for personalized graphical elements like windows, menus, and game environments.
- **Input Handling**: Processes player inputs from the keyboard (arrows, special keys, etc.) to control game actions.
- **Game Display**: Renders real-time updates, including player movements, score tracking, and obstacles.

---

## 🧱 Project Structure

### Key Classes and Files

- **`Ncurses.hpp`**: Defines the `Ncurses` class, which handles the initialization, rendering, and input handling for the graphical interface.
- **`Ncurses.cpp`**: Implements the Ncurses graphical functionality, including methods for drawing the game environment, rendering text, and capturing user input.
- **`Makefile`**: Compiles the Ncurses graphical library into a shared object (`lib/arcade_ncurses.so`), which can be loaded by the Arcade engine at runtime.

---

## ⚙️ Build Instructions

The Ncurses graphical module is built by the main Makefile using `make`, `make re` or `make gaphicals`.

---

## 🛠️ Integration with Arcade

Once compiled, the `lib/arcade_ncurses.so` shared object can be dynamically loaded by the Arcade engine, enabling any game that uses the Arcade framework to use the custom Ncurses graphical library for rendering and input handling.
