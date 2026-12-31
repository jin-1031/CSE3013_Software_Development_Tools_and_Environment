#include "../FinalProject_AdaptiveMaze/src/adaptive.h"
#include <cassert>
#include <iostream>
#include <fstream>
#include <queue>
#include <random>
#include <set>
#include <sstream>
using namespace adaptive;

// 좌표 배열 대신 방 번호와 너비 우선 거리표로 검증한다.
int reference(const Maze& m, Cell a, Cell b) {
    int w = m.rows[0].size()/2, h = m.rows.size()/2;
    auto id = [w](Cell p) { return p.y/2*w + p.x/2; };
    std::vector<int> dist(w*h,-1);
    std::queue<int> q;
    q.push(id(a));
    dist[id(a)] = 0;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        if (u == id(b)) return dist[u];
        int x = 2*(u%w)+1, y = 2*(u/w)+1;
        auto add = [&](int v, char wall) {
            if (wall == ' ' && dist[v] < 0) {
                dist[v] = dist[u]+1;
                q.push(v);
            }
        };
        add(u-1,m.rows[y][x-1]);
        add(u+1,m.rows[y][x+1]);
        add(u-w,m.rows[y-1][x]);
        add(u+w,m.rows[y+1][x]);
    }
    return -1;
}

void verify(const Maze& m, Cell a, Cell b, const Result& r, bool bfs, int shortest) {
    assert((shortest == -1) == r.path.empty());
    if (bfs) assert(r.length() == shortest);
    assert(r.rooms == (int)r.edges.size()+1);
    if (r.path.empty()) return;
    assert(r.path.front().x == a.x && r.path.front().y == a.y);
    assert(r.path.back().x == b.x && r.path.back().y == b.y);
    for (size_t i=1; i<r.path.size(); ++i) {
        Cell p = r.path[i-1], q = r.path[i];
        assert(inside(m,q) && std::abs(p.x-q.x)+std::abs(p.y-q.y)==2);
        assert(m.rows[(p.y+q.y)/2][(p.x+q.x)/2]==' ');
    }
}

void check(const Maze& m, Cell a, Cell b, int repeats = 1) {
    int shortest = reference(m,a,b);
    for (bool bfs : {false,true}) {
        auto c = compare(m,a,b,bfs);
        assert(c.permutations == 24);
        double fixed = 0, dynamic = 0, mean = 0;
        int worst = 0;
        for (int i=0; i<repeats; ++i) {
            auto r = search(m,a,b,bfs,true);
            verify(m,a,b,r,bfs,shortest);
            dynamic += r.microseconds;
            Order order = standard;
            std::set<Order> seen;
            do {
                assert(seen.insert(order).second);
                auto f = search(m,a,b,bfs,false,order);
                verify(m,a,b,f,bfs,shortest);
                fixed += f.microseconds;
                mean += f.iterations;
                worst = std::max(worst,f.iterations);
            } while (std::next_permutation(order.begin(),order.end()));
            assert(seen.size()==24);
        }
        assert(c.mean == mean/(24*repeats) && c.worst == worst);
        if (repeats > 1) {
            const auto& r = c.selected;
            std::cout << (bfs ? "BFS " : "DFS ") << r.iterations << ' ' << r.rooms
                      << ' ' << r.length() << ' ' << c.mean << ' ' << c.worst
                      << ' ' << dynamic/repeats << ' ' << fixed/(24*repeats) << '\n';
        }
    }
}

// 각 방을 위 또는 왼쪽 이웃 중 하나와 연결한다.
std::string grid(int w, int h, unsigned seed) {
    std::mt19937 rng(seed);
    std::vector<std::string> rows(2*h+1,std::string(2*w+1,'+'));
    for (int y=0; y<=2*h; ++y)
        for (int x=0; x<=2*w; ++x)
            if (y%2) rows[y][x] = x%2 ? ' ' : '|';
            else if (x%2) rows[y][x] = '-';
    for (int y=1; y<2*h; y+=2)
        for (int x=1; x<2*w; x+=2) {
            if (x>1 && (y==1 || rng()%2)) rows[y][x-1]=' ';
            else if (y>1) rows[y-1][x]=' ';
        }
    std::string data;
    for (auto& row : rows) data += row+"\n";
    return data;
}

int main() {
    Session s;
    std::ifstream sample("FinalProject_AdaptiveMaze/data/sample.maz");
    assert(s.load(sample));
    check(s.maze,{1,1},{7,5});
    // 오른쪽 이동 직후 아래로 또 이동하면 목표 방을 건너뛰는 최소 2x2 사례.
    std::istringstream corner("+-+-+\n|   |\n+-+ +\n|   |\n+-+-+\n");
    assert(s.load(corner));
    auto right = search(s.maze,{1,1},{3,1},false,false);
    assert(right.iterations == 1 && right.length()==1 && right.rooms==2);
    s.move(3);
    assert(s.start.x == 1);
    s.phase = Session::Goal;
    s.move(1);
    s.phase = Session::Ready;
    s.run(false);
    assert(s.result.selected.length()==1);
    for (auto bad : {"","+-+\n| |\n+","+-+\n  |\n+-+","+-+\n|x|\n+-+"}) {
        std::istringstream in(bad);
        assert(!s.load(in) && s.phase == Session::Ready && s.result.selected.length()==1);
    }
    for (auto middle : {"+ + +","+-+-+"}) {
        std::istringstream in(std::string("+-+-+\n|   |\n")+middle+"\n|   |\n+-+-+\n");
        assert(s.load(in) && s.phase == Session::Start && s.result.selected.path.empty());
        check(s.maze,{1,1},{3,3});
        check(s.maze,{1,1},{1,1});
        assert(search(s.maze,{0,0},{3,3},false,true).path.empty());
    }
    for (auto size : {Cell{1,1},Cell{1,20},Cell{20,1},Cell{10,10},Cell{50,50},Cell{160,120}}) {
        int w = size.x, h = size.y;
        for (int seed : {7,31}) {
            std::istringstream in(grid(w,h,seed));
            assert(s.load(in));
            if (w < 10 || h < 10) check(s.maze,{1,1},{2*w-1,2*h-1});
            else {
                std::cout << w << "x" << h << " seed " << seed << '\n';
                check(s.maze,{1,1},{2*w-1,2*h-1},5);
                check(s.maze,{w+1,h+1},{1,1},5);
            }
        }
    }
}
