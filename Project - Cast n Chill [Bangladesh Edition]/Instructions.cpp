#include "Instruction.h"
#include <GL/glut.h>

void InstructionScene::draw() {
    float centerX = vWidth / 2 ;
    float startY = vHeight / 2 + 200;

    glColor3f(0.0f, 0.0f, 0.0f);
    DrawUtils::drawText(centerX - 80, startY, header);

    glLineWidth(2.0f);
    glBegin(GL_LINES);
        glVertex2f(centerX - 150, startY - 20);
        glVertex2f(centerX + 150, startY - 20);
    glEnd();

    glColor3f(0.3f, 0.3f, 0.3f);
    DrawUtils::drawText(centerX - 160, startY - 60, "INPUT KEY");
    DrawUtils::drawText(centerX + 40, startY - 60, "ACTION");

    for (int i = 0; i < 7; i++) {
        glColor3ub(10, 10, 10);
        DrawUtils::drawText(centerX - 160, startY - 110 - (i * 50), controls[i].key);

        glColor3ub(60, 60, 60);
        DrawUtils::drawText(centerX + 40, startY - 110 - (i * 50), controls[i].action);
    }

    glColor3ub(255, 69, 0);
    DrawUtils::drawText(centerX - 120, startY - 500, footer);
}

void InstructionScene::handleInput(unsigned char key, GameState& state) {
    if (key == '\r') {
        state = MAIN_MENU;
    }
}
