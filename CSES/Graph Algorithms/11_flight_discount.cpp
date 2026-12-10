// CSES 1195 - Flight Discount
// Dijkstra over a two-layer graph: layer 0 means the coupon is still in hand,
// layer 1 means it has been spent. Each flight either stays in its layer at
// full price, or crosses 0 -> 1 at half price.
#include <bits/stdc++.h>
using namespace std;

const long long INF = LLONG_MAX;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<vector<pair<int, long long>>> adj(n + 1);
    for (int i = 0; i < m; i++) {
        int a, b;
        long long w;
        cin >> a >> b >> w;
        adj[a].push_back({b, w});
    }

    vector<array<long long, 2>> dist(n + 1, {INF, INF});
    priority_queue<tuple<long long, int, int>,
                   vector<tuple<long long, int, int>>, greater<>> pq;
    dist[1][0] = 0;
    pq.push({0, 1, 0});

    while (!pq.empty()) {
        auto [d, a, layer] = pq.top();
        pq.pop();
        if (d > dist[a][layer]) continue;
        for (auto [b, w] : adj[a]) {
            if (d + w < dist[b][layer]) {
                dist[b][layer] = d + w;
                pq.push({dist[b][layer], b, layer});
            }
            if (layer == 0 && d + w / 2 < dist[b][1]) {
                dist[b][1] = d + w / 2;
                pq.push({dist[b][1], b, 1});
            }
        }
    }

    cout << dist[n][1] << '\n';
}
