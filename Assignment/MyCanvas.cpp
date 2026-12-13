
#include "MyCanvas.h"

#include <iostream>
#include <cmath>
#include <algorithm>
#include <cstdlib>
#include <limits>

MyCanvas::MyCanvas()
    : mode(1),
    isDragging(false),
    hasCircle(false),
    centerX(0),
    centerY(0),
    circleRadius(0.0),
    hasBestFit(false),
    bestCenterX(0.0),
    bestCenterY(0.0),
    bestRadius(0.0)
{
    createGrid();
}

MyCanvas::~MyCanvas()
{
}

void MyCanvas::createGrid()
{
    points.clear();

    for (int row = 0; row < 20; ++row)
    {
        for (int col = 0; col < 20; ++col)
        {
            GridPoint p;

            p.x = (col + 1) * (_width > 0 ? _width : 400) / 21.0;
            p.y = (row + 1) * (_height > 0 ? _height : 400) / 21.0;
            p.selected = false;

            points.push_back(p);
        }
    }
}

void MyCanvas::drawGrid()
{
    for (size_t i = 0; i < points.size(); ++i)
    {
        if (points[i].selected)
        {
            drawPoint(
                static_cast<int>(points[i].x),
                static_cast<int>(points[i].y),
                0, 0, 255
            );
        }
        else
        {
            drawPoint(
                static_cast<int>(points[i].x),
                static_cast<int>(points[i].y),
                150, 150, 150
            );
        }
    }
}

void MyCanvas::display()
{
    clear();

    drawGrid();

    if (mode == 1)
    {
        drawRasterization();
    }
    else
    {
        drawBestFit();
    }

    swapBuffers();
}

void MyCanvas::drawRasterization()
{
    if (!hasCircle)
        return;

    // Original circle in thick blue
    drawCircle(
        centerX, centerY,
        static_cast<GLuint>(circleRadius),
        0, 0, 255, 3.0f
    );

    if (circlePoints.empty())
        return;

    double minDistance = std::numeric_limits<double>::max();
    double maxDistance = 0.0;

    for (size_t i = 0; i < circlePoints.size(); ++i)
    {
        double dx = points[circlePoints[i]].x - centerX;
        double dy = points[circlePoints[i]].y - centerY;

        double distance = std::sqrt(dx * dx + dy * dy);

        minDistance = std::min(minDistance, distance);
        maxDistance = std::max(maxDistance, distance);
    }

    // Selected circumference points in blue
    for (size_t i = 0; i < circlePoints.size(); ++i)
    {
        const GridPoint& p = points[circlePoints[i]];

        drawPoint(
            static_cast<int>(p.x),
            static_cast<int>(p.y),
            0, 0, 255
        );
    }

    // Inner and outer circles in red
    if (minDistance <= maxDistance)
    {
        drawCircle(
            centerX, centerY,
            static_cast<GLuint>(std::round(minDistance)),
            255, 0, 0, 1.5f
        );

        drawCircle(
            centerX, centerY,
            static_cast<GLuint>(std::round(maxDistance)),
            255, 0, 0, 1.5f
        );
    }
}

void MyCanvas::updateRasterization()
{
    circlePoints.clear();

    if (!hasCircle)
        return;

    double spacingX = _width / 21.0;
    double spacingY = _height / 21.0;

    double tolerance = 0.5 * std::min(spacingX, spacingY);

    for (size_t i = 0; i < points.size(); ++i)
    {
        double dx = points[i].x - centerX;
        double dy = points[i].y - centerY;

        double distance = std::sqrt(dx * dx + dy * dy);

        // Radial error: difference between point distance and circle radius
        double radialError = std::fabs(distance - circleRadius);

        if (radialError <= tolerance)
        {
            circlePoints.push_back(static_cast<int>(i));
        }
    }
}

void MyCanvas::resetRasterization()
{
    isDragging = false;
    hasCircle = false;
    circleRadius = 0.0;
    circlePoints.clear();
}

void MyCanvas::selectGridPoint(int x, int y)
{
    double minDistance = 10.0;
    int nearestIndex = -1;

    for (size_t i = 0; i < points.size(); ++i)
    {
        double dx = points[i].x - x;
        double dy = points[i].y - y;

        double distance = std::sqrt(dx * dx + dy * dy);

        if (distance < minDistance)
        {
            minDistance = distance;
            nearestIndex = static_cast<int>(i);
        }
    }

    if (nearestIndex >= 0)
    {
        points[nearestIndex].selected =
            !points[nearestIndex].selected;

        hasBestFit = false;
    }
}

void MyCanvas::clearBestFit()
{
    for (size_t i = 0; i < points.size(); ++i)
    {
        points[i].selected = false;
    }

    hasBestFit = false;
    bestRadius = 0.0;
}

void MyCanvas::drawBestFit()
{
    if (hasBestFit)
    {
        drawCircle(
            static_cast<int>(std::round(bestCenterX)),
            static_cast<int>(std::round(bestCenterY)),
            static_cast<GLuint>(std::round(bestRadius)),
            255, 0, 0, 3.0f
        );
    }
}

