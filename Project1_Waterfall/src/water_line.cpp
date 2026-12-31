#include "water_line.h"
#include <algorithm>
#include <utility>

bool WaterLine::load(std::istream& in, int width, int height) {
    WaterLine scene;
    auto inside = [=](double x, double y) {
        return x >= 0 && x <= width && y >= 0 && y <= height;
    };
    int count;
    if (!(in >> count) || count < 0) return false;
    for (int i = 0; i < count; i++) {
        LineSegment s;
        if (!(in >> s.x1 >> s.y1 >> s.x2 >> s.y2) ||
            !inside(s.x1, s.y1) || !inside(s.x2, s.y2) ||
            s.x1 == s.x2 || s.y1 == s.y2) return false;
        scene.lines.push_back(s);
    }
    if (!(in >> count) || count < 1) return false;
    for (int i = 0; i < count; i++) {
        Dot p;
        if (!(in >> p.x1 >> p.y1) || !inside(p.x1, p.y1)) return false;
        scene.dots.push_back(p);
    }
    in >> std::ws;
    if (!in.eof()) return false;
    *this = std::move(scene);
    return true;
}

void WaterLine::calculate_path(int index, double bottom) {
    Dot p = dots.at(index);
    path = {p};
    while (p.y1 < bottom) {
        double hit = bottom;
        Dot end{};
        for (const auto& s : lines) {
            // 끝점에서는 같은 선분을 다시 타지 않고 수직으로 떨어진다.
            if (p.x1 <= std::min(s.x1, s.x2) || p.x1 >= std::max(s.x1, s.x2)) continue;
            double y = s.y1 + (p.x1 - s.x1) * (s.y2 - s.y1) / (s.x2 - s.x1);
            if (y >= p.y1 && y < hit) {
                hit = y;
                end = s.y1 > s.y2 ? Dot{s.x1, s.y1} : Dot{s.x2, s.y2};
            }
        }
        if (hit > p.y1) path.push_back({p.x1, hit});
        if (hit == bottom) break;
        p = end;
        path.push_back(p);
    }
}
