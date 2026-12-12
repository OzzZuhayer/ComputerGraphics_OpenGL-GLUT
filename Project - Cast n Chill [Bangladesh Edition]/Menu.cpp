#include "Menu.h"

void Menu::draw() {
    glPushMatrix();
    glLoadIdentity();
    // Background gradient
    glBegin(GL_QUADS);
        glColor3f(0.1f, 0.1f, 0.3f); glVertex2f(0, 0);
        glColor3f(0.1f, 0.1f, 0.3f); glVertex2f(vWidth, 0);
        glColor3f(0.0f, 0.0f, 0.1f); glVertex2f(vWidth, worldHeight);
        glColor3f(0.0f, 0.0f, 0.1f); glVertex2f(0, worldHeight);
    glEnd();


    if (selectedIndex == 0)
        glColor3f(1, 1, 0);
    else
        glColor3f(1, 1, 1);
    DrawUtils::drawText(vWidth/2 - 40, vHeight/2 + 25, "START GAME");

    if (selectedIndex == 1)
        glColor3f(1, 1, 0);
    else
        glColor3f(1, 1, 1);
    DrawUtils::drawText(vWidth/2 - 40, vHeight/2, "EXIT");
    glPopMatrix();
}

void Menu::handleInput(unsigned char key, GameState& state, int x, int y) {
    if (key == 'w' || key == 'W')
        selectedIndex = 0;
    if (key == 's' || key == 'S')
        selectedIndex = 1;
    if (key == '\r') { // Enter key
        if (selectedIndex == 0)
            state = LOCATION_SELECTION;
        else
            exit(0);
    }
}
