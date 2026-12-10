// CSES 1193 - Labyrinth
// BFS from A, recording for each square the direction it was entered from.
// Walking that back from B yields the path, reversed.
#include <bits/stdc++.h>
using namespace std;

const int DX[] = {1, -1, 0, 0}, DY[] = {0, 0, 1, -1};
const char LETTER[] = {'D', 'U', 'R', 'L'};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<string> grid(n);
    for (string &row : grid) cin >> row;

    pair<int, int> start{-1, -1}, target{-1, -1};
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) {
            if (grid[i][j] == 'A') start = {i, j};
            if (grid[i][j] == 'B') target = {i, j};
        }

    vector<vector<int>> cameFrom(n, vector<int>(m, -1));   // direction index, -1 = unvisited
    vector<vector<bool>> seen(n, vector<bool>(m, false));
    queue<pair<int, int>> q;
    seen[start.first][start.second] = true;
    q.push(start);

    while (!q.empty()) {
        auto [x, y] = q.front();
        q.pop();
        for (int d = 0; d < 4; d++) {
            int a = x + DX[d], b = y + DY[d];
            if (a < 0 || b < 0 || a >= n || b >= m) continue;
            if (grid[a][b] == '#' || seen[a][b]) continue;
            seen[a][b] = true;
            cameFrom[a][b] = d;
            q.push({a, b});
        }
    }

    if (!seen[target.first][target.second]) {
        cout << "NO\n";
        return 0;
    }

    string path;
    for (auto [x, y] = target; make_pair(x, y) != start; ) {
        int d = cameFrom[x][y];
        path += LETTER[d];
        x -= DX[d], y -= DY[d];
    }
    reverse(path.begin(), path.end());

    cout << "YES\n" << path.size() << '\n' << path << '\n';
}
