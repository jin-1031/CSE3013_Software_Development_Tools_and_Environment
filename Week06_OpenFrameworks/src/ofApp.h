#pragma once
#include "ofMain.h"

class ofApp : public ofBaseApp {
    int mode = 1;
    float x = 5;
    bool radial = true;
    void shapes(int y);
    void brush(float mx, float my);
public:
    void setup();
    void update();
    void draw();
    void keyPressed(int key);
};
