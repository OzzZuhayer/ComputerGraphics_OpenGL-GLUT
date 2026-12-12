#include "Animator.h"
#include <cmath>

// Getter
float Animator::getTimer(){
    return timer;
}

// Setter
void Animator::setTimer(float val){
    timer = val;
}

// Works As Updater
void Animator::updateTimer(float speed){
    timer += speed;
}

// Scroll Animation Over X-Axis
void Animator::horizontalScrollAnimate(float startX, float endX, void (*drawFunc)()) {
    if (timer > endX) {
        timer = startX;
    }
    glPushMatrix();
        glTranslatef(timer, 0.0f, 0.0f);
        drawFunc();
    glPopMatrix();
}

// Scroll Animation Over Y-Axis
void Animator::verticalScrollAnimate(float startY, float endY, void (*drawFunc)()) {
    if (timer > endY) {
        timer = startY;
    }
    glPushMatrix();
        glTranslatef(0.0f, timer, 0.0f);
        drawFunc();
    glPopMatrix();
}

// Scroll Animation Over Both X-Axis and Y-Axis
void Animator::diagonalScrollAnimate(float startP, float endP, void (*drawFunc)()) {
    if (timer > endP) {
        timer = startP;
    }
    glPushMatrix();
        glTranslatef(Animator::getTimer(), timer, 0.0f);
        drawFunc();
    glPopMatrix();
}
