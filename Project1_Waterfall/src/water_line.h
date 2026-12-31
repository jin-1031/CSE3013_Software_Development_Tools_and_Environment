#pragma once
#include <istream>
#include <vector>

struct Dot { double x1, y1; };
struct LineSegment { double x1, y1, x2, y2; };

class WaterLine {
public:
    std::vector<LineSegment> lines;
    std::vector<Dot> dots, path;
    int selection = 0;
    void select(int offset) {
        if (dots.empty() || !path.empty()) return;
        int n = (int)dots.size();
        selection = (selection + offset + n) % n;
    }
    void stop() { path.clear(); }
    bool load(std::istream& in, int width, int height);
    void calculate_path(int index, double bottom);
};
