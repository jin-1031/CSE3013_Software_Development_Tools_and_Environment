#include "world.h"
#include "../../FinalProject_AdaptiveMaze/src/compact.h"
int main() {
    using namespace lab;
    cout << "kind,pattern,count,policy,transform,rep,prep,per_query,total,break_even\n";
    mt19937 rng(42);
    for (auto kind : types) {
        World w(20, 20, kind, 111);
        for (string pattern : {"repeat", "from", "pairs"}) {
            vector<int> pins, ref;
            vector<pair<int, int>> pairs;
            // 미리 알려진 최대 열 쌍을 순환한다. 새 단말 집합마다 재구축한다.
            for (int j = 0; j < 10; j++) {
                int a = pattern == "pairs" ? rng() % w.n : 0,
                    b = pattern == "repeat" ? w.n - 1 : rng() % w.n;
                pins.push_back(a);
                pins.push_back(b);
                pairs.emplace_back(a, b);
                ref.push_back(w.reference(a, b));
            }
            for (int count : {10, 100, 1000})
                for (string policy : {"Adaptive", "astar", "dijkstra"})
                    for (int rep = -1; rep < 3; rep++) {
                        struct Cost {
                            double prep = 0, us = 0;
                        };
                        array<Cost, 4> times;
                        array<int, 4> order{0, 1, 2, 3};
                        shuffle(order.begin(), order.end(), rng);
                        for (int mask : order) {
                            optional<Prepared> work;
                            auto begin = Clock::now();
                            if (mask)
                                work.emplace(w.m, pins, mask & 1, mask & 2);
                            if (mask)
                                times[mask].prep = elapsed(begin);
                            for (int j = 0; j < count; j++) {
                                auto [a, b] = pairs[j % 10];
                                auto p = w.cell(a), q = w.cell(b);
                                Workspace space;
                                auto t = Clock::now();
                                auto r = mask                   ? work->query(a, b, policy)
                                         : policy == "Adaptive" ? roomSearch(w.m, p, q, policy, space)
                                                                : route(w.m, p, q, policy);
                                times[mask].us += elapsed(t);
                                assert((r.r.length() < 0) == (ref[j % 10] < 0));
                                if (policy != "Adaptive")
                                    assert(r.r.length() == ref[j % 10]);
                                if (!r.r.path.empty()) {
                                    assert(w.id(r.r.path.front()) == a && w.id(r.r.path.back()) == b);
                                    for (size_t i = 1; i < r.r.path.size(); i++) {
                                        auto u = r.r.path[i - 1], v = r.r.path[i];
                                        assert(inside(w.m, v) && abs(u.x - v.x) + abs(u.y - v.y) == 2 &&
                                               w.linked(w.id(u), w.id(v)));
                                    }
                                }
                            }
                        }
                        if (rep < 0)
                            continue;
                        for (int mask = 0; mask < 4; mask++) {
                            auto c = times[mask];
                            double saving = (times[0].us - c.us) / count;
                            cout << kind << ',' << pattern << ',' << count << ',' << policy << ','
                                 << "NPZC"[mask] << ',' << rep << ',' << c.prep << ',' << c.us / count
                                 << ',' << c.us + c.prep << ','
                                 << (saving > 0 ? floor(c.prep / saving) + 1 : -1) << '\n';
                        }
                    }
        }
    }
}
