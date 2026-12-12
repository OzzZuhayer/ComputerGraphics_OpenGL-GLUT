#include <windows.h> // for MS Windows
#include <GL/glut.h> // GLUT, include glu.h and gl.h
#include <math.h> // for circle drawing

/* Handler for window-repaint event. Call back when the window first appears and
whenever the window needs to be re-painted. */
void renderBitmapString(float x, float y, float z, void *font, char *string) {
    char *c;
    glRasterPos3f(x, y,z);
    for (c=string; *c != '\0'; c++)
    {
        glutBitmapCharacter(font, *c);
    }
}


/*void init(){
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();                   // for user defined ortho
    gluOrtho2D(0.0, 640.0 , 0.0, 480.0);
}
*/

void display() {
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f); // starry night rgb(4, 19, 96) and opaque
    glClear(GL_COLOR_BUFFER_BIT); // Clear the color buffer (background)
    glPointSize(5.0);

/*  glBegin(GL_POINTS);
    glColor3f(1.0f, 0.33f, 0.0f);
    glVertex2f(-0.0f, -0.0f);
    glEnd();

    glBegin(GL_LINES);
    glColor3f(1.0f, 0.33f, 0.0f);
    glVertex2f(-0.7f, -0.6f);
    glVertex2f(0.7f, 0.6f);
    glEnd();

    glBegin(GL_TRIANGLES);
    glColor3ub(51, 153, 255);
    glVertex2f(0.0f, 0.3f);
    glVertex2f(-0.3f, -0.3f);
    glVertex2f(0.3f, -0.3f);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(255, 153, 0);
    glVertex2f(0.3f, 0.3f);
    glVertex2f(-0.2f, 0.3f);
    glVertex2f(-0.1f, 0.1f);
    glVertex2f(-0.3f,-0.3f);
    glVertex2f(0.3f, -0.3f);
    glEnd();

    glBegin(GL_LINES);
    glColor3ub(1, 254, 1);
    glVertex2f(0.0f, 1.0f);
    glVertex2f(0.0f, -1.f);
    glVertex2f(-1.0f, 0.0f);
    glVertex2f(1.0f, 0.0f);
    glEnd();

    glBegin(GL_TRIANGLES);
    glColor3ub(255, 0, 0);
    glVertex2f(-0.9f, 0.5f);
    glVertex2f(-0.3f, 0.5f);
    glVertex2f(-0.6f, 0.9f);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(255, 255, 0);
    glVertex2f(0.2f, 0.6f);
    glVertex2f(0.3f, 0.9f);
    glVertex2f(0.6f, 0.9f);
    glVertex2f(0.7f, 0.6f);
    glVertex2f(0.6f, 0.3f);
    glVertex2f(0.3f, 0.3f);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(0, 255, 0);
    glVertex2f(-0.7f, -0.3f);
    glVertex2f(-0.3f, -0.3f);
    glVertex2f(-0.3f, -0.8f);
    glVertex2f(-0.7f, -0.8f);
    glEnd();

    glBegin(GL_TRIANGLES);
    glColor3ub(232, 133, 20);
    glVertex2f(0.4f, -0.2f);
    glVertex2f(0.2f, -0.8f);
    glVertex2f(0.6f, -0.8f);
    glEnd();

    glBegin(GL_LINES);
    glColor3ub(230, 230, 230);
    glVertex2f(0.0f, 1.0f);
    glVertex2f(0.0f, -1.0f);
    glEnd();

    glBegin(GL_LINE_LOOP);
    glColor3ub(245, 207, 0);
    glVertex2f(-0.9f,0.1f);
    glVertex2f(-0.2f, -0.4f);
    glVertex2f(-0.5f, 0.4f);
    glVertex2f(-0.8f, -0.4f);
    glVertex2f(-0.1f, 0.1f);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(245, 207, 0);
    glVertex2f(0.6f, 0.1f);
    glVertex2f(0.5f, 0.4f);
    glVertex2f(0.4f, 0.1f);
    glVertex2f(0.1f, 0.1f);
    glVertex2f(0.3f, -0.2f);
    glVertex2f(0.2f, -0.5f);
    glVertex2f(0.5f, -0.3f);
    glVertex2f(0.8f, -0.5f);
    glVertex2f(0.7f, -0.2f);
    glVertex2f(0.9f, 0.1f);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(245, 207, 0);
    glVertex2i(1, 1);
    glVertex2i(10, 1);
    glVertex2i(10, 10);
    glVertex2i(1, 10);
    glEnd();

    glBegin(GL_LINES);
    glColor3ub(1, 254, 1);
    glVertex2f(0.0f, 1.0f);
    glVertex2f(0.0f, -1.f);
    glVertex2f(-1.0f, 0.0f);
    glVertex2f(1.0f, 0.0f);
    glEnd();

    //2nd Quadrant
    glBegin(GL_QUADS);
    glColor3ub(13, 94, 175);
    glVertex2f(0.0f,0.1f);
    glVertex2f(-10.0f, 0.1f);
    glVertex2f(-10.f, 10.0f);
    glVertex2f(0.0f, 10.0f);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(255, 255, 255);
    glVertex2f(-0.5f ,0.7f);
    glVertex2f(-0.5f, 0.8f);
    glVertex2f(-1.0f, 0.8);
    glVertex2f(-1.0f, 0.7f);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(255, 255, 255);
    glVertex2f(-0.7f ,1.0f);
    glVertex2f(-0.8f, 1.0f);
    glVertex2f(-0.8f, 0.5f);
    glVertex2f(-0.7f, 0.5f);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(255, 255, 255);
    glVertex2f(0.0f ,0.9f);
    glVertex2f(-0.5f, 0.9f);
    glVertex2f(-0.5f, 0.8f);
    glVertex2f(0.0f, 0.8f);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(255, 255, 255);
    glVertex2f(0.0f ,0.7f);
    glVertex2f(-0.5f, 0.7f);
    glVertex2f(-0.5f, 0.6f);
    glVertex2f(0.0f, 0.6f);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(255, 255, 255);
    glVertex2f(0.0f ,0.5f);
    glVertex2f(-1.0f, 0.5f);
    glVertex2f(-1.0f, 0.4f);
    glVertex2f(0.0f, 0.4f);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(255, 255, 255);
    glVertex2f(0.0f ,0.3f);
    glVertex2f(-1.0f, 0.3f);
    glVertex2f(-1.0f, 0.2f);
    glVertex2f(0.0f, 0.2f);
    glEnd();
    //2nd Quadrant

    //1st Quadrant
    glBegin(GL_QUADS);
    glColor3ub(218, 37, 28);
    glVertex2f(0.0f ,1.0f);
    glVertex2f(1.0f, 1.0f);
    glVertex2f(1.0f, 0.1f);
    glVertex2f(0.0f, 0.1f);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(255, 255, 1);
    glVertex2f(0.6f, 0.6f);
    glVertex2f(0.5f, 0.8f);
    glVertex2f(0.4f, 0.6f);
    glVertex2f(0.2f, 0.6f);
    glVertex2f(0.4f, 0.5f);
    glVertex2f(0.3f, 0.3f);
    glVertex2f(0.5f, 0.5f);
    glVertex2f(0.7f, 0.3f);
    glVertex2f(0.6f, 0.5f);
    glVertex2f(0.8f, 0.6f);
    glVertex2f(0.6f, 0.6f);
    glEnd();

    //1st Quadrant

    //3rd Quadrant
    glBegin(GL_QUADS);
    glColor3ub(194, 0, 0);
    glVertex2f(0.0f ,-0.1f);
    glVertex2f(-1.0f, -0.1f);
    glVertex2f(-1.0f, -1.0f);
    glVertex2f(0.0f, -1.0f);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(255, 255, 255);
    glVertex2f(-0.6f ,-0.1f);
    glVertex2f(-1.0f, -0.1f);
    glVertex2f(-1.0f, -0.5f);
    glVertex2f(-0.6f, -0.5f);
    glEnd();


    glBegin(GL_LINES);
    glLineWidth(18.0f);
        glColor3ub(194, 0, 0);
        glVertex2f(-0.8f, -0.2f);
        glVertex2f(-0.8f, -0.4f);
    glEnd();


    glBegin(GL_LINES);
        glColor3ub(194, 0, 0);
        glVertex2f(-0.9f, -0.3f);
        glVertex2f(-0.7f, -0.3f);
    glEnd();

    glLineWidth(1.0f);
    /*glBegin(GL_QUADS);
    glColor3ub(194, 0, 0);
    glVertex2f(-0.7f ,-0.2f);
    glVertex2f(-0.8f, -0.2f);
    glVertex2f(-0.8f, -0.5f);
    glVertex2f(-0.7f, -0.5f);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(194, 0, 0);
    glVertex2f(-0.6f ,-0.3f);
    glVertex2f(-0.9f, -0.3f);
    glVertex2f(-0.9f, -0.4f);
    glVertex2f(-0.6f, -0.4f);
    glEnd();
    //3rd Quadrant

    //4th Quadrant
    glBegin(GL_QUADS);
    glColor3ub(255, 255, 255);
    glVertex2f(0.0f, -0.0f);
    glVertex2f(0.0f, -1.0f);
    glVertex2f(1.0f, -1.0f);
    glVertex2f(1.0f, -0.0f);
    glEnd();

    glBegin(GL_TRIANGLES);
    glColor3ub(0, 94, 184);
    glVertex2f(0.0f, -0.1f);
    glVertex2f(0.4f, -0.5f);
    glVertex2f(0.0f, -0.9f);
    glEnd();

    glBegin(GL_TRIANGLES);
    glColor3ub(0, 94, 184);
    glVertex2f(1.0f, -0.1f);
    glVertex2f(0.6f, -0.5f);
    glVertex2f(1.0f, -0.9f);
    glEnd();

    glBegin(GL_TRIANGLES);
    glColor3ub(0, 94, 184);
    glVertex2f(1.0f, -0.1f);
    glVertex2f(0.6f, -0.5f);
    glVertex2f(1.0f, -0.9f);
    glEnd();
*/
    GLfloat x = 0.2f;
    GLfloat y = -0.5f;
    GLfloat r = 0.4f;




    glFlush(); // Render now
}

/* Main function: GLUT runs as a console application starting at main() */
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitWindowSize(640, 480); // Set the window's initial width & height
    glutInitWindowPosition(80, 50);  // Set the window's initial position according to the monitor
    glutCreateWindow("Practice with GLUT Packages"); // Create a window with the given title
    //init(); // calling user defined ortho setup
    glutDisplayFunc(display); // Register display callback handler for window re-paint
    glutMainLoop(); // Enter the event-processing loop
    return 0;
}