void MyCanvas::calculateBestFit()
{
    std::vector<GridPoint> selectedPoints;

    for (size_t i = 0; i < points.size(); ++i)
    {
        if (points[i].selected)
        {
            selectedPoints.push_back(points[i]);
        }
    }

    if (selectedPoints.size() < 3)
    {
        std::cout << "Select at least 3 points.\n";
        return;
    }

    // Normal equations for x*x + y*y + A*x + B*y + C = 0
    double matrix[3][4] = {};

    for (size_t i = 0; i < selectedPoints.size(); ++i)
    {
        double x = selectedPoints[i].x;
        double y = selectedPoints[i].y;
        double z = -(x * x + y * y);

        matrix[0][0] += x * x;
        matrix[0][1] += x * y;
        matrix[0][2] += x;
        matrix[0][3] += x * z;

        matrix[1][0] += x * y;
        matrix[1][1] += y * y;
        matrix[1][2] += y;
        matrix[1][3] += y * z;

        matrix[2][0] += x;
        matrix[2][1] += y;
        matrix[2][2] += 1.0;
        matrix[2][3] += z;
    }

    // Gaussian elimination with partial pivoting
    for (int col = 0; col < 3; ++col)
    {
        int pivot = col;

        for (int row = col + 1; row < 3; ++row)
        {
            if (std::fabs(matrix[row][col]) >
                std::fabs(matrix[pivot][col]))
            {
                pivot = row;
            }
        }

        if (std::fabs(matrix[pivot][col]) < 1e-10)
        {
            std::cout << "Cannot calculate circle: points are collinear or unstable.\n";
            return;
        }

        for (int j = col; j < 4; ++j)
        {
            std::swap(matrix[col][j], matrix[pivot][j]);
        }

        double divisor = matrix[col][col];

        for (int j = col; j < 4; ++j)
        {
            matrix[col][j] /= divisor;
        }

        for (int row = 0; row < 3; ++row)
        {
            if (row == col)
                continue;

            double factor = matrix[row][col];

            for (int j = col; j < 4; ++j)
            {
                matrix[row][j] -= factor * matrix[col][j];
            }
        }
    }

    double A = matrix[0][3];
    double B = matrix[1][3];
    double C = matrix[2][3];

    double cx = -A / 2.0;
    double cy = -B / 2.0;

    double radiusSquared =
        (A * A + B * B) / 4.0 - C;

    if (!std::isfinite(cx) ||
        !std::isfinite(cy) ||
        !std::isfinite(radiusSquared) ||
        radiusSquared <= 0.0)
    {
        std::cout << "Invalid circle. Please select different points.\n";
        return;
    }

    double radius = std::sqrt(radiusSquared);

    if (!std::isfinite(radius) || radius <= 0.0)
    {
        std::cout << "Invalid radius.\n";
        return;
    }

    bestCenterX = cx;
    bestCenterY = cy;
    bestRadius = radius;

    hasBestFit = true;

    std::cout << "\nBest-Fit Circle Calculated\n";
    std::cout << "Center X: " << bestCenterX << "\n";
    std::cout << "Center Y: " << bestCenterY << "\n";
    std::cout << "Radius: " << bestRadius << "\n";
}

void MyCanvas::onMouseButton(
    int button, int state, int x, int y)
{
    if (button != GLUT_LEFT_BUTTON)
        return;

    if (mode == 1)
    {
        if (state == GLUT_DOWN)
        {
            resetRasterization();

            centerX = x;
            centerY = y;

            circleRadius = 0.0;
            hasCircle = true;
            isDragging = true;

            updateRasterization();
        }
        else if (state == GLUT_UP && isDragging)
        {
            double dx = x - centerX;
            double dy = y - centerY;

            circleRadius = std::sqrt(dx * dx + dy * dy);

            isDragging = false;
            updateRasterization();
        }
    }
    else if (mode == 2 && state == GLUT_DOWN)
    {
        selectGridPoint(x, y);
    }

    refresh();
}

void MyCanvas::onMouseMove(int x, int y)
{
    if (mode == 1 && isDragging)
    {
        double dx = x - centerX;
        double dy = y - centerY;

        circleRadius = std::sqrt(dx * dx + dy * dy);

        updateRasterization();
        refresh();
    }
}

void MyCanvas::onKeyboard(
    unsigned char key, int x, int y)
{
    (void)x;
    (void)y;

    switch (key)
    {
    case 27:
        std::exit(0);
        break;

    case '1':
        mode = 1;
        resetRasterization();
        std::cout << "Circle Rasterization Mode\n";
        break;

    case '2':
        mode = 2;
        isDragging = false;
        std::cout << "Best-Fit Circle Mode\n";
        break;

    case 'g':
    case 'G':
        if (mode == 2)
            calculateBestFit();
        break;

    case 'c':
    case 'C':
        if (mode == 1)
            resetRasterization();
        else
            clearBestFit();

        std::cout << "Cleared.\n";
        break;

    default:
        break;
    }

    refresh();
}
