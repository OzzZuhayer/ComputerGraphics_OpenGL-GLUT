#include "Environment.h"
#include "Animator.h"
Animator cloudAnimatorSB;
Animator waveAnimatorSB;
Animator tigerAnimator;
Animator deerAnimator;


void drawSkySB() {
    glBegin(GL_QUADS);
        glColor3f(0.6f, 0.8f, 1.0f);
        glVertex2f(0, 240);
        glVertex2f(worldWidth, 240);

        glColor3f(0.5f, 0.7f, 0.95f);
        glVertex2f(worldWidth, worldHeight);
        glVertex2f(0, worldHeight);
    glEnd();
}

void drawWaterSB() {
    glColor3f(0.2f, 0.5f, 0.7f);
    DrawUtils::drawRect(0, 0, worldWidth, 240, true);


    glColor3f(0.3f, 0.6f, 0.8f);
    for(int i = 0; i < worldWidth; i += 50) {
        DrawUtils::drawRect(i, 80, 25, 2, true);
        DrawUtils::drawRect(i + 20, 50, 20, 2, true);
    }
}

static void drawWaveSB(){
    glColor4f(0.1f, 0.4f, 0.7f, 0.7f);
    for(int i = 0; i < worldWidth; i += 40) {
        DrawUtils::drawRect(i, 130, 10, 0.7f, true);
        DrawUtils::drawRect(i + 20, 147, 10, 0.7f, true);
    }
}

void drawFloatingDockSB(){
    // A floating part of wooden dock at the starting
    glColor3f(0.3f, 0.2f, 0.1f);
    DrawUtils::drawRect(0, 215, 80, 7, true);
}

void drawSinkingDockSB(){
    // A sank part of wooden dock at the starting
    glColor3f(0.3f, 0.2f, 0.1f);
    DrawUtils::drawRect(0, 210, 80, 5, true);
}

void drawRiverBankSB(){

    glColor3f(0.5f, 0.35f, 0.2f);
    DrawUtils::drawRect(0, 240, worldWidth, 20, true);
}

void drawLeavesSB(float cx, float cy, float radius) {
    glColor3f(0.1f, 0.6f, 0.2f); // Green color

    // Center clump
    DrawUtils::drawCircle(cx, cy, radius, 20, true);

    // Left and Right clumps
    DrawUtils::drawCircle(cx - (radius * 0.6f), cy + (radius * 0.2f), radius, 20, true);
    DrawUtils::drawCircle(cx + (radius * 0.6f), cy + (radius * 0.2f), radius, 20, true);

    // Top clumps
    DrawUtils::drawCircle(cx - (radius * 0.3f), cy + (radius * 0.5f), radius, 20, true);
    DrawUtils::drawCircle(cx + (radius * 0.3f), cy + (radius * 0.5f), radius, 20, true);
    DrawUtils::drawCircle(cx, cy + (radius * 0.8f), radius, 20, true);
}



void drawTreeSB() {

    glColor3f(0.4f, 0.25f, 0.1f);
    DrawUtils::drawRect(-3, 0, 6, 25, true);


    glColor3f(0.1f, 0.6f, 0.2f);
    drawLeavesSB(0, 35, 18);
}

void drawOneTreeSB(float x, float y, float scale, bool isBackground) {
    glPushMatrix();
        glTranslatef(x, y, 0);
        glScalef(scale, scale, 1.0f);

        if (isBackground) {
            // Darker, taller trees for the back
            glColor3f(0.3f, 0.2f, 0.1f); // Dark Brown trunk
            DrawUtils::drawRect(-3, 0, 6, 45, true);

            glColor3f(0.05f, 0.4f, 0.15f); // Dark Green leaves
            drawLeavesSB(0, 55, 18);
        }
        else {
            // Brighter, standard trees for the front
            glColor3f(0.4f, 0.25f, 0.1f); // Light Brown trunk
            DrawUtils::drawRect(-3, 0, 6, 25, true);

            glColor3f(0.1f, 0.6f, 0.2f); // Bright Green leaves
            drawLeavesSB(0, 35, 18);
        }
    glPopMatrix();
}

