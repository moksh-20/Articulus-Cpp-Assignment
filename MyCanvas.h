#ifndef MyCanvas_h
#define MyCanvas_h
#include <vector>
#include <utility>
#include "Canvas.h"

class MyCanvas : public Canvas
{
public:
    MyCanvas();
    virtual ~MyCanvas();
    void display() override;
    void onKeyboard(unsigned char key, int x, int y) override;
    void onMouseButton(int button, int state, int x, int y) override;
    void onMouseMove(int x, int y) override;

private:
    int centerX = 0;
    int centerY = 0;
    int radius = 0;

    bool isDragging = false;
    bool circleCreated = false;
    std::vector<std::pair<int, int>> selectedPoints;

    void selectCircumferencePoints();
    bool bestFitMode = false;
    bool bestFitCreated = false;

    double bestFitCenterX = 0.0;
    double bestFitCenterY = 0.0;
    double bestFitRadius = 0.0;
    void togglePointSelection(int x, int y);
    void calculateBestFitCircle();
};

#endif // MyCanvas_h
