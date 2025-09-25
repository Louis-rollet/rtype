# Graphical Poc with SFML

## Introduction

This is a POC for the SFML sub-system of the engine. It will be called when a component has a graphical representation (like drawable)

It will also take into account sound subsystems and the input subsystem that are all working on sfml directly.

## Main function of the POC

```c++
void pre_update();
```

It will refrsh the window to black.

```c++
void post_update(int delta);
```

It will show the window with the new frame. And add delta time to the local clock.

```c++
void update(int delta, BBOC::Actor &actor, BBOC::Component &component);
```

it will update the sprites postition and draw it on the window.

