#ifndef ANIMATOR_H
#define ANIMATOR_H

#include <GL/glut.h>
#include <cmath>

class Animator {
private:
    float timer = 0.0f; // Acts As Step Size

public:
    void updateTimer(float speed);
    float getTimer();
    void setTimer(float val);
    void horizontalScrollAnimate(float startX, float endX, void (*drawFunc)());
    void verticalScrollAnimate(float startY, float endY, void (*drawFunc)());
    void diagonalScrollAnimate(float startP, float endP, void (*drawFunc)());
};

#endif
