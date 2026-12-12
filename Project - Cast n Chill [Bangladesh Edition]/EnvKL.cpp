#include "Environment.h"
#include "DrawUtils.h"
#include "Animator.h"
#include <cmath>
Animator waveAnimatorKL;
Animator cloudAnimatorKL;

void drawSkyKL() {

    glBegin(GL_QUADS);
        glColor3f(0.6f, 0.75f, 0.85f);
        glVertex2f(0, worldHeight);
        glVertex2f(worldWidth, worldHeight);
        glColor3f(0.8f, 0.9f, 1.0f);
        glVertex2f(worldWidth, 240);
        glVertex2f(0, 240);
    glEnd();
}

void drawCloudCircle() {
    DrawUtils::drawCircle(0.0, 0.0, 10.0, 55, true, 255, 255, 255, 255);
    DrawUtils::drawCircle(8.0, 5.0, 10.0, 55, true, 255, 255, 255, 255);
    DrawUtils::drawCircle(13.0, 0.0, 10.0, 55, true, 255, 255, 255, 255);
}
// translate
static void drawCloudKL(){
    for(int i=-30; i <= 1480; i+=70){
        DrawUtils::drawScaledAt(i, 300, 2.2, 1.8, drawCloudCircle);
    }
    for(int i=-20; i <= 1480; i+=40){
        DrawUtils::drawAt(i, 345, drawCloudCircle);
    }
}

void drawWaterKL() {

    glBegin(GL_QUADS);
        glColor3f(0.55f, 0.65f, 0.75f);
        glVertex2f(0, 240);
        glVertex2f(worldWidth, 240);
        glColor3f(0.4f, 0.5f, 0.6f);
        glVertex2f(worldWidth, 0);
        glVertex2f(0, 0);
    glEnd();

    glColor4f(1.0f, 1.0f, 1.0f, 0.2f);
    for(int i = 0; i < worldWidth; i += 150) {
        DrawUtils::drawRect(i, 90, 40, 1, true);
        DrawUtils::drawRect(i + 70, 50, 30, 1, true);
    }
}

void drawHillShape() {
    // Natural rolling hill shape[cite: 1]
    glBegin(GL_POLYGON);
        glVertex2f(0, 0);
        glVertex2f(50, 40);
        glVertex2f(120, 80);
        glVertex2f(200, 100);
        glVertex2f(300, 85);
        glVertex2f(400, 110);
        glVertex2f(550, 60);
        glVertex2f(650, 0);
    glEnd();
}

void drawEnvironmentDetails() {
    // Far Misty Hills
    glColor3f(0.65f, 0.75f, 0.85f);
    DrawUtils::drawScaledAt(200, 240, 1.5f, 1.0f, drawHillShape);
    DrawUtils::drawScaledAt(700, 240, 1.2f, 0.8f, drawHillShape);

    // Foreground Dark Green Banks
    glColor3f(0.1f, 0.3f, 0.15f);

    // Left Bank
    for(int i=-40;i<=350;i+=15){
        DrawUtils::drawAt(i,240,drawHillShape);
    }

// Right Bank
    glBegin(GL_POLYGON);
        glVertex2f(worldWidth - 450, 180);
        glVertex2f(worldWidth - 250, 260);
        glVertex2f(worldWidth, 320);
        glVertex2f(worldWidth, 180);
    glEnd();
}

static void drawWaveKL(){
    glColor4f(0.1f, 0.4f, 0.7f, 0.7f);
    for(int i = 0; i < worldWidth; i += 40) {
        DrawUtils::drawRect(i, 130, 10, 0.7f, true);
        DrawUtils::drawRect(i + 20, 147, 10, 0.7f, true);
    }
}

void updateAnimatorTimerKL(int value){
    extern GameState currentState; //extern used for outside declaration
    if(currentState == PLAYING){
        waveAnimatorKL.updateTimer(0.07f);
        cloudAnimatorKL.updateTimer(0.1f);
    }
    glutPostRedisplay();
    glutTimerFunc(16, updateAnimatorTimerKL, 0);
}


void Environment::drawKaptaiLake(){
    drawSkyKL();
    cloudAnimatorKL.horizontalScrollAnimate(-1520.0f, 1440.0f, drawCloudKL);
    drawEnvironmentDetails();
    drawWaterKL();
    waveAnimatorKL.diagonalScrollAnimate(-30.0f, 50.0f, drawWaveKL);


}

