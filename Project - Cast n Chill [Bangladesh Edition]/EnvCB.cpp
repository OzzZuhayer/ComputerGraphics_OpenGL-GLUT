#include "Environment.h"
#include "Animator.h"
#include <cmath>

// Animators for moving clouds and waves
Animator waveAnimator;
Animator cloudAnimator;

//  SKY - just a blue rectangle at the top
void drawSky() {
    glColor3f(0.40f, 0.70f, 0.95f);  // light blue color
    DrawUtils::drawRect(0, 240, worldWidth, worldHeight - 240, true);
}
//  CLOUD - made of circles joined together
void drawCircle(float x, float y, float radius) {
    glBegin(GL_POLYGON);
    for (int angle = 0; angle < 360; angle += 12) {
        float rad = angle * 3.14159f / 180.0f;
        glVertex2f(x + cosf(rad) * radius, y + sinf(rad) * radius);
    }
    glEnd();
}

void drawCloud(float x, float y) {
    glColor3f(1.0f, 1.0f, 1.0f);  // white color
    // Draw 5 circles side by side to make a cloud shape
    drawCircle(x,      y,      18);
    drawCircle(x + 24, y + 10, 24);
    drawCircle(x + 52, y + 4,  20);
    drawCircle(x + 74, y,      16);
    drawCircle(x + 36, y - 6,  14);
    // Draw 2 grey circles at bottom for shadow
    glColor3f(0.88f, 0.90f, 0.92f);
    drawCircle(x + 24, y - 4,  18);
    drawCircle(x + 50, y - 5,  14);
}

// Draw all 5 clouds with a moving offset
void drawClouds(float offset) {
    // First set of clouds moving across screen
    drawCloud(40   + offset, worldHeight - 165);
    drawCloud(280  + offset, worldHeight - 148);
    drawCloud(530  + offset, worldHeight - 170);
    drawCloud(790  + offset, worldHeight - 150);
    drawCloud(1020 + offset, worldHeight - 160);
    // Second set behind to loop seamlessly
    drawCloud(40   + offset - worldWidth, worldHeight - 165);
    drawCloud(280  + offset - worldWidth, worldHeight - 148);
    drawCloud(530  + offset - worldWidth, worldHeight - 170);
    drawCloud(790  + offset - worldWidth, worldHeight - 150);
    drawCloud(1020 + offset - worldWidth, worldHeight - 160);
}

//  OCEAN - just a dark blue rectangle at bottom
void drawOcean() {
    glColor3f(0.18f, 0.52f, 0.75f);  // dark blue color
    DrawUtils::drawRect(0, 0, worldWidth, 240, true);
}

//  WAVES - small rectangles across the ocean

void drawWaves() {
    glColor3f(0.30f, 0.65f, 0.85f);  // lighter blue
    // Draw rows of small rectangles at different heights
    for (int i = 0; i < worldWidth + 60; i += 60) {
        DrawUtils::drawRect(i,       30,  28, 2, true);
        DrawUtils::drawRect(i + 25,  60,  20, 2, true);
        DrawUtils::drawRect(i + 10, 100,  25, 2, true);
        DrawUtils::drawRect(i + 35, 140,  22, 2, true);
        DrawUtils::drawRect(i + 5,  180,  26, 2, true);
        DrawUtils::drawRect(i + 20, 215,  18, 2, true);
    }
}

//  PALM TREE - trunk + leaves + coconuts

void drawLeaf(float angle, float length, float width) {
    glPushMatrix();
    glRotatef(angle, 0, 0, 1);  // rotate to the right angle
    // Green triangle for the leaf
    glColor3f(0.15f, 0.48f, 0.12f);
    glBegin(GL_TRIANGLES);
        glVertex2f(-width * 0.5f, 0);
        glVertex2f( width * 0.5f, 0);
        glVertex2f(0, length);
    glEnd();
    // Dark green line in the middle of leaf
    glColor3f(0.08f, 0.32f, 0.08f);
    glBegin(GL_QUADS);
        glVertex2f(-0.8f, 0);
        glVertex2f( 0.8f, 0);
        glVertex2f( 0.4f, length);
        glVertex2f(-0.4f, length);
    glEnd();
    glPopMatrix();
}

