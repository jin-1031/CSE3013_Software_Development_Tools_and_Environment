#pragma once
#include "ofMain.h"
#include "water_line.h"

class ofApp : public ofBaseApp {
    WaterLine scene;
    int selection = 0;
    bool visible = false;
public:
    void setup();
    void draw();
    void keyPressed(int key);
};
