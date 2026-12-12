#include "Fish.h"
#include "DrawUtils.h"
#include <GL/glut.h>
#include <cstdlib>
#include <ctime>

Fish::Fish(){
    x = 0;
    y = 0;
    speed = 0;
    caught = false;
}

Fish::Fish(float startX, float startY, float s){
    x = startX;
    y = startY;
    speed = s;
    caught = false;
}

void Fish::update() {
    if (!caught) {
        x += speed;
        // Wrap Around
        if (x > 1440)
            x = -200.0f - static_cast<float>(rand() % 800);
    }
}

void Fish::draw() {
    float drawY = caught ? (y - 5.0f) : y;
    // Tail
    glBegin(GL_TRIANGLES);
        glColor3ub(255, 100, 0);
        glVertex2f(x , drawY + 5);
        glVertex2f(x - 5, drawY + 12);
        glVertex2f(x - 5, drawY - 2);
    glEnd();
    // Body
    glBegin(GL_POLYGON);
        glColor3ub(255, 165, 0);
        glVertex2f(x, drawY + 6);
        glVertex2f(x + 10, drawY + 12);
        glVertex2f(x + 25, drawY + 10);
        glVertex2f(x + 35, drawY + 6);
        glVertex2f(x + 25, drawY + 2);
        glVertex2f(x + 10, drawY);
    glEnd();
    // Eye
    glPointSize(6.0);
    glBegin(GL_POINTS);
        glColor3ub(0, 0, 0);
        glVertex2f(x + 26, drawY + 6.5);
    glEnd();
}
