# SFML Graphical Library Documentation

## 📊 Overview

**SFML** is a custom graphical library developed for the Arcade project, leveraging the SFML framework. It provides a modern, windowed interface to render game visuals, display scores and titles, and handle player inputs. The library is compiled into a shared object (`lib/arcade_sfml.so`) and can be dynamically loaded by the Arcade engine.

---

## 🎮 Features

- **Modern Windowed Rendering**: Utilizes SFML to render colorful, scalable graphics in a dedicated 800x600 window.
- **Custom Grid System**: Prebuilt 40x40 map grid with colored cell rendering based on game state.
- **Overlay Support**: Draws UI components such as score panels, best score list, and game over messages.
- **Text Rendering**: Integrates TrueType font rendering for displaying game titles and scores.
- **Keyboard Input Handling**: Captures player inputs for real-time interactions using the SFML input system.

---

## 🧱 Project Structure

### Key Classes and Files

- **`Sfml.hpp`**: Declares the `Sfml` class, which implements the `IGraphical` interface and defines methods for rendering and input management.
- **`Sfml.cpp`**: Implements the rendering logic, map drawing, UI elements, and input handling with SFML.
- **`Makefile`**: Compiles the SFML graphical module into a shared object (`lib/arcade_sfml.so`) using the SFML libraries.

---

## ⚙️ Build Instructions

The Sfml graphical module is built by the main Makefile using `make`, `make re` or `make graphicals`.

---

## 🛠️ Integration with Arcade

Once compiled, the `lib/arcade_sfml.so` library can be dynamically loaded by the Arcade engine at runtime. It supports seamless graphical rendering and input interaction for any game implemented within the Arcade framework, offering a polished and responsive visual experience.
