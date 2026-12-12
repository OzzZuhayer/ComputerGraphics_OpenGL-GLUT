#ifndef HOOK_H
#define HOOK_H

class Hook {
public:
    float x, y;
    float depth;
    bool isReelingOut;
    bool isReelingIn;
    bool isFull;

    Hook();
    void startReelingOut();
    void startReelingIn();
    void stop();
    void update();
    void draw(float boatX); // Hook needs to know where the boat is
    float getY();
    bool getIsActive();
};
#endif
