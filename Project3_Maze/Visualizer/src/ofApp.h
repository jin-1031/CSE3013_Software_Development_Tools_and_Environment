#pragma once
#include "maze.h"
#include "ofMain.h"
#include "ofxWinMenu.h"
#include <memory>

class ofApp : public ofBaseApp {
    Maze maze;
    std::unique_ptr<ofxWinMenu> menu;
    bool fullscreen = false;
public:
    void setup();
    void draw();
    void keyPressed(int key);
    void appMenuFunction(std::string title, bool checked);
    bool readFile();
    bool DFS() { return maze.search(false); }
    bool BFS() { return maze.search(true); }
};
