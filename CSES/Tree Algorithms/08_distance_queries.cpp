// CSES 1135 - Distance Queries
// Once the LCA is known the distance is pure arithmetic:
// depth[a] + depth[b] - 2*depth[lca], since the shared prefix is walked twice.
#include <bits/stdc++.h>
using namespace std;

const int LOG = 18;

int n, q;
vector<vector<int>> adj, up;
vector<int> depth;

void dfs(int x, int p) {
    up[0][x] = p;
    for (int y : adj[x]) {
        if (y == p) continue;
        depth[y] = depth[x] + 1;
        dfs(y, x);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> q;
    adj.assign(n + 1, {});
    up.assign(LOG, vector<int>(n + 1, 0));
    depth.assign(n + 1, 0);
    for (int i = 1; i < n; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    dfs(1, 0);
    for (int k = 1; k < LOG; k++)
        for (int i = 1; i <= n; i++) up[k][i] = up[k - 1][up[k - 1][i]];

    auto lca = [&](int a, int b) {
        if (depth[a] < depth[b]) swap(a, b);
        int diff = depth[a] - depth[b];
        for (int k = 0; k < LOG; k++)
            if (diff >> k & 1) a = up[k][a];
        if (a == b) return a;
        for (int k = LOG - 1; k >= 0; k--)
            if (up[k][a] != up[k][b]) {
                a = up[k][a];
                b = up[k][b];
            }
        return up[0][a];
    };

    while (q--) {
        int a, b;
        cin >> a >> b;
        cout << depth[a] + depth[b] - 2 * depth[lca(a, b)] << '\n';
    }
}
