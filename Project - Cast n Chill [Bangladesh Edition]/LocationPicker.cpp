#include "LocationPicker.h"
#include <GL/glut.h>
#include "DrawUtils.h"

extern Scene currentScene;

void LocationPicker::draw() {
    // Background
    glBegin(GL_QUADS);
        glColor3f(0.1f, 0.1f, 0.3f); glVertex2f(0, 0);
        glColor3f(0.1f, 0.1f, 0.3f); glVertex2f(vWidth, 0);
        glColor3f(0.0f, 0.0f, 0.1f); glVertex2f(vWidth, worldHeight);
        glColor3f(0.0f, 0.0f, 0.1f); glVertex2f(0, worldHeight);
    glEnd();

    float xPos = vWidth / 2 - 50;
    float yPos = vHeight / 2 + 100;
    float space = 50;

    for (int i = 0; i < totalOptions; i++) {
        if (i == selectedIndex) {
            glColor3ub(255, 207, 74);
        } else {
            glColor3ub(255, 255, 255);
        }
        DrawUtils::drawText(xPos, yPos - (i * space), options[i]);
    }
}

void LocationPicker::handleInput(unsigned char key, GameState& state, int x, int y) {
    if (key == 'w' || key == 'W') {
        selectedIndex--;
        if (selectedIndex < 0) selectedIndex = totalOptions - 1;
    }
    else if (key == 's' || key == 'S') {
        selectedIndex++;
        if (selectedIndex >= totalOptions) selectedIndex = 0;
    }
    else if (key == '\r') { // Enter Key
        currentScene = static_cast<Scene>(selectedIndex);
        state = PLAYING;
    }
    else if (key == 27) { // Esc Key
        state = MAIN_MENU;
    }
}
