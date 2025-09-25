# InputSubSystem Documentation

## Overview
The `InputSubSystem` is a singleton class that facilitates input handling for keyboard events in a modular and extendable way. It allows you to bind specific functions to keyboard keys and execute those functions whenever the associated key is pressed.

## Features
- Singleton design pattern to ensure a single instance of the input system.
- Ability to bind multiple functions to specific keyboard keys.
- Modular and extensible design for easy integration with other subsystems.

## Class Definition

### Header
```cpp
#include <SFML/Window.hpp>
#include <iostream>
#include <vector>
#include <map>
#include <functional>
```

### Class Declaration
```cpp
class Input {
public:
    Input(const Input &) = delete;
    Input &operator=(const Input &) = delete;

    static Input &getInstance();
    ~Input() = default;

    void addKeyFunction(const std::vector<sf::Keyboard::Key> &keys, const std::vector<std::function<void()>> &functions);
    void keyPressed(const sf::Keyboard::Key &key);

private:
    Input() = default;

    using KeyList = std::vector<sf::Keyboard::Key>;
    using FunctionList = std::vector<std::function<void()>>;

    std::vector<std::pair<KeyList, FunctionList>> keyFunctionTable;
};
```

## Public Methods

### `getInstance()`
- **Description**: Returns the singleton instance of the `Input` class.
- **Usage**:
  ```cpp
  Input &input = Input::getInstance();
  ```
- **Notes**: Copy constructor and assignment operator are deleted to enforce the singleton pattern.

### `addKeyFunction(const std::vector<sf::Keyboard::Key> &keys, const std::vector<std::function<void()>> &functions)`
- **Description**: Adds a set of key-function bindings to the input system.
- **Parameters**:
  - `keys`: A vector of `sf::Keyboard::Key` objects to bind functions to.
  - `functions`: A vector of `std::function<void()>` objects to be executed when the corresponding key is pressed.
- **Example**:
  ```cpp
  input.addKeyFunction({sf::Keyboard::A, sf::Keyboard::B}, {[]() { std::cout << "A pressed\n"; }, []() { std::cout << "B pressed\n"; }});
  ```

### `keyPressed(const sf::Keyboard::Key &key)`
- **Description**: Checks if the pressed key is in the binding table and executes all associated functions.
- **Parameters**:
  - `key`: The `sf::Keyboard::Key` that was pressed.
- **Example**:
  ```cpp
  input.keyPressed(sf::Keyboard::A);
  ```
  This will execute all functions bound to the `A` key.

## Private Members

### `keyFunctionTable`
- **Type**: `std::vector<std::pair<KeyList, FunctionList>>`
- **Description**: Stores key-function mappings. Each pair contains:
  - A list of keys (`KeyList`).
  - A list of functions (`FunctionList`) to execute when any key in the list is pressed.

## Usage Example
```cpp
#include "InputSubSystem.hpp"

void onKeyA() {
    std::cout << "Key A was pressed!" << std::endl;
}

void onKeyB() {
    std::cout << "Key B was pressed!" << std::endl;
}

int main() {
    Input &input = Input::getInstance();

    // Add key-function mappings
    input.addKeyFunction({sf::Keyboard::A}, {onKeyA});
    input.addKeyFunction({sf::Keyboard::B}, {onKeyB});

    // Simulate key press events
    input.keyPressed(sf::Keyboard::A); // Outputs: Key A was pressed!
    input.keyPressed(sf::Keyboard::B); // Outputs: Key B was pressed!

    return 0;
}
```

## Notes
- This system is built on SFML and depends on the `sf::Keyboard::Key` enumeration for key inputs.
- Ensure SFML is properly linked to your project when using the `InputSubSystem`.

## Limitations
- The current implementation does not support runtime removal of key-function bindings.
- It does not differentiate between repeated key presses and initial key presses.

## Future Enhancements
- Add functionality for removing or modifying key-function bindings.
- Improve handling of key press events to differentiate between single and repeated presses.
- Support for additional input devices (e.g., mouse, gamepads).