void drawPalmTree(float x, float y, float trunkHeight, float lean) {
    glPushMatrix();
    glTranslatef(x, y, 0);

    // Draw trunk in 8 segments getting thinner toward top
    int segments = 8;
    float segmentHeight = trunkHeight / segments;
    for (int i = 0; i < segments; i++) {
        float bottom      = i * segmentHeight;
        float top         = bottom + segmentHeight;
        float leanBottom  = lean * (float)i / segments;
        float leanTop     = lean * (float)(i + 1) / segments;
        float bottomWidth = 4.5f - i * 0.35f;        // gets thinner
        float topWidth    = 4.5f - (i + 1) * 0.35f;

        // Alternate brown colors for bark look
        if (i % 2 == 0)
            glColor3f(0.52f, 0.34f, 0.14f);
        else
            glColor3f(0.44f, 0.28f, 0.10f);

        glBegin(GL_QUADS);
            glVertex2f(-bottomWidth + leanBottom, bottom);
            glVertex2f( bottomWidth + leanBottom, bottom);
            glVertex2f( topWidth    + leanTop,    top);
            glVertex2f(-topWidth    + leanTop,    top);
        glEnd();
    }

    // Move to top of trunk for crown
    glTranslatef(lean, trunkHeight, 0);

    // Draw 4 coconuts as small brown circles
    glColor3f(0.28f, 0.18f, 0.05f);
    float coconutPos[4][2] = {{-5,2},{4,1},{0,5},{-2,-2}};
    for (int i = 0; i < 4; i++) {
        drawCircle(coconutPos[i][0], coconutPos[i][1], 3.5f);
    }

    // Draw 11 leaves pointing in different directions
    float leafAngles[]  = {-100, -75, -50, -25,  0, 25, 50, 75, 100, 125, 150};
    float leafLengths[] = {  38,  42,  46,  44, 40, 44, 46, 42,  38,  34,  30};
    float leafWidths[]  = {   7,   8,   9,   9,  8,  9,  9,  8,   7,   6,   5};
    for (int i = 0; i < 11; i++) {
        drawLeaf(leafAngles[i], leafLengths[i], leafWidths[i]);
    }

    glPopMatrix();
}

//  ISLAND - layered oval shapes like a real island

void drawOval(float cx, float cy, float rx, float ry) {
    glBegin(GL_POLYGON);
    for (int angle = 0; angle < 360; angle += 8) {
        float rad = angle * 3.14159f / 180.0f;
        glVertex2f(cx + cosf(rad) * rx, cy + sinf(rad) * ry);
    }
    glEnd();
}

