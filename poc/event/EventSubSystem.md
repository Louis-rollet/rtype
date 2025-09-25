# Documentation of the `Event` Class

## Description

The `Event` class is an event subsystem designed to handle the registration, queuing, and execution of events identified by unique UIDs. It is implemented as a Singleton to ensure a single global instance exists.

## Main Features

1. **Event Registration**: Associates UIDs with handlers (functions to execute).
2. **Queueing Events**: Adds UIDs to a queue for later execution.
3. **Executing the Queue**: Executes the event handlers in FIFO order.

---

## Method Details

### `static Event &getInstance()`

- **Description**: Retrieves the unique instance of the class.
- **Return**: A reference to the unique `Event` instance.
- **Usage**:
  ```cpp
  Event &eventManager = Event::getInstance();
  ```

---

### `int registerEvent(std::uint32_t uid, std::function<void()> handler)`

- **Description**: Registers an event identified by `uid` with an associated handler.
- **Parameters**:
  - `uid`: The unique identifier of the event.
  - `handler`: A lambda function or regular function to execute.
- **Return**:
  - `0`: Success.
  - `-1`: The UID is already registered.
- **Example**:
  ```cpp
  eventManager.registerEvent(1, []() {
      std::cout << "Event 1 triggered!" << std::endl;
  });
  ```

---

### `int addToQueue(std::uint32_t uid)`

- **Description**: Adds a UID to the queue of events to execute.
- **Parameters**:
  - `uid`: The unique identifier of the event.
- **Return**:
  - `0`: Success.
- **Example**:
  ```cpp
  eventManager.addToQueue(1);
  ```

---

### `int executeEventQueue()`

- **Description**: Executes the event handlers in the queue in FIFO order.
- **Return**:
  - `0`: All events were successfully executed.
  - `-1`: One or more UIDs were not found in the registry.
- **Example**:
  ```cpp
  if (eventManager.executeEventQueue() != 0) {
      std::cerr << "Error executing the queue." << std::endl;
  }
  ```

---

## Usage Example

```cpp
#include "EventSubSystem.cpp"

int main() {
    Event &eventManager = Event::getInstance();

    // Register events
    eventManager.registerEvent(1, []() {
        std::cout << "Hello from Event 1!" << std::endl;
    });
    eventManager.registerEvent(2, []() {
        std::cout << "Hello from Event 2!" << std::endl;
    });

    // Add events to the queue
    eventManager.addToQueue(1);
    eventManager.addToQueue(2);

    // Execute the queue
    eventManager.executeEventQueue();

    return 0;
}
```

---

## Private Attributes

- `std::map<std::uint32_t, std::function<void()>> _events`
  - A registry associating each UID with a handler.

- `std::queue<std::uint32_t> _eventQueue`
  - FIFO queue for executing events.

---

## Notes

- This class is non-copyable to avoid duplication of state.
- Handlers must be thread-safe if used in a multi-threaded context.
