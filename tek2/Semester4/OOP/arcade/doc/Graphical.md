The `IGraphical` interface defines the core structure and behavior that every graphical library in the arcade must implement.

## Overview
The `IGraphical` interface serves as the foundation for creating graphical libraries that can be integrated into the arcade system.  
It ensures that all graphical libraries follow a consistent structure, making them easier to manage and interact with.

### Key Responsibilities:
- Handle rendering of game visuals.
- Provide a mechanism to clear the screen.
- Capture and return user input events.
- Render game-specific elements such as maps and titles.

### Required Methods:
- `void render()`: Handles rendering the current frame to the screen.
- `void clear()`: Clears the screen in preparation for the next frame.
- `std::vector<Event> getEvents()`: Captures and returns a list of user input events.
- `void drawMap(const std::vector<std::vector<MapCell>> &cellMap)`: Renders the game map based on the provided `MapCell` data.
- `void drawTitle(const std::string &title)`: Displays the game title on the screen.

### Source Code:
The source code for the `IGraphical` interface is located in the following directory:

- `IGraphical`: `include/core/graphical/IGraphical.hpp`

This file defines the foundational structure and functionality required for implementing graphical libraries within the Arcade project.  
Developers should refer to this file to understand the base implementation and extend or customize the graphical logic as needed.

## How to Implement:
To create a new graphical library, define a class that inherits from the `IGraphical` interface. Ensure all required methods are implemented.

Example:
```cpp
class MyGraphical : public IGraphical
{
    public:
        void render() override
        {
            // Render the current frame
        }
        void clear() override
        {
            // Clear the screen
        }
        std::vector<Event> getEvents() override
        {
            // Capture and return user input events
            return {};
        }
        void drawMap(const std::vector<std::vector<MapCell>> &cellMap) override
        {
            // Render the game map
        }
        void drawTitle(const std::string &title) override
        {
            // Display the game title
        }
};
```

---

## Exposing the Graphical Library in `main.cpp`
Each graphical library must expose a factory function in its `main.cpp` file to allow the arcade system to load and execute it.  
This function must be declared with `extern "C"` to ensure compatibility with the arcade's dynamic loading mechanism.

### Required Function:
The `getInstance` function is used to get a static instance of your graphical library. Remember, this can be called multiple times, so store it properly to avoid segmentation faults.

```cpp
extern "C" IGraphical* getInstance()
{
    static std::unique_ptr<MyGraphical> graphical;
    if (!graphical)
    {
        graphical = std::make_unique<MyGraphical>();
    }
    return graphical.release();
}
```

In order for the arcade to recognize your graphical library, another function is needed: `GraphicalName`. Without it, your library will not be loaded.

```cpp
extern "C" const char* GraphicalName()
{
    return "Name of the Graphical Library";
}
```

By following this structure, developers can easily create and integrate new graphical libraries into the arcade system.  