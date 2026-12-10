// CSES 1707 - Graph Girth
// BFS from every vertex. A non-tree edge (a, b) with dist[b] >= dist[a] closes a
// cycle of length at most dist[a] + dist[b] + 1; the minimum over all roots is
// exact. O(n * m).
#include <bits/stdc++.h>
using namespace std;

const int INF = INT_MAX;

int n, m;
vector<vector<int>> adj;

int shortestCycleFrom(int root) {
    vector<int> dist(n + 1, -1);
    dist[root] = 0;
    queue<int> q;
    q.push(root);
    int best = INF;
    while (!q.empty()) {
        int a = q.front();
        q.pop();
        for (int b : adj[a]) {
            if (dist[b] == -1) {
                dist[b] = dist[a] + 1;
                q.push(b);
            } else if (dist[b] >= dist[a]) {
                best = min(best, dist[a] + dist[b] + 1);
            }
        }
    }
    return best;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;
    adj.assign(n + 1, {});
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    int girth = INF;
    for (int i = 1; i <= n; i++) girth = min(girth, shortestCycleFrom(i));
    cout << (girth == INF ? -1 : girth) << '\n';
}
