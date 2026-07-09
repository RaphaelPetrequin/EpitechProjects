# The Plazza

## Overview
The Plazza is a project developed as part of the Epitech curriculum. It simulates a pizza delivery system using multithreading and inter-process communication.

## Features
- **Multithreading**: Efficient handling of multiple orders simultaneously.
- **Inter-process Communication**: Seamless communication between different components.
- **Customizable Settings**: Configure cooking time, number of cooks, and ingredient refill time.


## Installation
1. Clone the repository:
    ```bash
    git clone https://github.com/yourusername/theplazza.git
    ```
## Building
To build the project, simply run:
```bash
make
```
The executable `plazza` will be created in the project root.

## Usage
Run the program with the following syntax:
```bash
./plazza <cooking_time_multiplier> <cooks_per_kitchen> <refill_time_ms>
```
- `cooking_time_multiplier (float)`: Multiplier for pizza cooking times (must be > 0).
- `cooks_per_kitchen (uint)`: Number of cook threads per kitchen (must be > 0).
- `refill_time_ms (uint)`: Time in milliseconds for ingredient stock refill (must be > 0).

Example:
```bash
./plazza 2 5 1000
```

## Running the GUI (Bonus)
To use the graphical interface, ensure you have Python 3 and the required dependencies (`ttkbootstrap`, `Pillow`). Then run:
```bash
python3 bonus/gui.py
```

### Order Format
Orders must follow this strict format:
- **TYPE**: Pizza name (e.g., regina, margarita, americana, fantasia, special)
- **SIZE**: S | M | L | XL | XXL
- **QUANTITY**: Number of pizzas (e.g., x2)

Example:
```bash
regina XXL x2; fantasia M x3
```

### Pizza Types
- **Margarita**: Dough, tomato, gruyere (1 sec * multiplier)
- **Regina**: Dough, tomato, gruyere, ham, mushrooms (2 sec * multiplier)
- **Americana**: Dough, tomato, gruyere, steak (2 sec * multiplier)
- **Fantasia**: Dough, tomato, eggplant, goat cheese, chief love (4 sec * multiplier)
- **Special**: Dough, chief sauce, chief love (5 sec * multiplier)

## Project Structure
- **src/**: Source code files.
- **src/IPC**: Contains classes and utilities for inter-process communication.
- **src/Kitchen**: Implements the kitchen logic, including cooking and ingredient management.
- **src/Pizza**: Defines pizza-related classes, including pizza types and the factory for creating pizzas.
- **src/Reception**: Handles order reception and dispatching to kitchens.
- **src/Thread**: Provides threading utilities such as mutexes, thread management, and safe queues.
- **src/Utils**: Miscellaneous helper functions and utilities.
- **bonus/**: Contains the Python-based graphical user interface and additional features.
- **Makefile**: Build instructions.

## Bonuses
### Graphical User Interface (GUI)
A Python-based GUI is provided in the `bonus/` directory. It allows users to configure kitchen parameters, place orders visually, and view logs in real-time. The GUI uses `ttkbootstrap` and `Pillow` for a modern look and pizza images.

### Easily Extensible Pizza System
The pizza creation logic is abstracted via a factory, making it easy to add new pizza types.

### Order Cart & Pricing
The GUI supports a cart system with dynamic pricing based on pizza size and quantity.
