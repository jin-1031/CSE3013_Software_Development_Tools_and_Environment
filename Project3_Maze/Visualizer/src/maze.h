#pragma once
#include <algorithm>
#include <deque>
#include <istream>
#include <string>
#include <utility>
#include <vector>

struct Cell { int x, y; };

struct Maze {
    std::vector<std::string> rows;
    std::vector<std::pair<Cell, Cell>> visitedEdges;
    std::vector<Cell> path;

    bool load(std::istream& input) {
        std::vector<std::string> data;
        std::string line;
        while (std::getline(input, line)) {
            if (!line.empty() && line.back() == '\r') line.pop_back();
            if (line.size() < 3 || line.size() % 2 == 0 ||
                (!data.empty() && line.size() != data.front().size())) return false;
            if ((data.size() + 1) * line.size() > 6100000) return false;
            data.push_back(line);
        }
        if (input.bad() || data.size() < 3 || data.size() % 2 == 0) return false;
        for (size_t y = 0; y < data.size(); y++) {
            for (size_t x = 0; x < data[y].size(); x++) {
                char c = data[y][x];
                bool border = !x || !y || x + 1 == data[y].size() || y + 1 == data.size();
                if (y % 2 == 0 && x % 2 == 0) {
                    if (c != '+') return false;
                } else if (x % 2 && y % 2) {
                    if (c != ' ') return false;
                } else if (c != (y % 2 ? '|' : '-') && (border || c != ' ')) return false;
            }
        }
        rows.swap(data);
        visitedEdges.clear();
        path.clear();
        return true;
    }

    bool search(bool breadthFirst) {
        visitedEdges.clear();
        path.clear();
        if (rows.empty()) return false;
        int h = (int)rows.size(), w = (int)rows[0].size();
        std::vector<Cell> parent(w * h, {-1, -1});
        parent[w + 1] = {1, 1};
        std::deque<Cell> pending{{1, 1}};
        const Cell steps[] = {{0, 2}, {2, 0}, {0, -2}, {-2, 0}};
        while (!pending.empty()) {
            Cell p = breadthFirst ? pending.front() : pending.back();
            if (p.x == w - 2 && p.y == h - 2) {
                while (p.x != 1 || p.y != 1) {
                    path.push_back(p);
                    p = parent[p.y * w + p.x];
                }
                path.push_back({1, 1});
                std::reverse(path.begin(), path.end());
                return true;
            }
            if (breadthFirst) pending.pop_front();
            bool moved = false;
            for (Cell step : steps) {
                Cell q{p.x + step.x, p.y + step.y};
                if (q.x < 1 || q.y < 1 || q.x >= w || q.y >= h) continue;
                Cell& prev = parent[q.y * w + q.x];
                if (prev.x != -1 || rows[(q.y+p.y)/2][(q.x+p.x)/2] != ' ') continue;
                prev = p;
                visitedEdges.push_back({p, q});
                pending.push_back(q);
                moved = true;
                if (!breadthFirst) break; // DFS는 한 방향으로 먼저 진행한다.
            }
            if (!breadthFirst && !moved) pending.pop_back();
        }
        return false;
    }
};
