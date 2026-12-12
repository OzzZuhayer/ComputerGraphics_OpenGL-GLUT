#include <windows.h>
#include <GL/glut.h>
#include "Global.h"
#include "WindowManager.h"
#include "Menu.h"
#include "LocationPicker.h"
#include "Environment.h"
#include "Boat.h"
#include "Hook.h"
#include "Fish.h"
#include "FishManager.h"
#include "ScoreManager.h"
#include "Cover.h"
#include "Instruction.h"

extern void updateAnimatorTimer(int value);
extern void updateAnimatorTimerKL(int value);
extern void updateAnimatorTimerTH(int value); //extern used for outside declaration

int gameScore = 0;
bool isMuted = false;

GameState currentState = COVER;
GameState lastSoundState = COVER;
Scene currentScene = COX_BAZAR;
Menu gameMenu;
LocationPicker locPicker;
Environment gameEnv;
Boat playerBoat;
Hook playerHook;
FishManager fishMgr;
ScoreManager scoreMgr;
CoverScene cover;
InstructionScene ins;

void playSound() {
    if (currentState == lastSoundState || isMuted)
        return;

    if (currentState == MAIN_MENU || currentState == LOCATION_SELECTION) {
        PlaySound("menu_bg.wav", NULL, SND_ASYNC | SND_FILENAME | SND_LOOP);
    }
    else if (currentState == PLAYING) {
        PlaySound("ambient.wav", NULL, SND_ASYNC | SND_FILENAME | SND_LOOP);
    }
    lastSoundState = currentState;
}

void toggleSound() {
    isMuted = !isMuted;
    if (isMuted) {
        PlaySound(NULL, 0, 0);
    } else {
        lastSoundState = (GameState)-1;
        playSound();
    }
}

void display()
{
    playSound();

    glClearColor(1.0f, 1.0f, 1.0f, 0.0f); // Set background color to black and opaque
    glClear(GL_COLOR_BUFFER_BIT); // Clear the color buffer (background)
    glPointSize(5.0); // Works as magnification
    glColor3f(0.0,0.0,0.0);

    glLoadIdentity();
    if(currentState == PLAYING)
        glTranslatef(-WindowManager::camX, -WindowManager::camY, 0);

    if(currentState == COVER)
        cover.draw();
    else if (currentState == INSTRUCTIONS)
        ins.draw();
    else if (currentState == MAIN_MENU)
        gameMenu.draw();
    else if (currentState == LOCATION_SELECTION)
        locPicker.draw();
    else if (currentState == PLAYING) {
        if (currentScene == COX_BAZAR)
            gameEnv.drawCoxBazar();
        else if (currentScene == JAMUNA_RIVER)
            gameEnv.drawJamunaRiver();
        else if (currentScene == KAPATAI_LAKE)
            gameEnv.drawKaptaiLake();
        else if (currentScene == SUNDARBAN)
            gameEnv.drawSundarban();
        else if (currentScene == TANGUAR_HAOR)
            gameEnv.drawTanguarHaor();
        playerBoat.draw();    // Boat
        fishMgr.draw();
        if (playerHook.depth < 0)
            playerHook.draw(playerBoat.x);  // Hook
        scoreMgr.draw();
    }
    glFlush();
}

void keyboardControls(unsigned char key, int x, int y) {
    if(currentState == COVER)
        cover.handleInput(key, currentState, x , y);
    else if (currentState == MAIN_MENU) {
        gameMenu.handleInput(key, currentState, x, y);
    }
    else if (currentState == INSTRUCTIONS)
        ins.handleInput(key, currentState);
    else if(currentState == LOCATION_SELECTION)
        locPicker.handleInput(key, currentState, x, y);
    else if (currentState == PLAYING) {
        if(playerHook.depth >= 0)
            playerBoat.move(key); // Control the boat
        if (key == 27)
            currentState = MAIN_MENU; // Esc to Menu
    }
    glutPostRedisplay();
}

void mouseControls(int button, int state, int x, int y){
    if (currentState == PLAYING && state == GLUT_DOWN) {
        if(button == GLUT_LEFT_BUTTON)
            playerHook.startReelingOut();
        if(button == GLUT_RIGHT_BUTTON)
            playerHook.startReelingIn();
    }
    if(currentState == PLAYING && state == GLUT_UP)
        playerHook.stop();

    glutPostRedisplay();
}

void specialKeysControl(int key, int x, int y) {
    if(key == GLUT_KEY_F1)
        toggleSound();
    glutPostRedisplay();
}

void update(int value) {
    if (currentState == PLAYING) {
        playerBoat.update();
        playerHook.update();
        fishMgr.update(playerHook);
        // Camera Logic
        if (playerHook.getY() < 180) {
            WindowManager::updateCamera(playerBoat.x, playerHook.getY());
        }
        else {
            WindowManager::updateCamera(playerBoat.x, playerBoat.y);
        }
        playerBoat.animationTimer += 0.05f;
    }
    glutPostRedisplay();
    glutTimerFunc(16, update, 0);
}


int main(int argc, char** argv)
{
    SetProcessDPIAware(); // Fixes windows custom scaling issues
    WindowManager::init(argc, argv, "Cast n Chill");
    fishMgr.init();
    glutDisplayFunc(display); // Register display callback handler for window re-paint
    glutKeyboardFunc(keyboardControls);
    glutMouseFunc(mouseControls);
    glutSpecialFunc(specialKeysControl);
    glutTimerFunc(16, update, 0);
    glutTimerFunc(16, updateAnimatorTimer, 0);
    glutTimerFunc(16, updateAnimatorTimerTH, 0);
    glutTimerFunc(16, updateAnimatorTimerKL, 0);
    glutMainLoop(); // Enter the event-processing loop
    return 0;
}
