#ifndef INSTRUCTION_H
#define INSTRUCTION_H

#include "Global.h"
#include "DrawUtils.h"

struct ControlMap {
    const char* key;
    const char* action;
};

class InstructionScene {
public:
    const char* header = "GAME CONTROLS";
    const char* footer = "PRESS ESC TO RETURN TO MENU";

    ControlMap controls[7] = {
        {"A / D", "Move Boat Left/Right"},
        {"W / S (Menu)", "Navigate Menu Options"},
        {"ENTER", "Confirm Selection / Continue"},
        {"ESC", "Return to Menu / Exit Game"},
        {"MOUSE LEFT BUTTON", "Reel Hook Out (Playing)"},
        {"MOUSE RIGHT BUTTON", "Reel Hook In (Playing)"},
        {"F1", "Toggle Sound Mute"}
    };

    void draw();
    void handleInput(unsigned char key, GameState& state);
};

#endif
