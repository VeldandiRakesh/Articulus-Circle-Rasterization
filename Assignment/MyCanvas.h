
#ifndef MyCanvas_h
#define MyCanvas_h

#include "Canvas.h"
#include <vector>

class MyCanvas : public Canvas
{
private:
    struct GridPoint
    {
        double x;
        double y;
        bool selected;
    };

    std::vector<GridPoint> points;

    int mode;

    bool isDragging;
    bool hasCircle;

    int centerX;
    int centerY;
    double circleRadius;

    std::vector<int> circlePoints;

    bool hasBestFit;
    double bestCenterX;
    double bestCenterY;
    double bestRadius;

    void createGrid();
    void drawGrid();
    void drawRasterization();
    void drawBestFit();

    void updateRasterization();
    void selectGridPoint(int x, int y);
    void calculateBestFit();
    void resetRasterization();
    void clearBestFit();

public:
    MyCanvas();
    virtual ~MyCanvas();

    void display() override;
    void onKeyboard(unsigned char key, int x, int y) override;
    void onMouseButton(int button, int state, int x, int y) override;
    void onMouseMove(int x, int y) override;
};

#endif
