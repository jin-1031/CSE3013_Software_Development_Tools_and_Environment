#pragma once
#include "player.h"
#include "ofMain.h"
#include "../../Project3_Maze/Visualizer/src/ofxWinMenu.h"
#include <memory>
class ofApp : public ofBaseApp {
    lab::Player player;
    std::unique_ptr<ofxWinMenu> menu;
    bool fullscreen = false;

  public:
    void setup();
    void draw();
    void update() { player.tick(); }
    void keyPressed(int key);
    void appMenuFunction(std::string title, bool checked);
};
