#ifndef MENU_H
#define MENU_H

#include "Global.h"
#include "DrawUtils.h"

class Menu {
public:
    int selectedIndex = 0;
    void draw();
    void handleInput(unsigned char key, GameState& state, int x, int y);
};

#endif
