#ifndef FISH_H
#define FISH_H

class Fish {
public:
    float x, y, speed;
    bool caught;

    Fish(); // Default Constructor
    Fish(float startX, float startY, float s); // Parameterize Constructor
    void update();
    void draw();
};
#endif
