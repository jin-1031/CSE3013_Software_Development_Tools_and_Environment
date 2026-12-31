#include "ofApp.h"
#include <fstream>

void ofApp::setup() {
    ofSetFrameRate(15);
    ofBackground(255);
}

void ofApp::draw() {
    ofSetColor(127, 23, 31);
    ofDrawRectangle(0, 0, ofGetWidth(), 40);
    ofDrawRectangle(0, ofGetHeight() - 40, ofGetWidth(), 40);
    if (!visible) return;
    ofSetLineWidth(4);
    for (const auto& s : scene.lines) ofDrawLine(s.x1, s.y1, s.x2, s.y2);
    ofSetColor(45, 112, 215);
    for (size_t i = 1; i < scene.path.size(); i++) {
        Dot a = scene.path[i - 1], b = scene.path[i];
        ofDrawLine(a.x1, a.y1, b.x1, b.y1);
    }
    for (int i = 0; i < (int)scene.dots.size(); i++) {
        ofSetColor(i == selection ? 255 : 0, 0, 0);
        ofDrawCircle(scene.dots[i].x1, scene.dots[i].y1, 10);
    }
}

void ofApp::keyPressed(int key) {
    if (key == 'q') ofExit();
    if (key == 'v') ofSaveScreen("savedScreenshot_" + ofGetTimestampString() + ".png");
    if (key == 'l') {
        auto file = ofSystemLoadDialog("Select waterfall data");
        if (!file.bSuccess) return;
        std::ifstream in(file.getPath());
        if (!scene.load(in, ofGetWidth(), ofGetHeight() - 40)) {
            ofSystemAlertDialog("Invalid waterfall data");
            return;
        }
        selection = 0;
        visible = false;
    }
    int n = (int)scene.dots.size();
    if (!n) return;
    if (key == 'd') visible = true;
    if (key == OF_KEY_LEFT || key == OF_KEY_RIGHT) {
        selection = (selection + (key == OF_KEY_LEFT ? n - 1 : 1)) % n;
        scene.path.clear();
    }
    if (key == 's' && visible) scene.calculate_path(selection, ofGetHeight() - 40);
    if (key == 'e') scene.path.clear();
}
