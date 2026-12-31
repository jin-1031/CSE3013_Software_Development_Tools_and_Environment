#include "ofApp.h"
#include <fstream>
#include <iostream>
#include <sstream>

void ofApp::setup() {
    ofSetWindowTitle("Adaptive Maze");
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

void ofApp::appMenuFunction(std::string title, bool) {
    if (title == "Open") {
        auto file = ofSystemLoadDialog("Select .maz file");
        if (!file.bSuccess) return;
        std::ifstream in(file.getPath());
        if (!session.load(in)) ofSystemAlertDialog("Invalid maze file");
    }
    if (title == "Exit") ofExit();
    if (title == "Full screen") keyPressed('f');
    if (title == "Show DFS" || title == "Show BFS") {
        if (session.maze.rows.empty()) ofSystemAlertDialog("Open a maze first");
        else run(title == "Show BFS");
    }
}

void ofApp::run(bool bfs) {
    session.run(bfs);
    if (session.phase != adaptive::Session::Ready) return;
    const auto& c = session.result;
    const auto& r = c.selected;
    std::ostringstream out;
    out << (bfs ? "BFS" : "DFS") << " iterations " << r.iterations
        << "  rooms " << r.rooms << "  length " << r.length()
        << "  us " << r.microseconds << "\nFixed 24: mean " << c.mean
        << "  max " << c.worst;
    if (r.path.empty()) out << "  No path";
    summary = out.str();
    std::cout << summary << std::endl;
}

void ofApp::keyPressed(int key) {
    using State = adaptive::Session;
    if (key == 'f' || (key == OF_KEY_ESC && fullscreen)) {
        fullscreen = !fullscreen;
        if (fullscreen) menu->RemoveWindowMenu();
        ofSetFullscreen(fullscreen);
        if (!fullscreen) menu->SetWindowMenu();
    } else if (key == OF_KEY_ESC) ofExit();
    if (session.maze.rows.empty()) return;
    if (key == 'r') session.reset();
    if (key == OF_KEY_UP) session.move(0);
    if (key == OF_KEY_RIGHT) session.move(1);
    if (key == OF_KEY_DOWN) session.move(2);
    if (key == OF_KEY_LEFT) session.move(3);
    if (key == ' ' && session.phase == State::Start) session.phase = State::Goal;
    if (key == OF_KEY_RETURN && session.phase == State::Goal) {
        session.phase = State::Ready;
        run(session.bfs);
    }
}

void ofApp::draw() {
    using State = adaptive::Session;
    const Maze& maze = session.maze;
    ofSetColor(30);
    if (maze.rows.empty()) {
        ofDrawBitmapString("File > Open", 10, 20);
        return;
    }
    Cell a = session.start, b = session.goal;
    std::ostringstream line;
    line << "Start (" << a.x << "," << a.y << ")  Goal (" << b.x << "," << b.y
         << ")  " << (session.bfs ? "BFS" : "DFS") << "  R: reset";
    ofDrawBitmapString(line.str(), 10, 18);
    ofDrawBitmapString(session.phase == State::Ready ? summary :
        (session.phase == State::Start ? "Arrows + Space: start" : "Arrows + Enter: goal"), 10, 38);
    const auto& result = session.result.selected;
    int h = (int)maze.rows.size(), w = (int)maze.rows.front().size();
    float scale = (std::min)((ofGetWidth()-20.f)/(w-1), (ofGetHeight()-90.f)/(h-1));
    if (scale <= 0) return;
    ofPushMatrix();
    ofTranslate(10, 78);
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
    for (const auto& e : result.edges)
        ofDrawLine(e.first.x, e.first.y, e.second.x, e.second.y);
    ofSetColor(210, 55, 40);
    for (size_t i = 1; i < result.path.size(); i++) {
        Cell a = result.path[i-1], b = result.path[i];
        ofDrawLine(a.x, a.y, b.x, b.y);
    }
    ofSetColor(30, 90, 210);
    ofDrawCircle(a.x, a.y, 0.4f);
    if (session.phase != State::Start) {
        ofSetColor(220, 145, 0);
        ofDrawCircle(b.x, b.y, 0.3f);
    }
    ofPopMatrix();
}
