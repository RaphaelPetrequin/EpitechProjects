# Raytracer

A modular, extensible progressive raytracer engigne using written from scratch in C++ with support for runtime plugins, multiple image output formats, and display backends.

## Features

- Custom and precise scenes files though a built-in C++ TOML parser
- Modular architecture with support for dynamically loaded plugins (.so files):
  - **Primitives:** Sphere, Plane, Cube, Cylinder (Can be infinite), Cone, Triangle
  - **Materials:** Lambertian, Metal, Dielectric, Light
- Scene description via a human-readable **TOML** file
- **Runtime plugin loading** using shared object (`.so`) files
- Support for multiple **display backends**:
  - **SDL2**
  - **SFML**
  - **OpenGL**
- Output images in multiple formats (the last rendered image):
  - `.ppm`
  - `.jpg`
  - `.png`
- CLI interface with argument parsing
- Cross-platform CMake project
- Progressive rendering and antialiasing through supersampling
- Different types of colorable lights
  - Difuse light
  - Primitives multi-directional light sources
- Advanced camera setting such as FOV and focus distance/blurr
- Reflections and Refractions on rays depending on the hit material
- Optimization through multithreading

## Setup & Build Instructions

```bash
# Clone and set up dependencies
./setup.sh

# Build the project
make

./raytracer <SCENE_FILE> ...
```

## USAGE

```
./raytracer <SCENE_FILE> [-m mode] [-o outputFormat] [-f outputFile]
    SCENE_FILE: scene configuration
    mode: optional display mode, sfml per default (sfml, sdl2)
    format: optional output format, ppm per default (ppm, png, jpg)
    file: optional output file, temp.[format] per default
```

## Makefile rules

- make : Create the build folder, build the project and move the executable to the root
- make clean : Delete the build folder
- make fclean : Delete the build folder and the binary
- make re : Delete and rebuild the whole project
