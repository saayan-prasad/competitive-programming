// CSES 1139 - Distinct Colors
// Small-to-large merging: each node's colour set is built by absorbing its
// children, always pouring the smaller set into the larger. Every element then
// moves O(log n) times overall, so the whole merge is O(n log^2 n).
#include <bits/stdc++.h>
using namespace std;

int n;
vector<vector<int>> adj;
vector<set<int>> colors;
vector<int> color, ans;

void dfs(int x, int p) {
    colors[x].insert(color[x]);
    for (int y : adj[x]) {
        if (y == p) continue;
        dfs(y, x);
        if (colors[x].size() < colors[y].size()) swap(colors[x], colors[y]);
        colors[x].insert(colors[y].begin(), colors[y].end());
        colors[y].clear();
    }
    ans[x] = colors[x].size();
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;
    adj.assign(n + 1, {});
    colors.assign(n + 1, {});
    color.assign(n + 1, 0);
    ans.assign(n + 1, 0);
    for (int i = 1; i <= n; i++) cin >> color[i];
    for (int i = 1; i < n; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    dfs(1, 0);
    for (int i = 1; i <= n; i++) cout << ans[i] << ' ';
    cout << '\n';
}
