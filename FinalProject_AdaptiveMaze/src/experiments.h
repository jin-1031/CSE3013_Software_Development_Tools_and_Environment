#pragma once
#include "adaptive.h"
#include <optional>
#include <limits>
namespace lab {
using namespace adaptive;
using namespace std;
using Clock = chrono::steady_clock;
inline double elapsed(Clock::time_point start) {
    return chrono::duration<double, micro>(Clock::now() - start).count();
}
struct Run {
    Result r;
    int distance = -1, expanded = 0, checks = 0, back = 0, peak = 0, extra = 0;
    double look = 0, prep = 0;
    size_t retained = 0, prepBytes = 0;
};

struct Grid {
    const Maze &m;
    int w, n;
    explicit Grid(const Maze &x) : m(x), w(x.rows[0].size() / 2), n(w * int(x.rows.size() / 2)) {}
    int id(Cell c) const { return c.y / 2 * w + c.x / 2; }
    Cell cell(int u) const { return {2 * (u % w) + 1, 2 * (u / w) + 1}; }
    int dist(int u, int v) const { return abs(u % w - v % w) + abs(u / w - v / w); }
    int next(int u, int d) const {
        const int offset[] = {-w, 1, w, -1};
        return u + offset[d];
    }
    bool open(int u, int d) const {
        auto p = cell(u);
        return m.rows[p.y + step[d].y / 2][p.x + step[d].x / 2] == ' ';
    }
};
struct Frame {
    int u;
    unsigned mask = 15;
};
struct Workspace {
    vector<unsigned> stamp;
    vector<unsigned char> directions;
    vector<Frame> queue;
    unsigned generation = 0;
    size_t bytes() const {
        return stamp.capacity() * sizeof(unsigned) + directions.capacity() +
               queue.capacity() * sizeof(Frame);
    }
    void begin(int n) {
        stamp.resize(n);
        directions.resize(n);
        queue.clear();
        if (++generation == 0) {
            fill(stamp.begin(), stamp.end(), 0);
            generation = 1;
        }
    }
};
inline bool memoryVariant(const string &key) {
    return key.size() > 1 && (key[0] == 'd' || key[0] == 'b') && key[1] == '_';
}
inline Run roomSearch(const Maze &m, Cell start, Cell goal, const string &key, Workspace &reusable) {
    Run z;
    auto &r = z.r;
    if (!inside(m, start) || !inside(m, goal))
        return z;
    Grid g(m);
    int a = g.id(start), b = g.id(goal);
    bool bfs = key[0] == 'b';
    string mode = key.substr(2);
    bool reuse = mode == "reuse", frames = mode == "frame" || (!bfs && mode == "fast"),
         linear = mode != "deque" && !(bfs && mode == "fast"), sorted = mode == "sort" || mode == "fast";
    bool visual = mode != "stats" && mode != "path";
    Workspace local;
    Workspace &s = reuse ? reusable : local;
    vector<Cell> xy;
    vector<int> ids;
    if (reuse) {
        z.retained = s.bytes();
        s.begin(g.n);
    } else if (mode == "cell")
        xy.assign(g.n, {-1, -1});
    else if (mode == "id")
        ids.assign(g.n, -1);
    else
        s.directions.assign(g.n, 255);
    auto visited = [&](int u) {
        if (reuse)
            return s.stamp[u] == s.generation;
        if (!xy.empty())
            return xy[u].x != -1;
        if (!ids.empty())
            return ids[u] != -1;
        return s.directions[u] != 255;
    };
    auto mark = [&](int u, int v, int d) {
        if (!xy.empty())
            xy[v] = g.cell(u);
        else if (!ids.empty())
            ids[v] = u;
        else {
            s.directions[v] = d ^ 2;
            if (reuse)
                s.stamp[v] = s.generation;
        }
    };
    auto parent = [&](int v) {
        if (!xy.empty())
            return g.id(xy[v]);
        if (!ids.empty())
            return ids[v];
        return g.next(v, s.directions[v]);
    };
    optional<deque<Frame>> dq;
    if (!linear)
        dq.emplace();
    if (mode == "reserve")
        s.queue.reserve(g.n);
    int head = 0;
    auto size = [&]() { return linear ? int(s.queue.size()) - head : int(dq->size()); };
    auto push = [&](int v) {
        if (linear)
            s.queue.push_back({v});
        else
            dq->push_back({v});
        z.peak = max(z.peak, size());
    };
    auto pop = [&]() {
        if (linear) {
            if (bfs)
                ++head;
            else
                s.queue.pop_back();
        } else if (bfs)
            dq->pop_front();
        else
            dq->pop_back();
    };
    mark(a, a, 0);
    push(a);
    r.rooms = 1;
    while (size()) {
        Frame &f = linear ? s.queue[bfs ? head : s.queue.size() - 1] : (bfs ? dq->front() : dq->back());
        int u = f.u;
        if (u == b) {
            for (int v = b;; v = parent(v)) {
                ++z.distance;
                if (mode != "stats")
                    r.path.push_back(g.cell(v));
                if (v == a)
                    break;
            }
            reverse(r.path.begin(), r.path.end());
            break;
        }
        ++r.iterations;
        int dirs[4], k = 0;
        if (!frames || f.mask == 15) {
            ++z.expanded;
            unsigned mask = 0;
            for (int d = 0; d < 4; ++d) {
                ++z.checks;
                if (!g.open(u, d) || visited(g.next(u, d)))
                    continue;
                mask |= 1u << d;
                dirs[k++] = d;
            }
            if (frames)
                f.mask = mask | 16;
        } else
            for (int d = 0; d < 4; d++)
                if ((f.mask & (1u << d)) && !visited(g.next(u, d)))
                    dirs[k++] = d;
        if (!k) {
            pop();
            if (!bfs)
                ++z.back;
            continue;
        }
        if (sorted) {
            for (int j = 1; j < k; ++j) {
                int d = dirs[j], i = j;
                while (i && g.dist(g.next(u, d), b) < g.dist(g.next(u, dirs[i - 1]), b)) {
                    dirs[i] = dirs[i - 1];
                    --i;
                }
                dirs[i] = d;
            }
        } else {
            // 한 칸 이동으로 맨해튼 거리는 정확히 1만큼 변한다.
            int tmp[4], left = 0, right = k;
            for (int j = 0; j < k; j++) {
                int d = dirs[j];
                if (g.dist(g.next(u, d), b) < g.dist(u, b))
                    tmp[left++] = d;
                else
                    tmp[--right] = d;
            }
            for (int j = 0; j < k; j++)
                dirs[j] = tmp[j < left ? j : k - 1 - (j - left)];
        }
        if (bfs)
            pop();
        else if (frames)
            f.mask &= ~(1u << dirs[0]);
        for (int i = 0; i < (bfs ? k : 1); i++) {
            int d = dirs[i], v = g.next(u, d);
            mark(u, v, d);
            ++r.rooms;
            if (visual)
                r.edges.emplace_back(g.cell(u), g.cell(v));
            push(v);
        }
    }
    return z;
}
inline vector<string> variants(bool sweep) {
    vector<string> v;
    for (string family : {"d_", "b_"}) {
        v.push_back(family + "fast");
        if (sweep)
            v.push_back(family + "byte");
        if (sweep)
            for (string k :
                 {"cell", "id", "reuse", "deque", "reserve", "frame", "sort", "stats", "path"})
                v.push_back(family + k);
    }
    return v;
}
} // namespace lab
