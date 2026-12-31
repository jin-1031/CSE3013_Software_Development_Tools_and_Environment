#include "../../FinalProject_AdaptiveMaze/src/player.h"
#include <cassert>
#include <sstream>
int main() {
    lab::Player ui;
    std::istringstream file("+-+-+\n|   |\n+ + +\n|   |\n+-+-+\n");
    assert(ui.load(file));
    ui.key(' ');
    ui.session.move(1);
    ui.session.move(2);
    ui.confirm();
    for (int i = 0; i < 9; ++i) {
        ui.key('1' + i);
        assert(ui.session.result.selected.length() == 2 && !ui.previous.empty());
        assert(ui.session.result.permutations == (i < 2 ? 24 : 0));
        ui.key('n');
        assert(ui.visible == 1 && !ui.playing);
        ui.key('p');
        ui.key('-');
        ui.key('+');
        ui.tick();
        assert(ui.visible == ui.count() && !ui.playing);
        ui.key('p');
        ui.key('p');
        assert(!ui.visible && !ui.playing);
        std::istringstream bad("");
        assert(!ui.load(bad) && ui.session.result.selected.length() == 2);
    }
    ui.key('r');
    assert(!ui.count() && ui.previous.empty());
    std::istringstream single("+-+\n| |\n+-+\n");
    assert(ui.load(single));
    ui.key(' ');
    ui.confirm();
    for (int i = 0; i < 9; i++) {
        ui.choose(i);
        assert(ui.session.result.selected.length() == 0);
    }
    std::istringstream blocked("+-+-+\n| | |\n+-+-+\n");
    assert(ui.load(blocked));
    ui.key(' ');
    ui.session.move(1);
    ui.confirm();
    for (int i = 0; i < 9; i++) {
        ui.choose(i);
        assert(ui.session.result.selected.length() == -1);
    }
}
