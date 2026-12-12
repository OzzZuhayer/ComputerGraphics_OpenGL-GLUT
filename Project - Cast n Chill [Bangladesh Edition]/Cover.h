#ifndef COVER_SCENE_H
#define COVER_SCENE_H

#include "Global.h"
#include "DrawUtils.h"

struct Student {
    const char* name;
    const char* id;
};

class CoverScene {
public:
    const char* university = "American International University - Bangladesh";
    const char* projectTitle = "Legends of River: A Bangladeshi Fishing Adventure";

    Student team[5] = {
        {"ALIF AL RAFI", "23-51636-2"},
        {"NILOY SHIKDER", "22-49763-3"},
        {"WAMIA FAIROOZ RAFA", "23-54301-3"},
        {"ZUHAYER HASAN", "23-54267-3"},
        {"MD ZUBAYER RAHMAN", "22-49278-3"}
    };

    void draw();
    void handleInput(unsigned char key, GameState& state, int x, int y);
};

#endif
