#ifndef GLOBAL_H
#define GLOBAL_H

enum GameState {
    COVER,
    INSTRUCTIONS,
    MAIN_MENU,
    LOCATION_SELECTION,
    PLAYING
};

enum Scene {
    COX_BAZAR,
    JAMUNA_RIVER,
    KAPATAI_LAKE,
    SUNDARBAN,
    TANGUAR_HAOR
};

const int vWidth = 480;
const int vHeight = 400;
const float worldWidth = 1440;
const float worldHeight = 540;

extern int gameScore;

#endif
