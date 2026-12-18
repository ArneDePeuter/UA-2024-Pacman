# Pac-Man

Pac-Man in C++17, made for the Advanced Programming course at the University of Antwerp. The ghosts hunt the player using A* pathfinding.

The project is split in two:

- `pacmanLogic`: the game logic as a standalone shared library, with no dependency on any graphics library.
- `pacmanSfml`: the SFML front end that renders the game and handles input, built on top of that library.

The design uses smart pointers for memory management and the Observer and Model-View-Controller patterns to keep the logic and rendering separate.

## Building

Requires CMake 3.26 or newer and SFML 2. Install the logic library first, then build the front end against the same install folder:

```bash
cmake -S pacmanLogic -B build/logic -DCMAKE_INSTALL_PREFIX=$PWD/install
cmake --build build/logic && cmake --install build/logic
cmake -S pacmanSfml -B build/sfml -DCMAKE_INSTALL_PREFIX=$PWD/install
cmake --build build/sfml
```
