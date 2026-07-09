The `IGame` interface defines the core structure and behavior that every game in the arcade must implement.

## Overview
The `IGame` interface serves as the foundation for creating games that can be integrated into the arcade system. 
It ensures that all games follow a consistent structure, making them easier to manage and interact with. 
The abstract `AGame` class adds additional elements that will be useful for creating your game *(using it is strongly recommended)*.

### Key Responsibilities:
- Define the initialization logic for the game.
- Handle the main game loop, including updates and rendering.
- Provide a mechanism to clean up resources when the game ends.
- Allow for advanced game-specific logic or features.

### Required Methods:
- `void initialize()`: Prepares the game for execution by setting up resources, loading assets, etc.
- `void update()`: Contains the logic to update the game state (e.g., player movement, collision detection).
- `void render()`: Handles rendering the game visuals to the screen.
- `void cleanup()`: Frees resources and performs any necessary cleanup when the game is terminated.
- Additional methods can be added to implement advanced functionality as needed.

### Source Code:
The source code for the `AGame` class and the `IGame` interface is located in the following directory:

- `AGame`: `include/core/game/AGame.hpp`
- `IGame`: `include/core/game/IGame.hpp`

These files define the foundational structure and functionality required for implementing games within the Arcade project. 
Developers should refer to these files to understand the base implementation and extend or customize the game logic as needed.


## How to Implement:
To create a new game, define a class that inherits from the `AGame` class. Ensure all required methods are implemented.

Example:
```cpp
class MyGame : public AGame
{
    public:
        void update(float elapsedTime) override
        {
            // Update game state
        }
        void handleEvent(std::vector<Event> gameEvents) override
        {
            // Handle all the events provided in the documentation/Event.md
        }
        void display(std::shared_ptr<IGraphical> graphicalEngine) override
        {
            // Render game visuals using the graphical engine explained in documentation/Graphical.md
        }
};
```

---

## Exposing the Game in `main.cpp`
Each game must expose a factory function in its `main.cpp` file to allow the arcade system to load and execute it. 
This function must be declared with `extern "C"` to ensure compatibility with the arcade's dynamic loading mechanism.

### Required Function:
The `getInstance` function is used to get a static instance of your game. Remember, this can be called multiple times, so store it properly to avoid segmentation faults.

```cpp
extern "C" IGame* getInstance()
{
    static std::unique_ptr<GameName> game;
    if (!game)
    {
        game = std::make_unique<GameName>();  // Replace with your game class
    }
    return game.release();
}
```

In order for the arcade to recognize your game, another function is needed: `GameName`. Without it, your game will not be loaded.

```cpp
extern "C" const char* GameName()
{
    return "Name of the Game";
}
```

By following this structure, developers can easily create and integrate new games into the arcade system.k