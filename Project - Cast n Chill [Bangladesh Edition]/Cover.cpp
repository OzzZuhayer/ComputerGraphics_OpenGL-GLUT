#include "Cover.h"
#include <GL/glut.h>

void CoverScene::draw() {
    float centerX = vWidth / 2;
    float startY = vHeight;

    // Header
    glColor3f(0.0f, 0.0f, 0.0f);
    DrawUtils::drawText(centerX - 50, startY -30, university);
    DrawUtils::drawText(centerX - 50, startY - 60, projectTitle);

    // Student Table Header
    glColor3f(0.2f, 0.2f, 0.2f);
    DrawUtils::drawText(centerX - 150, startY - 120, "NAME");
    DrawUtils::drawText(centerX + 150, startY - 120, "ID");

    // Student List
    for (int i = 0; i < 5; i++) {
        glColor3f(0.0f, 0.0f, 0.0f);
        DrawUtils::drawText(centerX - 150, startY - 170 - (i * 40), team[i].name);
        DrawUtils::drawText(centerX + 150, startY - 170 - (i * 40), team[i].id);
    }

    // Footer
    glColor3ub(255, 0, 0);
    DrawUtils::drawText(centerX - 30, startY - 380, "PRESS ENTER TO CONTINUE");
}

void CoverScene::handleInput(unsigned char key, GameState& state, int x, int y) {
    if (key == '\r') { // Enter
        state = INSTRUCTIONS;
    }
}
