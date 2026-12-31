#pragma once
#include "adaptive.h"
#include "ofMain.h"
#include "../../Project3_Maze/Visualizer/src/ofxWinMenu.h"
#include <memory>

class ofApp : public ofBaseApp {
    adaptive::Session session;
    std::string summary;
    void run(bool bfs);
    std::unique_ptr<ofxWinMenu> menu;
    bool fullscreen = false;
public:
    void setup();
    void draw();
    void keyPressed(int key);
    void appMenuFunction(std::string title, bool checked);
};
