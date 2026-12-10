// CSES 1202 - Investigation
// One Dijkstra pass carrying three aggregates beside the distance: how many
// cheapest routes exist, and the fewest and most flights such a route can use.
// Every price is positive, so a city's aggregates are already final when it is
// popped and can be merged into its neighbours right there.
#include <bits/stdc++.h>
using namespace std;

const long long INF = LLONG_MAX;
const int MOD = 1'000'000'007;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<vector<pair<int, long long>>> adj(n + 1);
    for (int i = 0; i < m; i++) {
        int a, b;
        long long c;
        cin >> a >> b >> c;
        adj[a].push_back({b, c});
    }

    vector<long long> dist(n + 1, INF);
    vector<int> ways(n + 1, 0), fewest(n + 1, 0), most(n + 1, 0);
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> pq;
    dist[1] = 0;
    ways[1] = 1;
    pq.push({0, 1});

    while (!pq.empty()) {
        auto [d, a] = pq.top();
        pq.pop();
        if (d > dist[a]) continue;
        for (auto [b, w] : adj[a]) {
            long long nd = d + w;
            if (nd < dist[b]) {
                dist[b] = nd;
                ways[b] = ways[a];
                fewest[b] = fewest[a] + 1;
                most[b] = most[a] + 1;
                pq.push({nd, b});
            } else if (nd == dist[b]) {
                if ((ways[b] += ways[a]) >= MOD) ways[b] -= MOD;
                fewest[b] = min(fewest[b], fewest[a] + 1);
                most[b] = max(most[b], most[a] + 1);
            }
        }
    }

    cout << dist[n] << ' ' << ways[n] << ' ' << fewest[n] << ' ' << most[n] << '\n';
}
