// CSES 1192 - Counting Rooms
// Flood fill from every floor square not yet claimed; each fill is one room.
// Driven by an explicit stack -- a 1000x1000 grid of open floor would be a
// million-deep recursion otherwise.
#include <bits/stdc++.h>
using namespace std;

const int DX[] = {1, -1, 0, 0}, DY[] = {0, 0, 1, -1};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<string> grid(n);
    for (string &row : grid) cin >> row;

    int rooms = 0;
    vector<pair<int, int>> stk;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) {
            if (grid[i][j] != '.') continue;
            rooms++;
            grid[i][j] = '#';                 // marking as wall doubles as "visited"
            stk.push_back({i, j});
            while (!stk.empty()) {
                auto [x, y] = stk.back();
                stk.pop_back();
                for (int d = 0; d < 4; d++) {
                    int a = x + DX[d], b = y + DY[d];
                    if (a < 0 || b < 0 || a >= n || b >= m || grid[a][b] != '.') continue;
                    grid[a][b] = '#';
                    stk.push_back({a, b});
                }
            }
        }

    cout << rooms << '\n';
}
