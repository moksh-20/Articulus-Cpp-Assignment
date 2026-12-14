#include <cmath>
#include "MyCanvas.h"
#include "CircleFitter.h"
#include <string>
#include <iostream>
#include <algorithm>

MyCanvas::MyCanvas()
{
}

MyCanvas::~MyCanvas()
{
}

void MyCanvas::display()
{
    clear();

    int spacingX = _width / 20;
    int spacingY = _height / 20;

    for (int row = 0; row < 20; row++)
    {
        for (int col = 0; col < 20; col++)
        {
            int x = col * spacingX + spacingX / 2;
            int y = row * spacingY + spacingY / 2;

            drawPoint(x, y, 127, 127, 127);
        }
    }
    if (circleCreated || isDragging)
    {
        drawCircle(centerX, centerY, radius, 0, 0, 255);

        int delta = 8;

        int innerRadius = radius - delta;
        int outerRadius = radius + delta;

        if (innerRadius < 0)
        {
            innerRadius = 0;
        }

        drawCircle(centerX, centerY, innerRadius, 255, 0, 0);
        drawCircle(centerX, centerY, outerRadius, 255, 0, 0);
    }
    if (bestFitCreated)
    {
        drawCircle(
            static_cast<GLint>(bestFitCenterX),
            static_cast<GLint>(bestFitCenterY),
            static_cast<GLuint>(bestFitRadius),
            0, 255, 0
        );
    }
    for (const auto& point : selectedPoints)
    {
        drawPoint(point.first, point.second, 0, 0, 255);
    }
    swapBuffers();
}

void MyCanvas::onMouseButton(int button, int state, int x, int y)
{
    if (bestFitMode)
    {
        if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
        {
            togglePointSelection(x, y);
            bestFitCreated = false;
        }

        refresh();
        return;
    }
    if (button == GLUT_LEFT_BUTTON)
    {
        if (state == GLUT_DOWN)
        {
            centerX = x;
            centerY = y;

            radius = 0;
            isDragging = true;
            circleCreated = false;
            selectedPoints.clear();
        }
        else if (state == GLUT_UP)
        {
            isDragging = false;
            circleCreated = true;

            selectCircumferencePoints();
        }
    }

    refresh();
}
void MyCanvas::onMouseMove(int x, int y)
{
    if (isDragging)
    {
        int dx = x - centerX;
        int dy = y - centerY;

        radius = sqrt(dx * dx + dy * dy);
        refresh();
    }
}

void MyCanvas::onKeyboard(unsigned char key, int x, int y)
{
    // Process keyboard events.
    std::cout << "Canvas::onKeyboard: '" << key << "', " << x << ", " << y << std::endl;
    switch (key) {
    case 27: // ESC
        exit(0);
        break;
    case 'g':
    case 'G':
        if (bestFitMode)
        {
            calculateBestFitCircle();
        }
        break;

    case 'c':
    case 'C':
        if (bestFitMode)
        {
            selectedPoints.clear();
            bestFitCreated = false;
        }
        break;
    case '1':
        bestFitMode = false;
        selectedPoints.clear();
        bestFitCreated = false;
        circleCreated = false;
        isDragging = false;
        break;

    case '2':
        bestFitMode = true;
        selectedPoints.clear();
        bestFitCreated = false;
        circleCreated = false;
        isDragging = false;
        break;
    default:
        break;
    }
    refresh();
}



void MyCanvas::selectCircumferencePoints()
{
    selectedPoints.clear();

    int spacingX = _width / 20;
    int spacingY = _height / 20;

    for (int row = 0; row < 20; row++)
    {
        for (int col = 0; col < 20; col++)
        {
            int x = col * spacingX + spacingX / 2;
            int y = row * spacingY + spacingY / 2;

            int dx = x - centerX;
            int dy = y - centerY;

            double distance = sqrt(dx * dx + dy * dy);

            if (abs(distance - radius) <= 8)
            {
                selectedPoints.push_back({ x, y });
            }
        }
    }
}


void MyCanvas::togglePointSelection(int x, int y)
{
    
    int spacingX = _width / 20;
    int spacingY = _height / 20;

    for (int row = 0; row < 20; row++)
    {
        for (int col = 0; col < 20; col++)
        {
            int pointX = col * spacingX + spacingX / 2;
            int pointY = row * spacingY + spacingY / 2;

            int dx = x - pointX;
            int dy = y - pointY;

            if (sqrt(dx * dx + dy * dy) <= 8)
            {
                auto it = std::find(
                    selectedPoints.begin(),
                    selectedPoints.end(),
                    std::make_pair(pointX, pointY)
                );

                if (it != selectedPoints.end())
                {
                    selectedPoints.erase(it);
                }
                else
                {
                    selectedPoints.push_back({ pointX, pointY });
                }

                return;
            }
        }
    }
}



void MyCanvas::calculateBestFitCircle()
{
    FittedCircle result{};
    std::string errorMessage;

    if (!CircleFitter::fitCircle(
        selectedPoints,
        result,
        errorMessage))
    {
        std::cout << errorMessage << std::endl;
        bestFitCreated = false;
        return;
    }

    bestFitCenterX = result.centerX;
    bestFitCenterY = result.centerY;
    bestFitRadius = result.radius;

    bestFitCreated = true;

    std::cout << "Best-fit circle calculated!" << std::endl;
    std::cout << "Center: (" << bestFitCenterX
        << ", " << bestFitCenterY << ")" << std::endl;
    std::cout << "Radius: " << bestFitRadius << std::endl;

    refresh();
}