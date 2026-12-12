#include "Boat.h"
#include "WindowManager.h"
#include "DrawUtils.h"
#include <cmath>

Boat::Boat() {
    x = 0.0f; // Start in the left
    y = 180;  // Float on the water line
    displacement = 0.3f;
    velocity = 0.0f;
    drag = 0.92f;
    animationTimer = 0.0f;
}

void boatShape(){
    float boatSinkBody[4][2] ={
        {5.5, -0.5},
        {14.5, -0.5},
        {15, -0},
        {5, -0}
    };
    DrawUtils::drawPoly(boatSinkBody, 4, true, 38, 26, 13, 125);
    float boatLowerBody[7][2] = {
        {0, 4},
        {5, 0},
        {15, 0},
        {20, 4},
        {15, 2.5},
        {5, 2.5},
        {0, 4}
    };
    DrawUtils::drawPoly(boatLowerBody, 7, true, 38, 26, 13, 255);
    float boatUpperBody[7][2] = {
        {0, 4},
        {5, 3.5},
        {15, 3.5},
        {20, 4},
        {15, 2.5},
        {5, 2.5},
        {0, 4}
    };
    DrawUtils::drawPoly(boatUpperBody, 7, true, 115, 77, 38, 255);
    float boatCabin[5][2] = {
    {6, 2.5},
    {6.5, 6.5},
    {13.5, 6.5},
    {14, 2.5},
    {6, 2.5}
    };
    DrawUtils::drawPoly(boatCabin, 5, true, 77, 51, 25, 255);
}

void Boat::draw() {
    float boatBob = std::sin(animationTimer)*1.2f;
    DrawUtils::drawScaledAt(x, y + boatBob, 4, 4, boatShape);
}

void Boat::move(unsigned char key) {
    if (key == 'a' || key == 'A')
        velocity -= displacement;
    if (key == 'd' || key == 'D')
        velocity += displacement;
}

void Boat::update(){
    x+=velocity;
    velocity*=drag;

    // Left Boundary Check
    if (x < 0){
        x = 0;
        velocity = 0;
    }
    // Right boundary Check
    if (x > worldWidth - 80){
        x = worldWidth - 80;
        velocity = 0;
    }
}
