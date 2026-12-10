// CSES 1667 - Message Route
// Unweighted shortest path, so plain BFS from 1; the parent array rebuilds it.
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

    vector<int> parent(n + 1, -1);
    queue<int> q;
    parent[1] = 0;
    q.push(1);
    while (!q.empty()) {
        int x = q.front();
        q.pop();
        for (int y : adj[x])
            if (parent[y] == -1) {
                parent[y] = x;
                q.push(y);
            }
    }

    if (parent[n] == -1) {
        cout << "IMPOSSIBLE\n";
        return 0;
    }

    vector<int> path;
    for (int x = n; x != 0; x = parent[x]) path.push_back(x);
    reverse(path.begin(), path.end());

    cout << path.size() << '\n';
    for (int x : path) cout << x << ' ';
    cout << '\n';
}
