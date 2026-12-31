#pragma once
#include "routes.h"
namespace lab {
struct Prepared {
    Maze maze;
    Chains graph;
    bool compressed;
    vector<unsigned char> pinned;
    Prepared(const Maze &original, const vector<int> &terminals, bool prune, bool compress)
        : maze(original), compressed(compress) {
        Grid g(maze);
        pinned.resize(g.n);
        for (int u : terminals)
            pinned.at(u) = 1;
        vector<int> degree(g.n);
        for (int u = 0; u < g.n; u++)
            for (int d = 0; d < 4; d++)
                degree[u] += g.open(u, d);
        if (prune) {
            queue<int> leaves;
            auto enqueue = [&](int u) {
                if (!pinned[u] && degree[u] == 1)
                    leaves.push(u);
            };
            for (int u = 0; u < g.n; u++)
                enqueue(u);
            while (!leaves.empty()) {
                int u = leaves.front();
                leaves.pop();
                for (int d = 0; d < 4; d++)
                    if (g.open(u, d)) {
                        int v = g.next(u, d);
                        auto p = g.cell(u);
                        maze.rows[p.y + step[d].y / 2][p.x + step[d].x / 2] = d % 2 ? '|' : '-';
                        --degree[u];
                        --degree[v];
                        enqueue(v);
                        break;
                    }
            }
        }
        if (!compress)
            return;
        // 선분의 방향열을 보존하여 꺾인 통로와 평행 간선을 구분한다.
        for (int u = 0; u < g.n; u++) {
            graph.begin.push_back(graph.edges.size());
            if (!pinned[u] && degree[u] == 2)
                continue;
            for (int d = 0; d < 4; d++)
                if (g.open(u, d)) {
                    int offset = graph.steps.size(), v = u, dir = d;
                    do {
                        graph.steps.push_back(dir);
                        v = g.next(v, dir);
                        if (pinned[v] || degree[v] != 2)
                            break;
                        for (int t = 0; t < 4; t++)
                            if (t != (dir ^ 2) && g.open(v, t)) {
                                dir = t;
                                break;
                            }
                    } while (true);
                    graph.edges.push_back({v, offset, int(graph.steps.size()) - offset});
                }
        }
        graph.begin.push_back(graph.edges.size());
    }
    Run query(int a, int b, const string &policy) const {
        Grid g(maze);
        if (!pinned.at(a) || !pinned.at(b))
            throw invalid_argument("unregistered endpoints");
        if (policy == "Adaptive") {
            Workspace w;
            return roomSearch(maze, g.cell(a), g.cell(b), policy, w, compressed ? &graph : nullptr);
        }
        if (!compressed)
            return route(maze, g.cell(a), g.cell(b), policy);
        Run z;
        auto &r = z.r;
        using Item = tuple<int, int, int>;
        priority_queue<Item, vector<Item>, greater<Item>> heap;
        vector<int> dist(g.n, g.n), incoming(g.n, -1), parent(g.n, -1);
        vector<char> reached(g.n);
        reached[a] = 1;
        r.rooms = 1;
        dist[a] = 0;
        heap.emplace(0, 0, a);
        z.peak = 1;
        auto trace = [&](int v, Arc e, bool path) {
            for (int j = 0; j < e.length; ++j) {
                int t = g.next(v, graph.steps[e.offset + j]);
                if (path)
                    r.path.push_back(g.cell(t));
                else {
                    r.edges.emplace_back(g.cell(v), g.cell(t));
                    if (!reached[t]) {
                        ++r.rooms;
                        reached[t] = 1;
                    }
                }
                v = t;
            }
        };
        while (!heap.empty()) {
            auto [f, neg, u] = heap.top();
            heap.pop();
            if (-neg != dist[u])
                continue;
            if (u == b) {
                vector<int> ends;
                for (int v = b; v != a; v = parent[v])
                    ends.push_back(v);
                r.path.push_back(g.cell(a));
                for (auto it = ends.rbegin(); it != ends.rend(); ++it)
                    trace(parent[*it], graph.edges[incoming[*it]], true);
                break;
            }
            ++z.expanded;
            for (int i = graph.begin[u]; i < graph.begin[u + 1]; i++) {
                ++z.checks;
                auto e = graph.edges[i];
                int v = e.end, cost = dist[u] + e.length;
                if (cost >= dist[v])
                    continue;
                dist[v] = cost;
                parent[v] = u;
                incoming[v] = i;
                trace(u, e, false);
                heap.emplace(cost + (policy == "astar" ? g.dist(v, b) : 0), -cost, v);
                z.peak = max(z.peak, int(heap.size()));
            }
        }
        return z;
    }
};
} // namespace lab
