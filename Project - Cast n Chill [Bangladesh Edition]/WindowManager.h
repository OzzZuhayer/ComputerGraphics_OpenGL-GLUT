#ifndef WINDOW_MANAGER_H
#define WINDOW_MANAGER_H

#include <GL/glut.h>

class WindowManager{
public:
    static int width, height;
    static float camX, camY;

    static void init(int argc, char** argv, const char* title);
    static void reshape(int w, int h);
    static void updateCamera(float targetX, float targetY);
};
#endif
