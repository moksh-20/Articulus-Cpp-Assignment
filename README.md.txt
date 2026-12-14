# Articulus C++ Assignment

## Project Overview

This project is a C++ graphics application developed using OpenGL and GLUT. It implements two computer graphics tasks using a 2D grid of points.

## Task 1: Circle Rasterization

### Algorithm
1. The user clicks and drags the mouse to define the circle's center and radius.
2. The radius is calculated using the Euclidean distance formula.
3. A circle is drawn using the calculated center and radius.
4. Inner and outer boundary circles are drawn around the main circle.
5. Grid points within a tolerance of 8 pixels from the circumference are highlighted.

### Features
- 20 × 20 point grid.
- Interactive circle creation using mouse dragging.
- Blue main circle.
- Red inner and outer boundary circles.
- Highlighted circumference points.
- Previous circle selection is cleared when a new circle is created.

## Task 2: Best-Fit Circle

### Algorithm
1. The user selects grid points using the mouse.
2. Selected points are highlighted in blue.
3. At least three non-collinear points are required.
4. The application calculates the mean of the selected coordinates.
5. A centered algebraic least-squares circle-fitting method calculates the circle center.
6. The radius is calculated as the average distance from the fitted center to the selected points.
7. The resulting circle is displayed in green.

### Features
- Select and deselect grid points.
- Calculate a best-fit circle.
- Handle insufficient points.
- Detect collinear points.
- Clear selections and calculated circles.

## Keyboard and Mouse Controls

| Input | Action |
|---|---|
| `1` | Switch to Circle Rasterization mode |
| `2` | Switch to Best-Fit Circle mode |
| `G` | Calculate best-fit circle |
| `C` | Clear selected points and fitted circle |
| `ESC` | Exit application |
| Left mouse drag | Create a circle in Task 1 |
| Left mouse click | Select or deselect points in Task 2 |

## Technologies Used

- C++
- OpenGL
- GLUT
- Visual Studio Community

## Build Instructions

1. Open `Assignment.vcxproj` in Visual Studio.
2. Select `Debug` configuration.
3. Select `Win32` platform.
4. Build the project using `Ctrl + Shift + B`.
5. Run using `Ctrl + F5`.

Required GLUT files are included:
- `glut.h`
- `glut32.lib`
- `glut32.dll`

## Test Report

| Test | Expected result | Status |
|---|---|---|
| Create a circle using mouse drag | Circle and boundary rings appear | Passed |
| Create another circle | Previous selection is cleared | Passed |
| Highlight circumference points | Nearby grid points turn blue | Passed |
| Select grid points in Task 2 | Selected points turn blue | Passed |
| Calculate with 3 non-collinear points | Green best-fit circle appears | Passed |
| Calculate with fewer than 3 points | Circle is not created | Passed |
| Clear selections using C | Selected points and fitted circle disappear | Passed |
| Switch between modes | Correct mode becomes active | Passed |
| Clean project build | Build succeeds | Passed |

## Project Files

- `main.cpp` – Application entry point.
- `Canvas.cpp` and `Canvas.h` – Canvas functionality.
- `MyCanvas.cpp` and `MyCanvas.h` – Graphics algorithms and interaction logic.
- `Assignment.vcxproj` – Visual Studio project configuration.
- `Assignment.vcxproj.filters` – Project file filters.
- GLUT dependency files – Graphics library dependencies.

---

**Articulus C++ Assignment**