#pragma once
#include "../../FinalProject_AdaptiveMaze/src/adaptive.h"
#include <random>
#include <numeric>
#include <queue>
#include <cassert>
#include <sstream>
#include <iostream>
#include <iomanip>
#include <map>
namespace lab {
using namespace std;
using namespace adaptive;
const vector<string> types = {"binary", "eller", "backtracker", "prim", "kruskal", "braid",
                              "open",   "U",     "snake",       "comb", "loops",   "split"};

struct DSU {
    vector<int> p;
    DSU(int n) : p(n) { iota(p.begin(), p.end(), 0); }
    int root(int i) {
        while (i != p[i])
            i = p[i] = p[p[i]];
        return i;
    }
    bool join(int a, int b) {
        a = root(a);
        b = root(b);
        p[a] = b;
        return a != b;
    }
};
struct World {
    int w, h, n;
    Maze m;
    Cell cell(int u) const { return {2 * (u % w) + 1, 2 * (u / w) + 1}; }
    int id(Cell p) const { return p.y / 2 * w + p.x / 2; }
    bool linked(int a, int b) const {
        auto p = cell(a), q = cell(b);
        return m.rows[(p.y + q.y) / 2][(p.x + q.x) / 2] == ' ';
    }
    void link(int a, int b) {
        auto p = cell(a), q = cell(b);
        m.rows[(p.y + q.y) / 2][(p.x + q.x) / 2] = ' ';
    }
    template <class F> void neighbors(int u, F f) const {
        if (u >= w)
            f(u - w);
        if (u % w < w - 1)
            f(u + 1);
        if (u + w < n)
            f(u + w);
        if (u % w)
            f(u - 1);
    }
    int degree(int u) const {
        int d = 0;
        neighbors(u, [&](int v) { d += linked(u, v); });
        return d;
    }

    World(int x, int y, string kind, unsigned seed) : w(x), h(y), n(x * y) {
        mt19937 r(seed);
        for (int i = 0; i <= 2 * h; i++) {
            string row;
            for (int j = 0; j <= 2 * w; j++)
                row += i % 2 ? (j % 2 ? ' ' : '|') : (j % 2 ? '-' : '+');
            m.rows.push_back(row);
        }
        if (kind == "eller") {
            // Project 3의 집합별 수직 통로 규칙을 메모리에서 적용한다.
            DSU d(n);
            for (int i = 0; i < n; i += w) {
                for (int j = i + 1; j < i + w; j++)
                    if ((i + w == n || r() % 2) && d.join(j - 1, j))
                        link(j - 1, j);
                if (i + w == n)
                    break;
                map<int, vector<int>> groups;
                for (int j = i; j < i + w; j++)
                    groups[d.root(j)].push_back(j);
                for (auto &[k, g] : groups) {
                    int forced = g[r() % g.size()];
                    for (int j : g)
                        if (j == forced || r() % 2) {
                            link(j, j + w);
                            d.join(j, j + w);
                        }
                }
            }
        } else if (kind == "kruskal") {
            vector<pair<int, int>> e;
            DSU d(n);
            for (int u = 0; u < n; u++)
                neighbors(u, [&](int v) {
                    if (u < v)
                        e.emplace_back(u, v);
                });
            shuffle(e.begin(), e.end(), r);
            for (auto [a, b] : e)
                if (d.join(a, b))
                    link(a, b);
        } else if (kind == "prim" || kind == "backtracker" || kind == "braid" || kind == "loops") {
            vector<char> seen(n);
            vector<int> pending{int(r() % n)};
            seen[pending[0]] = 1;
            while (!pending.empty()) {
                int i = kind == "prim" ? r() % pending.size() : pending.size() - 1;
                int u = pending[i], v = -1, k = 0;
                neighbors(u, [&](int a) {
                    if (!seen[a] && r() % ++k == 0)
                        v = a;
                });
                if (v < 0) {
                    pending[i] = pending.back();
                    pending.pop_back();
                    continue;
                }
                link(u, v);
                seen[v] = 1;
                pending.push_back(v);
            }
            if (kind == "braid")
                for (int u = 0; u < n; u++)
                    if (degree(u) == 1) {
                        int v = -1, k = 0;
                        neighbors(u, [&](int a) {
                            if (!linked(u, a) && r() % ++k == 0)
                                v = a;
                        });
                        if (v >= 0)
                            link(u, v);
                    }
            if (kind == "loops")
                for (int u = 0; u < n; u++)
                    neighbors(u, [&](int v) {
                        if (u < v && r() % 3)
                            link(u, v);
                    });
        } else
            for (int u = 0; u < n; u++) {
                int a = u % w, b = u / w;
                if (kind == "binary") {
                    if (a && (!b || r() % 2))
                        link(u, u - 1);
                    else if (b)
                        link(u, u - w);
                    continue;
                }
                bool left = a, up = b;
                if (kind == "split") {
                    if (w > 1 && a == w / 2)
                        left = false;
                    if (w == 1 && b == h / 2)
                        up = false;
                }
                if (kind == "snake")
                    up = b && a == (b % 2 ? w - 1 : 0);
                if (kind == "comb") {
                    left = a && b % 2 == 0;
                    up = b && (b % 2 || a == 0);
                }
                if (kind == "U" && w >= 4 && h >= 4) {
                    if ((a == w / 4 || a == 3 * w / 4) && b >= h / 4 && b < 3 * h / 4)
                        left = false;
                    if (b == 3 * h / 4 && a >= w / 4 && a < 3 * w / 4)
                        up = false;
                }
                if (left)
                    link(u, u - 1);
                if (up)
                    link(u, u - w);
            }
        stringstream in;
        for (auto &l : m.rows)
            in << l << '\n';
        if (!m.load(in))
            throw runtime_error("invalid generator");
    }
    string structure() const {
        DSU d(n);
        int e = 0, dead = 0, cross = 0, ends = 0, cycles = 0;
        for (int u = 0; u < n; u++) {
            int k = degree(u);
            dead += k == 1;
            cross += k > 2;
            if (k != 2)
                ends += k;
            neighbors(u, [&](int v) {
                if (v > u && linked(u, v)) {
                    ++e;
                    cycles += !d.join(u, v);
                }
            });
        }
        ostringstream s;
        s << n << ',' << e << ',' << double(dead) / n << ',' << double(cross) / n << ','
          << (ends ? 2. * e / ends : e) << ',' << 2. * e / n << ',' << cycles;
        return s.str();
    }
    int reference(int a, int b) const {
        vector<int> d(n, -1);
        queue<int> q;
        q.push(a);
        d[a] = 0;
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            if (u == b)
                return d[u];
            neighbors(u, [&](int v) {
                if (d[v] < 0 && linked(u, v)) {
                    d[v] = d[u] + 1;
                    q.push(v);
                }
            });
        }
        return -1;
    }
    pair<int, int> query(int i, unsigned seed) const {
        mt19937 r(seed);
        int c = h / 2 * w + w / 2;
        switch (i % 10) {
        case 0:
            return {0, n - 1};
        case 1:
            return {n - 1, 0};
        case 2:
            return {c, 0};
        case 3:
            return {0, c};
        case 4:
            return {c, min(c + 1, n - 1)};
        case 5:
            return {int(r() % n), int(r() % n)};
        case 6:
            return {c, c - w * (h / 4)};
        case 7:
            return {w - 1, n - w};
        case 8:
            return {w / 2, w + w / 2};
        default:
            return {c, (3 * h / 4) * w + w / 2};
        }
    }
};
} // namespace lab
