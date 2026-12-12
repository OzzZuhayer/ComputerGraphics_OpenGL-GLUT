#ifndef FISHMANAGER_H
#define FISHMANAGER_H

#include "Fish.h"
#include "Hook.h"
#include "Global.h"

#define MAX_FISH 24

class FishManager {
private:
    Fish fishList[MAX_FISH];
    int caughCount;
    int resetThreshold;
public:
    void init();
    void update(Hook& hook); // Hook For Collision Detection
    void draw();
    void resetAllFish();
};
#endif
