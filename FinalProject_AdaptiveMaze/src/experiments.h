#pragma once
#include "adaptive.h"
namespace lab {
using namespace adaptive;
using namespace std;
using Clock = chrono::steady_clock;
inline double elapsed(Clock::time_point start) {
    return chrono::duration<double, micro>(Clock::now() - start).count();
}
struct Run {
    Result r;
    int expanded = 0, checks = 0, back = 0, peak = 0, extra = 0;
    double look = 0, prep = 0;
    size_t retained = 0, prepBytes = 0;
};
inline vector<string> variants(bool) { return {}; }
} // namespace lab
