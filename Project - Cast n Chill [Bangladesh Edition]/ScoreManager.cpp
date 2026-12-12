#include "ScoreManager.h"
#include "Global.h"
#include "DrawUtils.h"
#include <GL/glut.h>
#include <string>

void ScoreManager::draw() {
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0, worldWidth, 0, worldHeight); // To Add A Extra Layer On Top

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    std::string scoreText = "Score: " + std::to_string(gameScore);
    DrawUtils::drawText(20, worldHeight - 30, scoreText, 0, 0, 0, 255);

    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
}
