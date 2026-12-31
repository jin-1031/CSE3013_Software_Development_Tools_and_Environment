#pragma once
#include <istream>
#include <vector>

struct Dot { double x1, y1; };
struct LineSegment { double x1, y1, x2, y2; };

class WaterLine {
public:
    std::vector<LineSegment> lines;
    std::vector<Dot> dots, path;
    bool load(std::istream& in, int width, int height);
    void calculate_path(int index, double bottom);
};
