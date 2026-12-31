#pragma once
#include "../../Project3_Maze/Visualizer/src/maze.h"
#include <array>
#include <chrono>
#include <cstdlib>

namespace adaptive {
using Order = std::array<int, 4>;
constexpr Order standard{0, 1, 2, 3};
constexpr Cell step[] = {{0,-2}, {2,0}, {0,2}, {-2,0}};

struct Result {
    int iterations = 0, rooms = 0;
    double microseconds = 0;
    std::vector<std::pair<Cell, Cell>> edges;
    std::vector<Cell> path;
    int length() const { return (int)path.size() - 1; }
};

inline bool inside(const Maze& m, Cell p) {
    return !m.rows.empty() && p.x > 0 && p.y > 0 && p.x % 2 && p.y % 2 &&
           p.y < (int)m.rows.size()-1 && p.x < (int)m.rows[0].size()-1;
}

inline Result search(const Maze& m, Cell start, Cell goal, bool bfs,
                     bool dynamic, Order order = standard) {
    Result r;
    if (!inside(m, start) || !inside(m, goal)) return r;
    using Clock = std::chrono::steady_clock;
    auto begin = Clock::now();
    int width = (int)m.rows[0].size();
    auto index = [width](Cell p) { return p.y * width + p.x; };
    auto distance = [goal](Cell p) { return std::abs(p.x-goal.x) + std::abs(p.y-goal.y); };
    std::vector<Cell> parent(width * m.rows.size(), {-1,-1});
    std::deque<Cell> pending{start};
    parent[index(start)] = start;
    r.rooms = 1;
    while (!pending.empty()) {
        Cell p = bfs ? pending.front() : pending.back();
        if (index(p) == index(goal)) {
            while (index(p) != index(start)) {
                r.path.push_back(p);
                p = parent[index(p)];
            }
            r.path.push_back(start);
            std::reverse(r.path.begin(), r.path.end());
            break;
        }
        ++r.iterations;
        std::array<Cell, 4> candidates{};
        int n = 0;
        for (int dir : order) {
            Cell q{p.x + step[dir].x, p.y + step[dir].y};
            if (!inside(m,q) || parent[index(q)].x != -1 ||
                m.rows[(p.y+q.y)/2][(p.x+q.x)/2] != ' ') continue;
            // 같은 거리에서는 기존 방향 순서를 유지한다.
            int j = n++;
            while (dynamic && j && distance(q) < distance(candidates[j-1])) {
                candidates[j] = candidates[j-1];
                --j;
            }
            candidates[j] = q;
        }
        if (bfs) pending.pop_front();
        else if (!n) pending.pop_back();
        // DFS는 한 칸만 전진한다. BFS는 같은 부모의 자식을 큐 뒤에 붙인다.
        for (int i = 0; i < n; ++i) {
            Cell q = candidates[i];
            pending.push_back(q);
            parent[index(q)] = p;
            ++r.rooms;
            r.edges.emplace_back(p,q);
            if (!bfs) break;
        }
    }
    r.microseconds = std::chrono::duration<double,std::micro>(Clock::now()-begin).count();
    return r;
}

struct Comparison {
    Result selected;
    double mean = 0;
    int worst = 0, permutations = 0;
};

inline Comparison compare(const Maze& m, Cell a, Cell b, bool bfs) {
    Comparison c;
    c.selected = search(m,a,b,bfs,true);
    Order order = standard;
    do {
        int count = search(m,a,b,bfs,false,order).iterations;
        c.mean += count;
        c.worst = (std::max)(count,c.worst);
        ++c.permutations;
    } while (std::next_permutation(order.begin(), order.end()));
    c.mean /= c.permutations;
    return c;
}

struct Session {
    Maze maze;
    Cell start{1,1}, goal{1,1};
    enum Phase { Start, Goal, Ready } phase = Start;
    bool bfs = false;
    Comparison result;

    bool load(std::istream& input) {
        Maze candidate;
        if (!candidate.load(input)) return false;
        maze = std::move(candidate);
        reset();
        return true;
    }
    void reset() {
        start = goal = {1,1};
        phase = Start;
        result = {};
    }
    void move(int dir) {
        if (phase == Ready || dir < 0 || dir >= 4) return;
        Cell& p = phase == Start ? start : goal;
        Cell q{p.x + step[dir].x, p.y + step[dir].y};
        if (inside(maze,q)) p = q;
    }
    void run(bool breadthFirst) {
        bfs = breadthFirst;
        if (phase == Ready) result = compare(maze,start,goal,bfs);
    }
};
}
