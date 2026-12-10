// CSES 1668 - Building Teams
// Two-colour the graph by BFS. An edge joining two pupils already in the same
// team means an odd cycle, so no split exists.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    vector<int> team(n + 1, 0);
    queue<int> q;
    for (int s = 1; s <= n; s++) {
        if (team[s]) continue;
        team[s] = 1;
        q.push(s);
        while (!q.empty()) {
            int x = q.front();
            q.pop();
            for (int y : adj[x]) {
                if (team[y] == team[x]) {
                    cout << "IMPOSSIBLE\n";
                    return 0;
                }
                if (team[y]) continue;
                team[y] = 3 - team[x];
                q.push(y);
            }
        }
    }

    for (int i = 1; i <= n; i++) cout << team[i] << ' ';
    cout << '\n';
}
