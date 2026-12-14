# Articulus C++ Assignment

A C++ graphics application developed using OpenGL and GLUT. This project implements circle rasterization and best-fit circle calculation on a 2D grid.

## Features

### Task 1: Circle Rasterization
- Displays a 20 × 20 grid of points.
- Creates a circle using mouse dragging.
- Displays inner and outer boundary circles.
- Highlights grid points near the circle's circumference.
- Clears the previous circle when a new one is created.

### Task 2: Best-Fit Circle
- Allows users to select and deselect grid points.
- Calculates a best-fit circle using the selected points.
- Displays the calculated circle in green.
- Handles cases with fewer than three points and collinear points.

## Controls

| Key / Action | Function |
|---|---|
| `1` | Switch to Circle Rasterization mode |
| `2` | Switch to Best-Fit Circle mode |
| `G` | Calculate the best-fit circle |
| `C` | Clear selected points and circle |
| `ESC` | Exit the application |

## Technologies Used
- C++
- OpenGL
- GLUT
- Visual Studio

## Requirements
- Windows
- Visual Studio with Desktop development with C++
- OpenGL and GLUT dependencies

## How to Run
1. Clone or download this repository.
2. Open `Assignment.vcxproj` in Visual Studio.
3. Select the `Debug` configuration and `Win32` platform.
4. Build the project.
5. Run the application.

## Project Structure
- `main.cpp` – Application entry point.
- `Canvas.h` and `Canvas.cpp` – Canvas functionality.
- `MyCanvas.h` and `MyCanvas.cpp` – Circle rasterization and best-fit circle implementation.
- `glut.h`, `glut32.lib`, and `glut32.dll` – GLUT dependencies.

---

**Developed as part of the Articulus C++ Assignment.**
