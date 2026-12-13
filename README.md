# Articulus – Circle Rasterization and Best-Fit Circle

## Overview
This project implements two circle-related algorithms using C++, OpenGL, and GLUT.

## Features

### 1. Circle Rasterization
- Interactive circle creation using mouse drag.
- Selects grid points close to the circle circumference.
- Displays the original circle and inner/outer error boundaries.
- Highlights selected points.

### 2. Best-Fit Circle
- Select and deselect points using mouse clicks.
- Calculates the best-fit circle using Algebraic Least Squares.
- Uses Gaussian elimination to solve the equations.
- Displays the calculated circle.
- Supports clearing and recalculating selections.

## Controls

| Key / Action | Function |
|---|---|
| `1` | Circle Rasterization Mode |
| `2` | Best-Fit Circle Mode |
| Mouse Drag | Draw a circle in Mode 1 |
| Mouse Click | Select/Deselect points in Mode 2 |
| `G` | Calculate Best-Fit Circle |
| `C` | Clear / Reset |
| `ESC` | Exit application |

## Technologies Used
- C++
- OpenGL
- GLUT
- Visual Studio

## How to Run
1. Clone or download this repository.
2. Open `Assignment.sln` in Visual Studio.
3. Build the solution.
4. Run the application.

**Note:** GLUT dependencies and compatible Visual Studio C++ build tools are required.

## Author
Veldandi Rakesh

## Repository
[GitHub Repository](https://github.com/VeldandiRakesh/Articulus-Circle-Rasterization)
