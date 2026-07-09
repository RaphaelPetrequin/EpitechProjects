# Arcade Class Documentation

The `Arcade` class is the central component of the Arcade project. It is responsible for managing the core functionality of the arcade system, including:

- Loading game and graphical libraries.
- Running the main loop.
- Handling events.

Its main objective is to allow the user to play games on different graphical libraries and to switch between them in real time. The game and graphical libraries can be developed by other contributors who follow the provided guidelines.

## Key Responsibilities

### Event Handling
The `Arcade` class processes user inputs and system events. For more details, refer to the [Event System Documentation](./Event.md).

### Game Libraries
The `Arcade` class interacts with game libraries through the `IGame` interface. For more details, refer to the [Game Documentation](./Game.md).

### Graphical Libraries
The `Arcade` class interacts with graphical libraries through the `IGraphical` interface. For more details, refer to the [Graphical Documentation](./Graphical.md).

### Dynamic Library Loader
The `Arcade` class uses the `DLLoader` class to dynamically load game and graphical libraries. For more details, refer to the [DLLoader Class Documentation](./DLLoader.md).

## Notes
- The `Arcade` class assumes the presence of valid game and graphical libraries in the `lib/` directory.
- Ensure that the libraries conform to the expected interfaces (`IGame` and `IGraphical`) for proper functionality.
```