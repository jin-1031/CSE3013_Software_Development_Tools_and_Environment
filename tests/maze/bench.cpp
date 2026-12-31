#include "world.h"
#include "../../FinalProject_AdaptiveMaze/src/compact.h"
#include <new>
#include <cstddef>
// 단일 스레드 벤치마크에서 요청한 동적 저장 공간만 센다.
namespace meter {
struct alignas(max_align_t) Header {
    size_t bytes;
};
size_t live = 0, peak = 0, calls = 0;
} // namespace meter
void *operator new(size_t n) {
    using namespace meter;
    auto p = static_cast<Header *>(malloc(sizeof(Header) + n));
    if (!p)
        throw std::bad_alloc();
    p->bytes = n;
    live += n;
    peak = std::max(live, peak);
    ++calls;
    return p + 1;
}
__attribute__((noinline)) void operator delete(void *ptr) noexcept {
    if (!ptr)
        return;
    auto h = static_cast<meter::Header *>(ptr) - 1;
    meter::live -= h->bytes;
    free(h);
}
void operator delete(void *p, size_t) noexcept { ::operator delete(p); }
namespace lab {
Run execute(const Maze &m, Cell a, Cell b, const string &name) {
    if (name[0] == 'P' || name[0] == 'Z' || name[0] == 'C') {
        auto t = Clock::now();
        size_t base = meter::live;
        Grid g(m);
        int u = g.id(a), v = g.id(b);
        Prepared graph(m, {u, v}, name[0] != 'Z', name[0] != 'P');
        double prep = elapsed(t);
        auto bytes = meter::peak - base;
        auto result = graph.query(u, v, name.substr(1));
        result.prep = prep;
        result.prepBytes = bytes;
        return result;
    }
    if (name == "bi" || name == "astar" || name == "greedy" || name == "dijkstra")
        return route(m, a, b, name);
    static Workspace work;
    if (memoryVariant(name) || name[0] == 'L' || name[0] == 'A')
        return roomSearch(m, a, b, name, work);
    bool bfs = name[0] == 'B';
    Order o = standard;
    if (name.size() == 5)
        for (int i = 0; i < 4; i++)
            o[i] = name[i + 1] - '0';
    Run s;
    s.r = search(m, a, b, bfs, name.size() == 1, o);
    return s;
}
void baselineMetrics(Run &s, const World &w, int a, bool bfs) {
    auto &r = s.r;
    s.expanded = bfs ? r.iterations : r.rooms - !r.path.empty();
    s.checks = 4 * r.iterations;
    s.back = bfs ? 0 : r.iterations - r.rooms + 1;
    s.peak = 1;
    deque<int> q{a};
    for (auto e : r.edges) {
        int u = w.id(e.first);
        while ((bfs ? q.front() : q.back()) != u) {
            if (bfs)
                q.pop_front();
            else
                q.pop_back();
        }
        q.push_back(w.id(e.second));
        s.peak = max(s.peak, int(q.size()) - int(bfs));
    }
}
void verify(const World &w, int a, int b, int ref, const Result &r, bool optimal) {
    assert((ref < 0) == r.path.empty());
    if (optimal)
        assert(r.length() == ref);
    if (ref < 0)
        return;
    assert(w.id(r.path.front()) == a && w.id(r.path.back()) == b);
    for (size_t j = 0; j < r.path.size(); j++) {
        auto p = r.path[j];
        assert(inside(w.m, p));
        if (!j)
            continue;
        auto q = r.path[j - 1];
        assert(abs(p.x - q.x) + abs(p.y - q.y) == 2 && w.linked(w.id(p), w.id(q)));
    }
}
void sample(const World &w, int a, int b, string kind, int seed, int repeats, bool sweep, bool output) {
    auto p = w.cell(a), q = w.cell(b);
    int ref = w.reference(a, b);
    auto meta = w.structure();
    mt19937 rng(seed);
    vector<string> names = {"D", "B"};
    Order o = standard;
    do {
        string key;
        for (int i : o)
            key += char('0' + i);
        names.push_back("D" + key);
        names.push_back("B" + key);
    } while (next_permutation(o.begin(), o.end()));
    for (char c : string("PZC"))
        for (string k : {"astar", "dijkstra", "Adaptive"})
            names.push_back(c + k);
    for (string k : {"bi", "astar", "greedy", "dijkstra", "Acheap", "Aturn"})
        names.push_back(k);
    for (auto k : variants(sweep))
        if (find(names.begin(), names.end(), k) == names.end())
            names.push_back(k);
    for (int i = -1; i < repeats; i++) {
        shuffle(names.begin(), names.end(), rng);
        for (auto &k : names) {
            size_t base = meter::live;
            meter::peak = base;
            meter::calls = 0;
            auto begin = Clock::now();
            auto z = execute(w.m, p, q, k);
            double us = elapsed(begin);
            auto bytes = meter::peak - base + z.retained, alloc = meter::calls;
            bool original = k[0] == 'D' || k[0] == 'B';
            if (original)
                baselineMetrics(z, w, a, k[0] == 'B');
            auto &r = z.r;
            bool stats = k.find("_stats") != string::npos;
            if (memoryVariant(k) && i < 0) {
                auto expected = search(w.m, p, q, k[0] == 'b', true);
                assert(expected.rooms == r.rooms && expected.iterations == r.iterations &&
                       expected.length() == z.distance);
                if (!stats && k.find("_path") == string::npos) {
                    assert(expected.edges.size() == r.edges.size());
                    for (size_t j = 0; j < r.edges.size(); j++)
                        assert(w.id(expected.edges[j].first) == w.id(r.edges[j].first) &&
                               w.id(expected.edges[j].second) == w.id(r.edges[j].second));
                }
                if (!stats)
                    for (int j = 0; j <= z.distance; j++)
                        assert(w.id(expected.path[j]) == w.id(r.path[j]));
            }
            int length = stats ? z.distance : r.length();
            if (!stats)
                verify(w, a, b, ref, r,
                       k[0] == 'B' || k[0] == 'b' || k.find("astar") != string::npos ||
                           k.find("dijkstra") != string::npos);
            if (i < 0 || !output)
                continue;
            cout << kind << ',' << seed << ',' << w.w << ',' << w.h << ',' << a << ',' << b << ','
                 << meta << ',' << i << ',' << k << ',' << us << ',' << z.prep << ',' << us - z.prep
                 << ',' << r.rooms << ',' << z.expanded << ',' << z.checks << ',' << z.back << ','
                 << z.peak << ',' << bytes << ',' << alloc << ',' << length << ',' << ref << ','
                 << (ref > 0    ? double(length) / ref
                     : ref == 0 ? 1
                                : -1)
                 << ',' << z.extra << ',' << z.look << ',' << z.expanded + z.extra << ',' << z.prepBytes
                 << '\n';
        }
    }
}
} // namespace lab
int main(int argc, char **argv) {
    using namespace lab;
    string mode = argc > 1 ? argv[1] : "quick";
    if (mode != "quick" && mode != "standard" && mode != "full" && mode != "test")
        return 2;
    if (mode == "test") {
        Workspace reuse;
        reuse.begin(1);
        reuse.stamp[0] = 1;
        reuse.generation = numeric_limits<unsigned>::max();
        reuse.begin(1);
        assert(!reuse.stamp[0] && reuse.generation == 1);
        for (auto kind : types)
            for (auto [w, h] : vector<pair<int, int>>{{1, 1}, {1, 12}, {12, 1}, {7, 12}, {16, 16}}) {
                World x(w, h, kind, 4);
                for (int b : {0, 1, w * h - 1})
                    if (b < x.n)
                        sample(x, 0, b, kind, 4, 0, true, false);
            }
        cout << "maze variants passed\n";
        return 0;
    }
    cout << "kind,seed,w,h,a,b,n,edges,dead,cross,corridor,degree,cycles,rep,algo,total,prep,search,"
            "rooms,expanded,checks,back,peak,bytes,alloc,length,ref,ratio,extra,look,work,prepBytes\n";
    cout << setprecision(10);
    for (int i = 0; i < (mode == "quick" ? 2 : 20); ++i)
        for (auto kind : types) {
            int seed = (mode == "full" ? 10001 : 101) + i;
            int w = mode == "quick" ? 20 : array<int, 3>{10, 50, 100}[i % 3];
            if (mode == "full" && i >= 16)
                w = array<int, 4>{200, 200, 500, 1000}[i - 16];
            World x(w, w, kind, seed);
            auto [a, b] = x.query(i < 10 ? i : (i + 6) % 10, seed);
            sample(x, a, b, kind, seed, mode == "quick" ? 2 : 3, mode == "quick", true);
        }
}
