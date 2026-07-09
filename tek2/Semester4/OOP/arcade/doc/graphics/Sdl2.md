# SDL2 Graphical Library Documentation

## 📊 Overview

**SDL2** is a custom graphical library implemented for the Arcade project, using the SDL2 framework to render modern, windowed graphics. It provides a user-friendly interface for displaying game elements, managing input, and presenting scores and titles. The library is compiled into a shared object (`lib/arcade_sdl2.so`) and can be dynamically loaded by the Arcade engine.

---

## 🎮 Features

- **Windowed Graphics**: Utilizes SDL2 to render smooth, pixel-based visuals in a dedicated window.
- **Modular Drawing**: Offers methods to render the game map, grid, UI panels, and game-over overlays.
- **Text Rendering**: Supports TrueType font rendering via SDL2_ttf for drawing scores, titles, and messages.
- **Input Handling**: Integrates SDL2 input system to support keyboard controls and interactions.
- **Scoreboard Support**: Displays real-time scores and high score lists within a dedicated side panel.

---

## 🧱 Project Structure

### Key Classes and Files

- **`Sdl2.hpp`**: Declares the `Sdl2` class, which implements the `IGraphical` interface and defines graphical methods.
- **`Sdl2.cpp`**: Implements core rendering logic, including map drawing, overlays, and utility functions for text rendering.
- **`Makefile`**: Builds the SDL2 graphical library into a shared object (`lib/arcade_sdl2.so`), ready for runtime use by the Arcade engine.

---

## ⚙️ Build Instructions

The Sdl2 graphical module is built by the main Makefile using `make`, `make re` or `make graphicals`.

---

## 🛠️ Integration with Arcade

Once compiled, the `lib/arcade_sdl2.so` shared object can be loaded dynamically by the Arcade engine. This allows any game using the Arcade framework to benefit from modern windowed rendering and text support using the SDL2 library.
