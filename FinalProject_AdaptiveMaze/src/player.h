#pragma once
#include "routes.h"
#include <sstream>

namespace lab {
// 검색과 재생을 분리한다. 재생 위치를 바꿔도 다시 탐색하지 않는다.
struct Player {
    Session session;
    int selection = 0;
    size_t visible = 0, speed = 4;
    bool playing = false;
    string summary, previous;

    static const char *title(int i) {
        static const char *names[] = {"Show DFS",       "Show BFS",     "Bidirectional BFS",
                                      "A-star",         "Greedy",       "Compact DFS",
                                      "Look-ahead DFS", "Adaptive DFS", "Dijkstra"};
        return names[i];
    }
    void rewind() {
        visible = 0;
        playing = false;
        summary.clear();
        previous.clear();
    }
    bool load(istream &in) {
        if (!session.load(in))
            return false;
        rewind();
        return true;
    }
    void choose(int i) {
        if (i < 0 || i >= 9)
            return;
        selection = i;
        if (session.phase != Session::Ready)
            return;
        previous = summary.substr(0, summary.find('\n'));
        auto &s = session;
        auto t = Clock::now();
        if (i < 2)
            s.run(i == 1);
        else {
            s.result = {};
            static const string policies[] = {"bi",  "astar",    "greedy",  "d_fast",
                                              "Lm2", "Adaptive", "dijkstra"};
            const auto &key = policies[i - 2];
            Workspace workspace;
            Run run = (i >= 5 && i <= 7) ? roomSearch(s.maze, s.start, s.goal, key, workspace)
                                         : route(s.maze, s.start, s.goal, key);
            run.r.iterations = run.expanded;
            run.r.microseconds = elapsed(t);
            s.result.selected = std::move(run.r);
        }
        const auto &r = s.result.selected;
        visible = r.edges.size();
        playing = false;
        ostringstream out;
        out << title(i) << "  rooms " << r.rooms << "  length " << r.length()
            << (i < 2 ? "  iterations " : "  expanded ") << r.iterations << "  us " << r.microseconds;
        if (r.path.empty())
            out << "  No path";
        if (i < 2)
            out << "\nFixed 24: mean " << s.result.mean << "  max " << s.result.worst;
        summary = out.str();
    }
    void startGoal() {
        if (session.phase == Session::Start && !session.maze.rows.empty())
            session.phase = Session::Goal;
    }
    void confirm() {
        if (session.phase != Session::Goal)
            return;
        session.phase = Session::Ready;
        choose(selection);
    }
    void reset() {
        session.reset();
        rewind();
    }
    size_t count() const { return session.result.selected.edges.size(); }
    void advance(size_t amount) {
        visible += (std::min)(amount, count() - visible);
        if (visible == count())
            playing = false;
    }
    void key(int k) {
        if (k >= '1' && k <= '9')
            choose(k - '1');
        if (k == 'r')
            reset();
        if (k == ' ')
            startGoal();
        if (k == '+' || k == '=')
            speed = (std::min)(speed * 2, size_t(65536));
        if (k == '-')
            speed = (std::max)(speed / 2, size_t(1));
        if ((k == 'p' || k == 'n') && count()) {
            if (visible == count())
                visible = 0;
            if (k == 'p')
                playing = !playing;
            else {
                playing = false;
                advance(1);
            }
        }
    }
    void tick() {
        if (playing)
            advance(speed);
    }
};
} // namespace lab
