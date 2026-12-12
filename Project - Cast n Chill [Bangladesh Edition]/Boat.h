#ifndef BOAT_H
#define BOAT_H

#include "DrawUtils.h"
#include "Global.h"

class Boat {
public:
    float x, y;
    float displacement; // will act as acceleration as updating
    float velocity;
    float drag;
    float animationTimer;

    Boat();
    void draw();
    void move(unsigned char key);
    void update();
};

#endif
