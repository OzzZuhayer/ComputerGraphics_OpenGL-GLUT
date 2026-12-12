#ifndef ENVIRONMENT_H
#define ENVIRONMENT_H

#include "DrawUtils.h"
#include "Global.h"

class Environment {
public:

    void updateAnimatorTimer(int value);
    void updateAnimatorTimerTH(int value);
    void updateAnimatorTimerKL(int value);
    void drawCoxBazar();
    void drawJamunaRiver();
    void drawKaptaiLake();
    void drawSundarban();
    void drawTanguarHaor();
};

#endif
