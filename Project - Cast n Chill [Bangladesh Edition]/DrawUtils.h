#ifndef DRAW_UTILS_H
#define DRAW_UTILS_H

#include <GL/glut.h>
#include <string>
#include <cmath>

class DrawUtils {
public:
    static void drawText(float x, float y, std::string text); // Text
    static void drawText(float x, float y, std::string text, int R, int G, int B, int A); // Colored Text

    static void drawRect(float x, float y, float w, float h, bool filled); // Rectangle
    static void drawRect(float x, float y, float w, float h, bool filled, int R, int G, int B, int A); // Colored Rectangle

    static void drawCircle(float cx, float cy, float r, int segments, bool filled); // Circle
    static void drawCircle(float cx, float cy, float r, int segments, bool filled, int R, int G, int B, int A); // Colored Circle

    static void drawPoly(float points[][2], int numPoints, bool filled); // Polygon
    static void drawPoly(float points[][2], int numPoints, bool filled, int R, int G, int B, int A); // Colored Polygon

    static void drawAt(float tx, float ty, void (*drawFunc)()); // For Translation
    static void drawScaledAt(float tx, float ty, float sx, float sy, void (*drawFunc)()); // For Scaling
};

#endif
