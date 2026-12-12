#include "Environment.h"
#include "Animator.h"

Animator waveAnimatorTH;
Animator cloudAnimatorTH;

void drawSkyTH() {
    // Light Blue Gradient Sky
    glBegin(GL_QUADS);
        glColor3f(0.4f, 0.7f, 1.0f);
        glVertex2f(0, 240);
        glColor3f(0.4f, 0.7f, 1.0f);
        glVertex2f(worldWidth, 240);
        glColor3f(0.0f, 0.5f, 0.8f);
        glVertex2f(worldWidth, worldHeight);
        glColor3f(0.0f, 0.5f, 0.8f);
        glVertex2f(0, worldHeight);
    glEnd();
}

void drawSun()  {
    DrawUtils::drawCircle(worldWidth/2 - 15, 395, 45, 300, true, 244, 208, 80, 255);
}
void drawWaterTH() {
    glBegin(GL_QUADS);
        // Lighter
        glColor4ub(75, 145, 200, 225);
        glVertex2f(0.0f, 240.0f);
        glVertex2f(worldWidth, 240.0f);
        // Darker
        glColor4ub(0, 75, 150, 225);
        glVertex2f(worldWidth, 0.0f);
        glVertex2f(0.0f, 0.0f);
    glEnd();
}

static void drawWave(){
    glColor4f(0.1f, 0.4f, 0.7f, 0.7f);
    for(int i = 0; i < worldWidth; i += 40) {
        DrawUtils::drawRect(i, 130, 10, 0.7f, true);
        DrawUtils::drawRect(i + 20, 147, 10, 0.7f, true);
    }
}

void drawFloatingDock(){
    // A floating part of wooden dock at the starting
    glColor3f(0.3f, 0.2f, 0.1f);
    DrawUtils::drawRect(0, 215, 80, 7, true);
}

void drawSinkingDock(){
    // A sank part of wooden dock at the starting
    glColor3f(0.3f, 0.2f, 0.1f);
    DrawUtils::drawRect(0, 210, 80, 5, true);
}

void drawSmallHill() {
    // A simple normalized hill shape
    glBegin(GL_POLYGON);
        glVertex2f(0, 0);
        glVertex2f(5, 7);
        glVertex2f(9, 9);
        glVertex2f(13, 12);
        glVertex2f(16, 14);
        glVertex2f(19, 13);
        glVertex2f(22, 9);
        glVertex2f(25, 8);
        glVertex2f(28, 5);
        glVertex2f(30, 0);
    glEnd();
}

void drawHill() {
    // Near background
    glColor4ub(27, 59, 77, 245);
    for(int i = -50; i <= 1480; i+=85)
        DrawUtils::drawScaledAt(i, 240, 7, 2.7, drawSmallHill);
}

void basicCloud(){
    DrawUtils::drawCircle(0, 0, 12, 50, true);
    DrawUtils::drawCircle(7, 11, 16, 50, true);
    DrawUtils::drawCircle(20, 0, 13, 50, true);
    DrawUtils::drawCircle(27, 0, 10, 50, true);
}

static void drawCloudTH(){
    // Big clouds
    glColor4ub(248, 250, 237, 255);
    for(int i=0; i < 1480; i+= 190){
        DrawUtils::drawScaledAt(i, 350, 4.0, 4.0, basicCloud);
    }
    // Small clouds
    glColor4ub(217, 233, 230, 245);
    for(int i=0; i < 1480; i+= 120){
        DrawUtils::drawScaledAt(i, 350, 2.3, 2.3, basicCloud);
    }
}

void updateAnimatorTimerTH(int value){
    extern GameState currentState; //extern used for outside declaration
    if(currentState == PLAYING){
        waveAnimatorTH.updateTimer(0.07f);
        cloudAnimatorTH.updateTimer(0.1f);
    }
    glutPostRedisplay();
    glutTimerFunc(16, updateAnimatorTimerTH, 0);
}


void Environment::drawTanguarHaor(){
    drawSkyTH();
    drawSun();
    cloudAnimatorTH.horizontalScrollAnimate(-1520.0f, 1440.0f, drawCloudTH);
    drawHill();
    drawSinkingDock();
    drawWaterTH();
    waveAnimatorTH.diagonalScrollAnimate(-30.0f, 50.0f, drawWave);
    drawFloatingDock();
}

void Environment::drawJamunaRiver(){

}

