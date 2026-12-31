#pragma once
#include "experiments.h"
#include <queue>
#include <tuple>
#include <functional>
namespace lab {
inline void recover(const Grid &g, Result &r, const vector<int> &parent, int u) {
    while (true) {
        r.path.push_back(g.cell(u));
        if (parent[u] == u)
            break;
        u = parent[u];
    }
    reverse(r.path.begin(), r.path.end());
}
inline Run bidirectional(const Grid &g, int a, int b) {
    Run z;
    auto &r = z.r;
    vector<int> parent[2], dist[2];
    deque<int> pending[2];
    for (int i : {0, 1}) {
        int v = i ? b : a;
        parent[i].resize(g.n, -1);
        dist[i].resize(g.n, -1);
        parent[i][v] = v;
        dist[i][v] = 0;
        pending[i].push_back(v);
    }
    int meet = a == b ? a : -1, best = a == b ? 0 : g.n;
    r.rooms = a == b ? 1 : 2;
    z.peak = 2;
    while (!pending[0].empty() && !pending[1].empty()) {
        // 두 다음 층의 깊이 합보다 짧은 경로는 이미 만났어야 한다.
        if (dist[0][pending[0].front()] + dist[1][pending[1].front()] >= best && meet >= 0)
            break;
        int i = pending[0].size() <= pending[1].size() ? 0 : 1;
        auto &q = pending[i];
        auto &d = dist[i];
        for (int count = int(q.size()); count--;) {
            int u = q.front();
            q.pop_front();
            ++z.expanded;
            for (int k = 0; k < 4; k++) {
                ++z.checks;
                if (!g.open(u, k))
                    continue;
                int v = g.next(u, k);
                if (d[v] >= 0)
                    continue;
                d[v] = d[u] + 1;
                parent[i][v] = u;
                q.push_back(v);
                r.edges.emplace_back(g.cell(u), g.cell(v));
                if (dist[1 - i][v] < 0)
                    ++r.rooms;
                else if (d[v] + dist[1 - i][v] < best) {
                    best = d[v] + dist[1 - i][v];
                    meet = v;
                }
            }
            z.peak = max(z.peak, int(q.size() + pending[1 - i].size()));
        }
    }
    if (meet >= 0) {
        recover(g, r, parent[0], meet);
        while (meet != b) {
            meet = parent[1][meet];
            r.path.push_back(g.cell(meet));
        }
    }
    return z;
}
inline Run route(const Maze &m, Cell start, Cell goal, const string &policy) {
    Run z;
    if (!inside(m, start) || !inside(m, goal))
        return z;
    Grid g(m);
    int a = g.id(start), b = g.id(goal);
    if (policy == "bi")
        return bidirectional(g, a, b);
    auto &r = z.r;
    bool greedy = policy == "greedy", astar = policy == "astar";
    using Entry = tuple<int, int, int>;
    priority_queue<Entry, vector<Entry>, greater<Entry>> pending;
    vector<int> cost(g.n, g.n), parent(g.n, -1);
    auto add = [&](int v) {
        int h = g.dist(v, b);
        pending.emplace(greedy ? h : cost[v] + (astar ? h : 0), -cost[v], v);
        z.peak = max(z.peak, int(pending.size()));
    };
    cost[a] = 0;
    parent[a] = a;
    add(a);
    r.rooms = 1;
    while (!pending.empty()) {
        auto [priority, neg, u] = pending.top();
        pending.pop();
        if (-neg != cost[u])
            continue;
        if (u == b) {
            recover(g, r, parent, b);
            break;
        }
        ++z.expanded;
        for (int d = 0; d < 4; d++) {
            ++z.checks;
            if (!g.open(u, d))
                continue;
            int v = g.next(u, d);
            if (cost[v] <= cost[u] + 1 || (greedy && parent[v] >= 0))
                continue;
            if (parent[v] < 0)
                ++r.rooms;
            cost[v] = cost[u] + 1;
            parent[v] = u;
            r.edges.emplace_back(g.cell(u), g.cell(v));
            add(v);
        }
    }
    return z;
}
} // namespace lab