void drawTreesSB() {
    // 1. Draw Background Forest (Far away)
    for (int x = -50; x < worldWidth + 50; x += 30) {
        drawOneTreeSB(x, 245, 0.7f, true);
    }

    // 2. Draw Main Trees (Front row)
    for (int x = 0; x < worldWidth; x += 60) {
        drawOneTreeSB(x + 20, 260, 1.0f, false);
    }
}

void basicCloudSB(){
    DrawUtils::drawCircle(0, 0, 12, 50, true);
    DrawUtils::drawCircle(7, 11, 16, 50, true);
    DrawUtils::drawCircle(20, 0, 13, 50, true);
    DrawUtils::drawCircle(27, 0, 10, 50, true);
}

static void drawCloudSB(){
    // Big clouds
    glColor4ub(248, 250, 237, 255);
    for(int i=0; i < 1480; i+= 190){
        DrawUtils::drawScaledAt(i, 350, 4.0, 4.0, basicCloudSB);
    }
    // Small clouds
    glColor4ub(217, 233, 230, 245);
    for(int i=0; i < 1480; i+= 120){
        DrawUtils::drawScaledAt(i, 350, 2.3, 2.3, basicCloudSB);
    }
}

void drawTiger() {
    glPushMatrix();

    // 1. LEGS (Drawn first so they appear "behind" the body)
    glColor3f(0.9f, 0.45f, 0.1f); // Slightly darker orange for legs
    DrawUtils::drawRect(-7, -9, 2.5, 6, true);  // Back Left
    DrawUtils::drawRect(-2, -9, 2.5, 6, true);  // Back Right
    DrawUtils::drawRect(4, -9, 2.5, 6, true);   // Front Left
    DrawUtils::drawRect(8, -9, 2.5, 6, true);   // Front Right

    // 2. MAIN BODY
    glColor3f(1.0f, 0.5f, 0.1f); // Bright Tiger Orange
    DrawUtils::drawRect(-10, -4, 20, 9, true);

    // Underbelly
    glColor3f(0.95f, 0.95f, 0.95f);
    DrawUtils::drawRect(-8, -4, 16, 2, true);

    // 3. THE STRIPES (Relative to Body)
    glColor3f(0.1f, 0.1f, 0.1f);
    for(float x = -7; x <= 7; x += 4) {
        DrawUtils::drawRect(x, -1, 1.2, 5, true);
    }

    // 4. HEAD
    glPushMatrix();
        glTranslatef(10, 2, 0); // Move to front-top of body

        // Face
        glColor3f(1.0f, 0.5f, 0.1f);
        DrawUtils::drawRect(0, 0, 7, 6, true); // Main head

        // Ears
        DrawUtils::drawRect(1, 6, 2, 1.5, true); // Left Ear
        DrawUtils::drawRect(4, 6, 2, 1.5, true); // Right Ear

        // Muzzle & Nose
        glColor3f(0.95f, 0.95f, 0.95f); // White muzzle
        DrawUtils::drawRect(5, 1, 3, 3, true);
        glColor3f(0.2f, 0.1f, 0.1f);    // Nose
        DrawUtils::drawRect(7.5, 2.5, 1, 1, true);

        // Eyes
        glColor3f(0.0f, 0.0f, 0.0f);
        DrawUtils::drawRect(2, 4, 1, 1, true);
        DrawUtils::drawRect(5, 4, 1, 1, true);
    glPopMatrix();

    // 5. TAIL
    glPushMatrix();
        glTranslatef(-10, 3, 0);
        glRotatef(-30, 0, 0, 1); // Angle the tail up
        glColor3f(1.0f, 0.5f, 0.1f);
        DrawUtils::drawRect(-6, -1, 6, 1.5, true);
        // Tail Tip
        glColor3f(0.1f, 0.1f, 0.1f);
        DrawUtils::drawRect(-7, -1, 1, 1.5, true);
    glPopMatrix();

    glPopMatrix();
}

