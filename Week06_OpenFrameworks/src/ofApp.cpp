#include "ofApp.h"
#include <cmath>

void ofApp::setup() {
    ofSetFrameRate(60);
    ofBackground(0);
}

void ofApp::keyPressed(int key) {
    if (key >= '1' && key <= '7') {
        mode = key - '0';
        x = 5;
        ofSetBackgroundAuto(mode < 3 || mode == 7);
        ofBackground(0);
    }
    if (key == 'b' && mode == 4) radial = !radial;
    if (key == 's') ofSaveScreen("brush_" + ofGetTimestampString() + ".png");
}

void ofApp::update() {
    if (mode == 7) x += 2;
}

void ofApp::shapes(int y) {
    ofDrawRectangle(50, y-50, 100, 100);
    ofDrawCircle(250, y, 50);
    ofDrawEllipse(400, y, 80, 100);
    ofDrawTriangle(500, y+50, 550, y-50, 600, y+50);
    ofDrawLine(700, y-50, 700, y+50);
}

void ofApp::brush(float mx, float my) {
    ofSetRectMode(OF_RECTMODE_CENTER);
    if (mode == 3) {
        ofSetColor(ofRandom(50,255));
        ofDrawRectangle(mx,my,50,50);
        return;
    }
    for (int i = 0; i < (mode == 5 ? 2 : 10); ++i) {
        float angle = ofRandom(360);
        float radians = ofDegToRad(angle);
        float distance = mode == 6 ? ofRandom(5,70) : ofRandom(mode == 5 ? 100 : 35);
        float dx = distance * std::cos(radians), dy = distance * std::sin(radians);
        if (mode == 4) {
            if (!radial) {
                dx = ofRandom(-40,40);
                dy = ofRandom(-40,40);
            }
            ofSetColor(ofRandom(50,255));
            ofDrawRectangle(mx+dx,my+dy,ofRandom(5,20),ofRandom(5,20));
        } else if (mode == 5) {
            ofSetColor(ofColor(255,132,0,3).getLerped(ofColor(255,6,0,3),ofRandom(1)));
            ofDrawCircle(mx+dx,my+dy,100-50*i);
        } else {
            ofPushMatrix();
            ofTranslate(mx+dx,my+dy);
            ofRotateDeg(angle);
            ofSetColor(ofColor(0,252,255,150).getLerped(ofColor(198,0,205,150),ofRandom(1)));
            ofDrawTriangle(0,6.25f,25,0,0,-6.25f);
            ofPopMatrix();
        }
    }
    if (mode == 6) {
        ofPushMatrix();
        ofTranslate(mx,my);
        ofRotateDeg(ofRandom(360));
        ofSetColor(255,50);
        ofDrawTriangle(0,25,100,0,0,-25);
        ofPopMatrix();
    }
}

void ofApp::draw() {
    ofPushStyle();
    ofFill();
    ofSetColor(255);
    if (mode <= 2) {
        shapes(100);
        if (mode == 2) {
            ofNoFill();
            shapes(250);
        }
    } else if (mode == 7) {
        ofSetColor(255,0,0);
        ofDrawCircle(x,100,10);
    } else if (ofGetMousePressed(OF_MOUSE_BUTTON_RIGHT)) {
        ofBackground(0);
    } else if (ofGetMousePressed(OF_MOUSE_BUTTON_LEFT)) {
        brush(ofGetMouseX(),ofGetMouseY());
    }
    ofPopStyle();
}
