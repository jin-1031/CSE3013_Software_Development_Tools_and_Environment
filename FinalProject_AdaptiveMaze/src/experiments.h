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
    explicit Grid(const Maze &x) : m(x), w(int(x.rows[0].size() / 2)), n(w * int(x.rows.size() / 2)) {}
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
struct Probe {
    int best, last, depth = 0, fan = 0, first = 0;
    bool goal = false, dead = false;
};
struct Preview {
    vector<unsigned> tag;
    unsigned token = 0;
    template <class Seen>
    Probe inspect(const Grid &g, int v, int b, int depth, int budget, Seen seen, Run &z) {
        if (tag.empty())
            tag.resize(g.n);
        if (++token == 0) {
            fill(tag.begin(), tag.end(), 0);
            token = 1;
        }
        // 국소 FIFO의 표시는 실제 방문 배열에 쓰지 않는다.
        pair<int, int> todo[64];
        todo[0] = {v, 1};
        tag[v] = token;
        int n = 1;
        Probe p{g.dist(v, b), g.dist(v, b)};
        for (int i = 0; i < n; i++) {
            auto [u, l] = todo[i];
            ++z.extra;
            int dist = g.dist(u, b);
            p.best = min(p.best, dist);
            if (l > p.depth) {
                p.depth = l;
                p.last = dist;
            } else
                p.last = min(p.last, dist);
            if (!dist) {
                p.goal = true;
                break;
            }
            int fan = 0;
            for (int d = 0; d < 4; d++) {
                ++z.checks;
                if (!g.open(u, d))
                    continue;
                int t = g.next(u, d);
                if (seen(t) || tag[t] == token)
                    continue;
                ++fan;
                if (l < depth && n < budget) {
                    tag[t] = token;
                    todo[n++] = {t, l + 1};
                }
            }
            if (i == 0)
                p.first = fan;
            if (l == depth)
                p.fan += fan;
        }
        p.dead = !p.goal && n < budget && p.fan == 0;
        return p;
    }
};
inline double score(const Probe &p, int start, int nearDist, char rule) {
    if (p.goal)
        return -1e8 + p.depth;
    switch (rule) {
    case 'm':
        return p.best;
    case 'l':
        return p.last;
    case 'r':
        return double(p.last - start) / p.depth;
    case 'x':
        return nearDist + 4 * p.dead;
    case 'f':
        return nearDist - 0.5 * p.fan;
    default:
        return nearDist;
    }
}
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
struct Arc {
    int end, offset, length;
};
struct Chains {
    vector<int> begin;
    vector<Arc> edges;
    vector<unsigned char> steps;
};
inline Run roomSearch(const Maze &m, Cell start, Cell goal, const string &key, Workspace &reusable,
                      const Chains *chains = nullptr) {
    Run z;
    auto &r = z.r;
    if (!inside(m, start) || !inside(m, goal))
        return z;
    Grid g(m);
    int a = g.id(start), b = g.id(goal);
    bool bfs = key[0] == 'b';
    bool adapt = key[0] == 'A', look = key[0] == 'L' || adapt;
    double recent = 0;
    int previous = -1;
    Preview preview;
    string mode = look ? "fast" : key.substr(2);
    int depth = look && !adapt ? stoi(key.substr(2)) : 1;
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
        if (adapt)
            recent = recent * .875 + .125 * (!k);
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
        if (adapt && k > 1) {
            auto t = Clock::now();
            previous = u == a ? -1 : (s.directions[u] ^ 2);
            bool tied = g.dist(g.next(u, dirs[0]), b) == g.dist(g.next(u, dirs[1]), b);
            bool costly = z.extra > z.expanded * 2 + 8;
            bool branch = key != "Abranch" && k >= 3;
            double stress = key == "Arecent" ? 0 : recent;
            bool fixed = key == "Adepth", variable = key != "Aweight";
            int levels = fixed ? 3 : 1 + (tied ? 1 : 0) + branch + (stress > .25 ? 2 : 0);
            if (key != "Afree" && costly && !fixed)
                levels = 1;
            int budget = key == "Afree" ? 64 : (key == "Atight" ? 3 : 8);
            double best = 1e9;
            int winner = 0;
            if (key == "Acheap" && !tied && stress < .2)
                levels = 0;
            for (int j = 0; levels && j < k; j++) {
                int d = dirs[j], v = g.next(u, d);
                auto p = preview.inspect(g, v, b, levels, budget, visited, z);
                double away = (g.dist(v, b) - g.dist(u, b) + 1) / 2.;
                double risk = p.dead ? 1. : 0., turn = (previous >= 0 && d != previous),
                       mobility = p.first / 3.;
                double ahead = double(p.best - g.dist(u, b)) / levels;
                double cost = (key == "Adistance" ? 0 : away) +
                              (key == "Adead" ? 0 : risk * (variable ? 1.25 + stress : 1.25)) +
                              (key == "Aturn" ? 0 : .12 * turn) -
                              (key == "Amobility" ? 0 : .20 * mobility) +
                              (key == "Alook" ? 0 : (variable ? .65 + stress : .65) * ahead);
                if (p.goal)
                    cost = -100 + p.depth;
                if (cost < best) {
                    best = cost;
                    winner = j;
                }
            }
            swap(dirs[0], dirs[winner]);
            z.look += elapsed(t);
        } else if (look && k > 1) {
            auto startTime = Clock::now();
            double best = 1e12;
            int choice = 0;
            for (int j = 0; j < k; j++) {
                int v = g.next(u, dirs[j]);
                auto probe = preview.inspect(g, v, b, depth, 64, visited, z);
                double cost = score(probe, g.dist(u, b), g.dist(v, b), key[1]);
                if (cost < best) {
                    best = cost;
                    choice = j;
                }
            }
            swap(dirs[0], dirs[choice]);
            z.look += elapsed(startTime);
        }
        if (bfs)
            pop();
        else if (frames)
            f.mask &= ~(1u << dirs[0]);
        for (int i = 0; i < (bfs ? k : 1); i++) {
            int d = dirs[i], v = g.next(u, d);
            if (chains) {
                for (int j = chains->begin[u]; j < chains->begin[u + 1]; ++j) {
                    auto e = chains->edges[j];
                    if (chains->steps[e.offset] != d)
                        continue;
                    int from = u;
                    for (int t = 0; t < e.length; t++) {
                        int dir = chains->steps[e.offset + t];
                        v = g.next(from, dir);
                        if (visited(v))
                            break;
                        mark(from, v, dir);
                        ++r.rooms;
                        r.edges.emplace_back(g.cell(from), g.cell(v));
                        from = v;
                        if (t + 1 == e.length)
                            push(v);
                    }
                    break;
                }
            } else {
                mark(u, v, d);
                ++r.rooms;
                if (visual)
                    r.edges.emplace_back(g.cell(u), g.cell(v));
                push(v);
            }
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
    v.push_back("Adaptive");
    v.push_back("Lm2");
    if (sweep)
        for (string k : {"distance", "dead", "turn", "mobility", "look", "branch", "recent", "weight",
                         "depth", "free", "tight", "cheap"})
            v.push_back("A" + k);
    if (sweep)
        for (char c : string("mlrxfg"))
            for (int d : {1, 2, 3, 4, 5, 8, 12})
                if (c != 'm' || d != 2)
                    v.push_back(string("L") + c + to_string(d));
    return v;
}
} // namespace lab
