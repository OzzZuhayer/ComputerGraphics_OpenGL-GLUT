#include "WindowManager.h"
#include "Global.h"

int WindowManager::width = 1920;
int WindowManager::height = 1080;
float WindowManager::camX = 0.0f;
float WindowManager::camY = 140.0f;

void WindowManager::init(int argc, char** argv, const char* title) {
    glutInit(&argc, argv);
    glutCreateWindow(title);
    // For enabling transparency
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glutFullScreen(); // Opens game window at full-screen
    // Register (a callback function) the static reshape function
    glutReshapeFunc(reshape);
}

void WindowManager::reshape(int w, int h) {
    width = w;
    height =h;
    // Update view-port to match the actual window size
    glViewport(0, 0, width, height);

    // Set the OrthoView to virtual resolution => 480 X 400
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, vWidth, 0, vHeight);
    glMatrixMode(GL_MODELVIEW);
}

void WindowManager::updateCamera(float targetX, float targetY) {
    // targetX To Lock Camera On Boat
    // targetY To Lock Camera On Boat / Hook
    camX = targetX - (vWidth / 2.0f);
    if (camX < 0)
        camX = 0;
    if (camX > (worldWidth - vWidth))
        camX = (worldWidth - vWidth);

    float cameraAnchor = 80.0f;
    float targetCamY = targetY - cameraAnchor;

    if (targetCamY < 0)
        targetCamY = 0;
    if (targetCamY > (worldHeight - vHeight))
        targetCamY = (worldHeight - vHeight);

    camY = targetCamY;
}
