#include "ofApp.h"
#include <commdlg.h>
#include <filesystem>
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
    for (int i = 0; i < 9; ++i)
        menu->AddPopupItem(view, lab::Player::title(i), false, false);
    menu->AddPopupItem(view, "Full screen", false, false);
    menu->SetWindowMenu();
}

void ofApp::appMenuFunction(std::string title, bool) {
    if (title == "Open") {
        // Keep the path wide through both the Windows dialog and file open.
        wchar_t path[32768] = {};
        OPENFILENAMEW dialog = {};
        dialog.lStructSize = sizeof(dialog);
        dialog.hwndOwner = WindowFromDC(wglGetCurrentDC());
        dialog.lpstrTitle = L"Select .maz file";
        dialog.lpstrFilter = L"Maze (*.maz)\0*.maz\0All files\0*.*\0";
        dialog.lpstrFile = path;
        dialog.nMaxFile = _countof(path);
        dialog.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR | OFN_HIDEREADONLY;
        if (!GetOpenFileNameW(&dialog)) {
            if (CommDlgExtendedError())
                ofSystemAlertDialog("Cannot open file dialog");
            return;
        }
        std::ifstream in{std::filesystem::path(path)};
        if (!in)
            ofSystemAlertDialog("Cannot open maze file");
        else if (!player.load(in))
            ofSystemAlertDialog("Invalid maze file");
    }
    if (title == "Exit")
        ofExit();
    if (title == "Full screen")
        keyPressed('f');
    for (int i = 0; i < 9; ++i)
        if (title == lab::Player::title(i)) {
            if (player.session.maze.rows.empty())
                ofSystemAlertDialog("Open a maze first");
            else
                player.choose(i);
        }
}

void ofApp::keyPressed(int key) {
    if (key >= 'A' && key <= 'Z')
        key += 'a' - 'A';
    auto &session = player.session;
    if (key == 'f' || (key == OF_KEY_ESC && fullscreen)) {
        fullscreen = !fullscreen;
        if (fullscreen)
            menu->RemoveWindowMenu();
        ofSetFullscreen(fullscreen);
        if (!fullscreen)
            menu->SetWindowMenu();
    } else if (key == OF_KEY_ESC)
        ofExit();
    if (session.maze.rows.empty())
        return;
    player.key(key);
    if (key == OF_KEY_UP)
        session.move(0);
    if (key == OF_KEY_RIGHT)
        session.move(1);
    if (key == OF_KEY_DOWN)
        session.move(2);
    if (key == OF_KEY_LEFT)
        session.move(3);
    if (key == OF_KEY_RETURN) {
        player.confirm();
        if (!player.summary.empty())
            std::cout << player.summary << std::endl;
    }
}

void ofApp::draw() {
    const auto &session = player.session;
    using State = adaptive::Session;
    const Maze &maze = session.maze;
    ofSetColor(30);
    if (maze.rows.empty()) {
        ofDrawBitmapString("File > Open", 10, 20);
        return;
    }
    Cell a = session.start, b = session.goal;
    std::ostringstream line;
    line << "Start (" << a.x << "," << a.y << ")  Goal (" << b.x << "," << b.y << ")  "
         << lab::Player::title(player.selection) << "  1-9: algorithm  r: reset";
    ofDrawBitmapString(line.str(), 10, 18);
    ofDrawBitmapString(
        session.phase == State::Ready
            ? player.summary
            : (session.phase == State::Start ? "Arrows + Space: start" : "Arrows + Enter: goal"),
        10, 38);
    if (!player.previous.empty())
        ofDrawBitmapString("Previous: " + player.previous, 10, 73);
    std::ostringstream playback;
    playback << "p: replay/pause   n: step   +/- speed " << player.speed << "   edges " << player.visible
             << "/" << player.count();
    ofDrawBitmapString(playback.str(), 10, 92);
    const auto &result = session.result.selected;
    int h = (int)maze.rows.size(), w = (int)maze.rows.front().size();
    float scale = (std::min)((ofGetWidth() - 20.f) / (w - 1), (ofGetHeight() - 122.f) / (h - 1));
    if (scale <= 0)
        return;
    ofPushMatrix();
    ofTranslate(10, 108);
    ofScale(scale, scale);
    ofSetLineWidth(2);
    ofSetColor(60);
    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            if (maze.rows[y][x] == '-')
                ofDrawLine(x - 1, y, x + 1, y);
            if (maze.rows[y][x] == '|')
                ofDrawLine(x, y - 1, x, y + 1);
        }
    }
    ofSetColor(80, 180, 110);
    for (size_t i = 0; i < player.visible; i++) {
        const auto &e = result.edges[i];
        ofDrawLine(e.first.x, e.first.y, e.second.x, e.second.y);
    }
    ofSetColor(210, 55, 40);
    for (size_t i = 1; player.visible == player.count() && i < result.path.size(); i++) {
        Cell a = result.path[i - 1], b = result.path[i];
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
