# SciGame

This is a small, educational game engine that allows for working with tile-based
graphics. The game engine is written using OpenGL.

## Plans
1. Integration of Lua for handling game logic is planned.
2. Support for rendering via batches and instances is also planned.
3. Animations
4. World generator

## Already present in the project
1. Batch rendering
2. Chunks and tiles
3. Textures

## Requirements

1. OpenGL 3.3
2. GLFW 3.5.0
3. glm 0.9.9.8

## Installation

``` bash
git clone https://github.com/DarkDragon1296/SciGame/
cd SciGame/
cmake -B build
cmake --build build/
./build/scigame
```