void drawTigerOnBank() {
    glPushMatrix();

    glTranslatef(200, 250, 0);

    glScalef(1.2f, 1.2f, 1.0f);

    drawTiger();

    glPopMatrix();
}

void drawDeer() {
    glPushMatrix();

    // 1. LEGS
    glColor3f(0.6f, 0.4f, 0.2f);
    DrawUtils::drawRect(-6, -10, 1.2, 10, true); // Back Left
    DrawUtils::drawRect(-3, -10, 1.2, 10, true); // Back Right
    DrawUtils::drawRect(4, -10, 1.2, 10, true);  // Front Left
    DrawUtils::drawRect(7, -10, 1.2, 10, true);  // Front Right

    // 2. BODY
    glColor3f(0.7f, 0.45f, 0.25f);
    DrawUtils::drawRect(-8, -2, 16, 7, true);

    // 3. SPOTS
    glColor3f(1.0f, 1.0f, 1.0f);
    DrawUtils::drawRect(-4, 2, 0.8, 0.8, true);
    DrawUtils::drawRect(-1, 3, 0.8, 0.8, true);
    DrawUtils::drawRect(2, 1, 0.8, 0.8, true);
    DrawUtils::drawRect(5, 3, 0.8, 0.8, true);

    // 4. NECK & HEAD (The Fix)
    glPushMatrix();
        // Move to the front top of the body
        glTranslatef(6, 4, 0);
        glRotatef(20, 0, 0, 1); // Slight tilt for a natural neck angle

        // Neck
        glColor3f(0.7f, 0.45f, 0.25f);
        DrawUtils::drawRect(0, 0, 2.5, 8, true);

        // Head (Attached to top of neck)
        glTranslatef(-1, 7, 0); // Move to top of neck
        glRotatef(-20, 0, 0, 1); // Counter-rotate to level the head

        // Head Shape
        DrawUtils::drawRect(0, 0, 5, 3, true);

        // Ears
        DrawUtils::drawRect(0.5, 3, 0.8, 2, true);
        DrawUtils::drawRect(2.5, 3, 0.8, 2, true);

        // Face Details
        glColor3f(0.0f, 0.0f, 0.0f);
        DrawUtils::drawRect(3.5, 1.5, 0.6, 0.6, true); // Eye
        DrawUtils::drawRect(4.5, 0.5, 0.7, 0.7, true); // Nose
    glPopMatrix();

    // 5. TAIL
    glColor3f(0.7f, 0.45f, 0.25f);
    DrawUtils::drawRect(-9, 3, 1.5, 1.5, true);

    glPopMatrix();
}


void drawDeerOnBank() {
    glPushMatrix();

    glTranslatef(300, 250, 0);
    glScalef(1.0f, 1.0f, 1.0f);
    drawDeer();
    glPopMatrix();
}



void updateAnimatorTimer(int value){
    extern GameState currentState; //extern used for outside declaration
    if(currentState == PLAYING){
        cloudAnimatorSB.updateTimer(0.1f);
        waveAnimatorSB.updateTimer(0.07f);
        tigerAnimator.updateTimer(1.0f);
        deerAnimator.updateTimer(1.0f);
    }
    glutPostRedisplay();
    glutTimerFunc(16, updateAnimatorTimer, 0);
}

void Environment::drawSundarban(){
    drawSkySB();
    cloudAnimatorSB.horizontalScrollAnimate(-1520.0f, 1440.0f, drawCloudSB);

    drawRiverBankSB();

    drawTreesSB();
    tigerAnimator.horizontalScrollAnimate(-1000.0f, 1440.0f, drawTigerOnBank);
    deerAnimator.horizontalScrollAnimate(-1000.0f, 1440.0f, drawDeerOnBank);
    drawSinkingDockSB();

    drawWaterSB();
    waveAnimatorSB.diagonalScrollAnimate(-30.0f, 50.0f, drawWaveSB);
    drawFloatingDockSB();

}
