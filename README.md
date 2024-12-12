# TDP005 Game Project

A 2D action game built with SFML where players fight enemies, level up, and upgrade their abilities.

## Overview

This is a top-down 2D game where players navigate through levels, fight enemies, gain experience points, and unlock upgrades. The game features:

- Player movement and combat system
- Enemy logic and spawning mechanics
- Experience and leveling system
- Upgrade mechanics
- Multiple game states (Menu, Pause, Game, etc.)

## Prerequisites

- C++ compiler (g++ using C++ 17)
- SFML 2.6.1 or higher
- CMake 3.10 or higher (optional)

## Building the Project

### Pure Makefile

```bash
cd game
make
```
### Cmake
```bash
cd game
mkdir build
cd build
cmake ..
make
```

## Playing the game

Assets path are relative to game root directory, meaning `TDP005/game/`. Make sure you run the game from this folder.

For cmake run using `./build/bin/game`, for normal Makefile run using `./bin/game.out`.

## Controls

- WASD or Arrow Keys: Move player
- Escape/P: Pause game
- Left mouse button: Shoot
- Space: Attack

Menus can be navigated using Arrow Keys + Enter or mouse.

## Project structure

- `assets/`: Game assets such as sprites and fonts.
- `bin/`- Binary files for build.
- `levels/`: Level files, ASCII files representing tiles.
- `src/`: Header and C++ files.
    - `include/`: Header files.
    - `src/`: Source files.
- `CMakeLists.txt`: Cmake build configuration.
- `Makefile`: Makefile build configuration.

## Authors
- Mattias Ajander, mataj513@student.liu.se
- Joakim Engström, joaen574@student.liu.se
- Alve Källberg, alvka474@student.liu.se
- Casper Sävhammar, casav929@student.liu.se
