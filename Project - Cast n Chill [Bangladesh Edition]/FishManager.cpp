#include "FishManager.h"
#include <cstdlib> // For rand()
#include <ctime>   // For srand()

void FishManager::init() {
    srand(time(0)); // Seed random number generator
    caughCount = 0;
    resetThreshold = 17;
    for (int i = 0; i < MAX_FISH; i++) {
        // Randomize position: X(200-1440), Y(0-155), Speed(1.0-2.5)
        float rx = -200.0f - static_cast<float>(rand() % 800);;
        float ry = static_cast<float>(rand()) / (static_cast<float>(RAND_MAX / 140));
        float rs = 0.2f + static_cast<float>(rand()) / (static_cast<float>(RAND_MAX / 0.3f));
        fishList[i] = Fish(rx, ry, rs);
    }
}

void FishManager::update(Hook& hook) {
    if (caughCount >= resetThreshold){
        resetAllFish();
    }
    for (int i = 0; i < MAX_FISH; i++) {
        if (!fishList[i].caught) {
            fishList[i].update();
            // Collision logic
            float dx = hook.x - fishList[i].x;
            float dy = hook.getY() - fishList[i].y;

            if (hook.isReelingOut && (dx*dx + dy*dy) < 900.0f && !hook.isFull) {
                fishList[i].caught = true;
                hook.isFull = true;
                caughCount++;
            }
        }
        else {
            // Lock to hook
            fishList[i].x = hook.x;
            fishList[i].y = hook.getY();

            if(fishList[i].caught && hook.depth >= 0.0f && hook.isFull){
                fishList[i].y = 0.0f;
                fishList[i].caught = false;
                gameScore += 10;
                hook.isFull = false;
                fishList[i].x = -200.0f - static_cast<float>(rand() % 800);
                fishList[i].y = static_cast<float>(rand() % 156);
            }
        }
    }
}

void FishManager::resetAllFish(){
    for(int i = 0; i < MAX_FISH; i++){
        fishList[i].caught = false;
        fishList[i].x = -200.0f - static_cast<float>(rand() % 800);
        fishList[i].y = static_cast<float>(rand() % 156);
    }
    caughCount = 0;
}

void FishManager::draw() {
    for (int i = 0; i < MAX_FISH; i++) {
        fishList[i].draw();
    }
}