void drawIsland(float cx, float cy, float rx, float ry, int treeCount, float treeOffsets[][3]) {

    // Layer 1 - shallow water around island (teal)
    glColor3f(0.28f, 0.68f, 0.78f);
    drawOval(cx, cy, rx + 18, ry + 8);

    // Layer 2 - wet sand at the edge (dark sand)
    glColor3f(0.75f, 0.63f, 0.40f);
    drawOval(cx, cy, rx, ry);

    // Layer 3 - dry sand in the middle (lighter sand)
    glColor3f(0.93f, 0.84f, 0.60f);
    drawOval(cx, cy + 5, rx * 0.72f, ry * 0.72f);

    // Layer 4 - sun-lit sand highlight (brightest)
    glColor3f(0.98f, 0.92f, 0.72f);
    drawOval(cx, cy + 8, rx * 0.42f, ry * 0.42f);

    // Layer 5 - green grass patch in center
    glColor3f(0.22f, 0.55f, 0.18f);
    drawOval(cx, cy + 10, rx * 0.28f, ry * 0.28f);

    // Draw 4 small rocks near the water edge
    glColor3f(0.40f, 0.35f, 0.28f);
    float rocks[4][3] = {
        {cx - rx * 0.75f, cy - 2,          5   },
        {cx + rx * 0.68f, cy - 1,          4   },
        {cx - rx * 0.40f, cy + ry * 0.55f, 3   },
        {cx + rx * 0.30f, cy - ry * 0.50f, 3.5f}
    };
    for (int r = 0; r < 4; r++) {
        glBegin(GL_POLYGON);
        for (int angle = 0; angle < 360; angle += 30) {
            float rad = angle * 3.14159f / 180.0f;
            glVertex2f(rocks[r][0] + cosf(rad) * rocks[r][2],
                       rocks[r][1] + sinf(rad) * rocks[r][2] * 0.5f);
        }
        glEnd();
    }

    // Draw palm trees on the island
    for (int i = 0; i < treeCount; i++) {
        drawPalmTree(cx + treeOffsets[i][0],
                     cy + treeOffsets[i][1],
                     treeOffsets[i][2],
                     (i % 2 == 0) ? -9.0f : 8.0f);  // alternate left/right lean
    }
}

//  BOAT - hull + mast + sail

void drawBoat(float x, float y) {
    glPushMatrix();
    glTranslatef(x, y, 0);

    // Hull (dark brown trapezoid shape)
    glColor3f(0.55f, 0.27f, 0.07f);
    glBegin(GL_POLYGON);
        glVertex2f(-30,  0);
        glVertex2f( 30,  0);
        glVertex2f( 22, -14);
        glVertex2f(-22, -14);
    glEnd();

    // Deck (light brown strip)
    glColor3f(0.80f, 0.70f, 0.50f);
    DrawUtils::drawRect(-30, -2, 60, 4, true);

    // Mast (thin dark rectangle going up)
    glColor3f(0.4f, 0.25f, 0.10f);
    DrawUtils::drawRect(-1, 0, 2, 36, true);

    // Sail (white triangle)
    glColor3f(0.98f, 0.97f, 0.90f);
    glBegin(GL_TRIANGLES);
        glVertex2f(0,  36);
        glVertex2f(0,   5);
        glVertex2f(22, 14);
    glEnd();

    glPopMatrix();
}

//  MAIN DRAW - called every frame

void Environment::drawCoxBazar() {

    // 1. Draw sky background
    drawSky();

    // 2. Move clouds very slowly to the right and loop back
    cloudAnimator.updateTimer(0.05f);  // 0.05 = very slow, increase to go faster
    if (cloudAnimator.getTimer() > worldWidth)
        cloudAnimator.setTimer(0.0f);
    drawClouds(cloudAnimator.getTimer());

    // 3. Draw ocean
    drawOcean();

    // 4. Move waves slowly to the left and loop back
    waveAnimator.updateTimer(0.3f);  // 0.3 = slow, increase to go faster
    if (waveAnimator.getTimer() > 60)
        waveAnimator.setTimer(0.0f);
    glPushMatrix();
        glTranslatef(-waveAnimator.getTimer(), 0.0f, 0.0f);
        drawWaves();
    glPopMatrix();

    // 5. Draw island 1 on the left with 3 trees
    float trees1[3][3] = {
        {-28, 18, 58},  // x offset, y offset, trunk height
        {  5, 22, 65},
        { 30, 16, 50}
    };
    drawIsland(130, 242, 95, 24, 3, trees1);

    // 6. Draw island 2 on the right with 2 trees
    float trees2[2][3] = {
        {-18, 14, 48},
        { 16, 12, 42}
    };
    drawIsland(720, 240, 68, 18, 2, trees2);

    // 7. Draw two boats on the water
    drawBoat(370, 210);
    drawBoat(560, 205);
}
