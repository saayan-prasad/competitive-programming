// CSES 1196 - Flight Routes
// The k shortest route lengths. Each city keeps its best k distances in a
// multiset; a newly found distance is only worth expanding when that set is
// still short of k or the newcomer beats its current worst.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, k;
    cin >> n >> m >> k;
    vector<vector<pair<int, long long>>> adj(n + 1);
    for (int i = 0; i < m; i++) {
        int a, b;
        long long c;
        cin >> a >> b >> c;
        adj[a].push_back({b, c});
    }

    vector<multiset<long long>> best(n + 1);
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> pq;
    best[1].insert(0);
    pq.push({0, 1});

    while (!pq.empty()) {
        auto [d, a] = pq.top();
        pq.pop();
        if (d > *best[a].rbegin()) continue;
        for (auto [b, w] : adj[a]) {
            long long nd = d + w;
            if ((int)best[b].size() < k || nd < *best[b].rbegin()) {
                best[b].insert(nd);
                if ((int)best[b].size() > k) best[b].erase(prev(best[b].end()));
                pq.push({nd, b});
            }
        }
    }

    for (long long d : best[n]) cout << d << ' ';
    cout << '\n';
}
