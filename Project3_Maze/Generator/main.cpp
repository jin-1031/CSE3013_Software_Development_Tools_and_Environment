#include <fstream>
#include <iostream>
#include <numeric>
#include <random>
#include <string>
#include <unordered_map>
#include <vector>
using namespace std;

// Eller 알고리즘에서 현재 행의 연결 집합을 관리한다.
int root(vector<int>& parent, int i) {
    while (parent[i] != i) {
        parent[i] = parent[parent[i]];
        i = parent[i];
    }
    return i;
}

int main() {
    int n, m;
    if (!(cin >> n >> m) || n < 1 || m < 1 || 1LL * n * m > 1000000) return 1;
    ofstream out("maze.maz");
    if (!out) return 1;
    mt19937 rng(random_device{}());
    string wall(2 * n + 1, '+');
    for (int j = 0; j < n; j++) wall[2 * j + 1] = '-';
    out << wall << '\n';
    vector<int> parent(n);
    iota(parent.begin(), parent.end(), 0);
    for (int row = 0; row < m; row++) {
        string cells(2 * n + 1, ' ');
        cells.front() = cells.back() = '|';
        for (int j = 1; j < n; j++) {
            int a = root(parent, j - 1), b = root(parent, j);
            if (a != b && (row == m - 1 || rng() % 2)) parent[b] = a;
            else cells[2 * j] = '|';
        }
        out << cells << '\n';
        if (row == m - 1) break;

        // 집합마다 아래쪽 통로를 적어도 하나 남긴다.
        unordered_map<int, vector<int>> groups;
        for (int j = 0; j < n; j++) groups[root(parent, j)].push_back(j);
        iota(parent.begin(), parent.end(), 0);
        string floor = wall;
        for (const auto& entry : groups) {
            const auto& cols = entry.second;
            int first = cols[rng() % cols.size()];
            for (int col : cols) {
                if (col == first || rng() % 2) {
                    floor[2 * col + 1] = ' ';
                    parent[col] = first;
                }
            }
        }
        out << floor << '\n';
    }
    out << wall << '\n';
    out.close();
    return out.fail() ? 1 : 0;
}
