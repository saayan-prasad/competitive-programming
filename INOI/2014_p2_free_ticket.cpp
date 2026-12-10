// CodeChef INOI1402 - Free ticket (INOI 2014, problem 2)
// All-pairs shortest paths with Floyd-Warshall (-1 = unreachable); the answer is
// the largest shortest-path cost.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int c, f;
    cin >> c >> f;
    vector<vector<long long>> dist(c + 1, vector<long long>(c + 1, -1));
    for (int i = 0; i < f; i++) {
        int x, y;
        long long p;
        cin >> x >> y >> p;
        dist[x][y] = dist[y][x] = p;
    }
    for (int i = 1; i <= c; i++) dist[i][i] = 0;

    for (int mid = 1; mid <= c; mid++)
        for (int s = 1; s <= c; s++)
            for (int t = 1; t <= c; t++)
                if (dist[s][mid] != -1 && dist[mid][t] != -1) {
                    long long via = dist[s][mid] + dist[mid][t];
                    if (dist[s][t] == -1 || via < dist[s][t]) dist[s][t] = via;
                }

    long long worst = -1;
    for (int s = 1; s <= c; s++)
        for (int t = 1; t <= c; t++) worst = max(worst, dist[s][t]);
    cout << worst << '\n';
}
