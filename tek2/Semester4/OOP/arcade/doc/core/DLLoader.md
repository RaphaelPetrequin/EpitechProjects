# DLLoader

A template-based dynamic library loader for managing shared libraries and creating object instances.

## Overview

The `DLLoader` class simplifies dynamic library handling by abstracting `dlopen`, `dlsym`, and `dlclose`. It supports loading libraries, retrieving symbols, and creating instances of objects.

### Key Responsibilities:
- Load shared libraries.
- Retrieve symbols (functions/variables).
- Create object instances via factory functions.
- Manage library lifecycle and cleanup.

## Template Parameter:
- `T`: The object type created by the loader. Requires a factory function in the library returning a `T*`.

## Public Methods:
- `DLLoader(const std::string& libPath)`: Loads the library. Throws `std::runtime_error` if loading fails.
- `~DLLoader()`: Closes the library if open.
- `T* getInstance(const std::string& symbol = "getInstance")`: Creates a `T` instance. Throws `std::runtime_error` if the symbol is missing or creation fails.
- `std::string getName(const std::string& symbol)`: Retrieves a string from the library. Throws `std::runtime_error` if the symbol is missing.

## Error Handling:
- **Library Load Failure**: Throws `std::runtime_error`.
- **Missing Symbol**: Throws `std::runtime_error`.
- **Instance Creation Failure**: Throws `std::runtime_error`.

## Notes:
- Default factory function name: `getInstance` (can be overridden).
- `getName` assumes the symbol corresponds to a function returning `const char*`.
- Caller is responsible for cleaning up created instances.
- For usage, refer to `Arcade.cpp`.
