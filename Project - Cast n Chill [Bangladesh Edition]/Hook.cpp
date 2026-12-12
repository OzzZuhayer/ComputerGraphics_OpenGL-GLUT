#include "Hook.h"
#include "DrawUtils.h"
#include <GL/glut.h>

Hook::Hook() {
    x = 0;
    y = 190;
    depth = 0;
    isReelingIn = false;
    isReelingOut = false;
    isFull = false;
}

void Hook::startReelingOut(){
    isReelingOut = true;
    isReelingIn = false;
}

void Hook::startReelingIn(){
    isReelingIn = true;
    isReelingOut = false;
}

void Hook::stop(){
    isReelingOut = false;
    isReelingIn = false;
}

float Hook::getY() {
    return y + depth; // Hook Position
}

void Hook::update() {
    if (isReelingOut && depth > -200)
        depth -= 2.0f;
    if (isReelingIn && depth < 0)
        depth += 2.0f;
    if (depth >= 0.0f)
        depth = 0.0f; // Attach To Boat
}

void Hook::draw(float boatX) {
    x = boatX + 65; // Align to right side of boat
    glBegin(GL_LINES);
        glColor3f(0.8f, 0.8f, 0.8f);
        glVertex2f(x, 190);
        glVertex2f(x, 190 + depth);
    glEnd();
    DrawUtils::drawCircle(x, 190 + depth, 1, 10, true, 200, 200, 200, 255);
}
