#include "ofApp.h"
#include <fstream>

void ofApp::setup() {
    ofSetWindowTitle("Maze");
    ofSetFrameRate(15);
    ofBackground(255);
    ofSetEscapeQuitsApp(false);
    menu.reset(new ofxWinMenu(this, WindowFromDC(wglGetCurrentDC())));
    menu->CreateMenuFunction(&ofApp::appMenuFunction);
    HMENU bar = menu->CreateWindowMenu();
    HMENU file = menu->AddPopupMenu(bar, "File");
    menu->AddPopupItem(file, "Open", false, false);
    menu->AddPopupItem(file, "Exit", false, false);
    HMENU view = menu->AddPopupMenu(bar, "View");
    menu->AddPopupItem(view, "Show DFS", false, false);
    menu->AddPopupItem(view, "Show BFS", false, false);
    menu->AddPopupItem(view, "Full screen", false, false);
    menu->SetWindowMenu();
}

bool ofApp::readFile() {
    auto file = ofSystemLoadDialog("Select .maz file");
    if (!file.bSuccess) return false;
    std::ifstream in(file.getPath());
    if (!maze.load(in)) {
        ofSystemAlertDialog("Invalid maze file");
        return false;
    }
    return true;
}

void ofApp::appMenuFunction(std::string title, bool) {
    if (title == "Open") readFile();
    if (title == "Exit") ofExit();
    if (title == "Full screen") keyPressed('f');
    if (title == "Show DFS" || title == "Show BFS") {
        if (maze.rows.empty()) ofSystemAlertDialog("Open a maze first");
        else if (!(title == "Show DFS" ? DFS() : BFS())) ofSystemAlertDialog("No path");
    }
}

void ofApp::keyPressed(int key) {
    if (key == 'f' || (key == OF_KEY_ESC && fullscreen)) {
        fullscreen = !fullscreen;
        if (fullscreen) menu->RemoveWindowMenu();
        ofSetFullscreen(fullscreen);
        if (!fullscreen) menu->SetWindowMenu();
    } else if (key == OF_KEY_ESC) ofExit();
}

void ofApp::draw() {
    if (maze.rows.empty()) return;
    int h = (int)maze.rows.size(), w = (int)maze.rows.front().size();
    float scale = (std::min)((ofGetWidth()-20.f)/(w-1), (ofGetHeight()-20.f)/(h-1));
    if (scale <= 0) return;
    ofPushMatrix();
    ofTranslate(10, 10);
    ofScale(scale, scale);
    ofSetLineWidth(2);
    ofSetColor(60);
    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            if (maze.rows[y][x] == '-') ofDrawLine(x-1, y, x+1, y);
            if (maze.rows[y][x] == '|') ofDrawLine(x, y-1, x, y+1);
        }
    }
    ofSetColor(80, 180, 110);
    for (const auto& e : maze.visitedEdges)
        ofDrawLine(e.first.x, e.first.y, e.second.x, e.second.y);
    ofSetColor(210, 55, 40);
    for (size_t i = 1; i < maze.path.size(); i++) {
        Cell a = maze.path[i-1], b = maze.path[i];
        ofDrawLine(a.x, a.y, b.x, b.y);
    }
    ofSetColor(30, 90, 210);
    ofDrawCircle(1, 1, 0.35f);
    ofDrawCircle(w-2, h-2, 0.35f);
    ofPopMatrix();
}
