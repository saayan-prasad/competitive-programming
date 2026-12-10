// CSES 1132 - Tree Distances I
// Rerooting. The first pass finds, for each node, the longest and second
// longest downward path. The second pushes an "upward" value down: a child
// inherits its parent's best downward path, except it must use the second best
// when the parent's best runs through that same child.
#include <bits/stdc++.h>
using namespace std;

int n;
vector<vector<int>> adj;
vector<int> down1, down2, up;

void dfsDown(int x, int p) {
    down1[x] = down2[x] = 0;
    for (int y : adj[x]) {
        if (y == p) continue;
        dfsDown(y, x);
        int d = down1[y] + 1;
        if (d > down1[x]) {
            down2[x] = down1[x];
            down1[x] = d;
        } else if (d > down2[x]) {
            down2[x] = d;
        }
    }
}

void dfsUp(int x, int p) {
    for (int y : adj[x]) {
        if (y == p) continue;
        int throughParent = (down1[x] == down1[y] + 1 ? down2[x] : down1[x]);
        up[y] = max(up[x], throughParent) + 1;
        dfsUp(y, x);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;
    adj.assign(n + 1, {});
    down1.assign(n + 1, 0);
    down2.assign(n + 1, 0);
    up.assign(n + 1, 0);
    for (int i = 1; i < n; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    dfsDown(1, 0);
    dfsUp(1, 0);

    for (int i = 1; i <= n; i++) cout << max(down1[i], up[i]) << ' ';
    cout << '\n';
}
