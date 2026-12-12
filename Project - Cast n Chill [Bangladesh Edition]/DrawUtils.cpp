#include "DrawUtils.h"

void DrawUtils::drawText(float x, float y, std::string text) {
    glRasterPos2f(x, y);
    for (char c : text) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
    }
}

void DrawUtils::drawText(float x, float y, std::string text, int R, int G, int B, int A) {
    glColor4ub(R, G, B, A);
    glRasterPos2f(x, y);
    for (char c : text) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
    }
}

void DrawUtils::drawRect(float x, float y, float w, float h, bool filled) {
    if (filled)
        glBegin(GL_QUADS);
    else
        glBegin(GL_LINE_LOOP);

        glVertex2f(x, y);
        glVertex2f(x + w, y);
        glVertex2f(x + w, y + h);
        glVertex2f(x, y + h);
    glEnd();
}

void DrawUtils::drawRect(float x, float y, float w, float h, bool filled, int R, int G, int B, int A) {
    glColor4ub(R, G, B, A);
    if (filled)
        glBegin(GL_QUADS);
    else
        glBegin(GL_LINE_LOOP);

        glVertex2f(x, y);
        glVertex2f(x + w, y);
        glVertex2f(x + w, y + h);
        glVertex2f(x, y + h);
    glEnd();
}

void DrawUtils::drawCircle(float cx, float cy, float r, int segments, bool filled) {
    if (filled){
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(cx, cy); // center for circle
    }
    else
        glBegin(GL_LINE_LOOP);
    for (int i = 0; i <= segments; i++) {
        float theta = 2.0f * 3.1415926f * float(i) / float(segments);
        glVertex2f(r * cosf(theta) + cx, r * sinf(theta) + cy);
    }
    glEnd();
}

void DrawUtils::drawCircle(float cx, float cy, float r, int segments, bool filled, int R, int G, int B, int A) {
    glColor4ub(R, G, B, A);
    if (filled){
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(cx, cy); // center for circle
    }
    else
        glBegin(GL_LINE_LOOP);
    for (int i = 0; i <= segments; i++) {
        float theta = 2.0f * 3.1415926f * float(i) / float(segments);
        glVertex2f(r * cosf(theta) + cx, r * sinf(theta) + cy);
    }
    glEnd();
}

void DrawUtils::drawPoly(float points[][2], int numPoints, bool filled){
    if(filled)
        glBegin(GL_POLYGON);
    else
        glBegin(GL_LINE_LOOP);

    for(int i=0; i < numPoints; i++){
        glVertex2f(points[i][0], points[i][1]);
    }
    glEnd();
}

void DrawUtils::drawPoly(float points[][2], int numPoints, bool filled, int R, int G, int B, int A){
    glColor4ub(R, G, B, A);

    if(filled)
        glBegin(GL_POLYGON);
    else
        glBegin(GL_LINE_LOOP);

    for(int i=0; i < numPoints; i++){
        glVertex2f(points[i][0], points[i][1]);
    }
    glEnd();
}

void DrawUtils::drawAt(float tx, float ty, void (*drawFunc)()){
    glPushMatrix();
    glTranslatef(tx, ty, 0.0f);
    drawFunc();
    glPopMatrix();
}

void DrawUtils::drawScaledAt(float tx, float ty, float sx, float sy, void (*drawFunc)()) {
    glPushMatrix();
    glTranslatef(tx, ty, 0.0f);
    glScalef(sx, sy, 1.0f);
    drawFunc();
    glPopMatrix();
}

