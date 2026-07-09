# 🎮 Arcade Project

Welcome to **Arcade**, a modular arcade emulator written in C++!
This project is designed to support **multiple graphical libraries** and **multiple games**, making it easily extendable for new visuals or games — as long as they follow the provided interfaces.
Games and graphical libraries are also swapable on runtime it you feel like it.

## 🚀 How It Works

Arcade dynamically loads graphical libraries and games at runtime. You can plug and play different combinations based on your needs — **everything is hot-swappable**!

### 🎨 Provided Graphical Libraries:
- **SDL2**
- **SFML**
- **Ncurses**

### 🕹️ Included Games:
- 🐍 **Snake**
- 👻 **Pacman**
- 🌌 **SolarFox**
- 🐦 **Flappy Bird**

## 🧩 Plug-and-Play System

Any additional library or game can be added to the project in if it respects the provided interfaces. Just drop it into the appropriate folder, and you're good to go!

## ⚙️ Setup

We provide a setup script to install all required dependencies (like SDL2, SFML, etc.) to make your life easier.
Package manager supported are: apt, dnf, pacman, zypper

### 📦 To install dependencies:

```bash
./setup.sh
```

### ▶️ To run the Arcade:

```bash
./arcade ./lib/arcade_ncurses.so
```

The argument is the graphical library used to display the menu. You can swap it with arcade_sdl2.so or arcade_sfml.so too!
