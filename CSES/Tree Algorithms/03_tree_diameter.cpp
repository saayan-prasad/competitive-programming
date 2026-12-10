// CSES 1131 - Tree Diameter
// Two sweeps: the farthest node from any start is an endpoint of some diameter,
// and the farthest node from that one is the other endpoint.
#include <bits/stdc++.h>
using namespace std;

int n;
vector<vector<int>> adj;
vector<int> dist;

void dfs(int x, int p) {
    for (int y : adj[x]) {
        if (y == p) continue;
        dist[y] = dist[x] + 1;
        dfs(y, x);
    }
}

int farthest() {
    int best = 1;
    for (int i = 1; i <= n; i++)
        if (dist[i] > dist[best]) best = i;
    return best;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;
    adj.assign(n + 1, {});
    dist.assign(n + 1, 0);
    for (int i = 1; i < n; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    dfs(1, 0);
    int end1 = farthest();

    fill(dist.begin(), dist.end(), 0);
    dfs(end1, 0);

    cout << dist[farthest()] << '\n';
}
