// CSES 1194 - Monsters
// Two BFS passes. The first is multi-source from every monster and gives the
// earliest time a monster can stand on each square. The second walks the player
// out, only stepping somewhere it can arrive strictly before any monster.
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

    const int INF = INT_MAX;
    vector<vector<int>> monster(n, vector<int>(m, INF));
    queue<pair<int, int>> q;
    pair<int, int> start{-1, -1};
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) {
            if (grid[i][j] == 'M') {
                monster[i][j] = 0;
                q.push({i, j});
            } else if (grid[i][j] == 'A') {
                start = {i, j};
            }
        }

    while (!q.empty()) {
        auto [x, y] = q.front();
        q.pop();
        for (int d = 0; d < 4; d++) {
            int a = x + DX[d], b = y + DY[d];
            if (a < 0 || b < 0 || a >= n || b >= m) continue;
            if (grid[a][b] == '#' || monster[a][b] != INF) continue;
            monster[a][b] = monster[x][y] + 1;
            q.push({a, b});
        }
    }

    vector<vector<int>> dist(n, vector<int>(m, -1));
    vector<vector<int>> cameFrom(n, vector<int>(m, -1));
    dist[start.first][start.second] = 0;
    q.push(start);
    pair<int, int> exitCell{-1, -1};
    auto onBorder = [&](int x, int y) {
        return x == 0 || y == 0 || x == n - 1 || y == m - 1;
    };
    if (onBorder(start.first, start.second)) exitCell = start;

    while (!q.empty() && exitCell.first == -1) {
        auto [x, y] = q.front();
        q.pop();
        for (int d = 0; d < 4; d++) {
            int a = x + DX[d], b = y + DY[d];
            if (a < 0 || b < 0 || a >= n || b >= m) continue;
            if (grid[a][b] == '#' || dist[a][b] != -1) continue;
            if (dist[x][y] + 1 >= monster[a][b]) continue;
            dist[a][b] = dist[x][y] + 1;
            cameFrom[a][b] = d;
            if (onBorder(a, b)) {
                exitCell = {a, b};
                break;
            }
            q.push({a, b});
        }
    }

    if (exitCell.first == -1) {
        cout << "NO\n";
        return 0;
    }

    string path;
    for (auto [x, y] = exitCell; make_pair(x, y) != start; ) {
        int d = cameFrom[x][y];
        path += LETTER[d];
        x -= DX[d], y -= DY[d];
    }
    reverse(path.begin(), path.end());

    cout << "YES\n" << path.size() << '\n' << path << '\n';
}
