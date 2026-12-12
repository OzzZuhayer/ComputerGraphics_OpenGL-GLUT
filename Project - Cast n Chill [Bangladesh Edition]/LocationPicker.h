#ifndef LOCATION_PICKER_H
#define LOCATION_PICKER_H

#include "Global.h"

class LocationPicker {
public:
    int selectedIndex = 0;
    const int totalOptions = 5;

    const char* options[5] = {
        "Cox's Bazar",
        "Jamuna River",
        "Kaptai Lake",
        "Sundarban",
        "Tanguar Haor"
    };

    void draw();
    void handleInput(unsigned char key, GameState& state, int x, int y);
};

#endif
