// CSES 1671 - Shortest Routes I
// Dijkstra with a lazy priority queue: stale entries are skipped on pop rather
// than being removed when a shorter distance is found.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<vector<pair<int, int>>> adj(n + 1);
    for (int i = 0; i < m; i++) {
        int a, b, w;
        cin >> a >> b >> w;
        adj[a].push_back({b, w});
    }

    const long long INF = LLONG_MAX;
    vector<long long> dist(n + 1, INF);
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> pq;
    dist[1] = 0;
    pq.push({0, 1});

    while (!pq.empty()) {
        auto [d, a] = pq.top();
        pq.pop();
        if (d > dist[a]) continue;
        for (auto [b, w] : adj[a])
            if (d + w < dist[b]) {
                dist[b] = d + w;
                pq.push({dist[b], b});
            }
    }

    for (int i = 1; i <= n; i++) cout << dist[i] << ' ';
    cout << '\n';
}
