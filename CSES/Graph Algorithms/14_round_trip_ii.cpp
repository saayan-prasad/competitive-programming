// CSES 1678 - Round Trip II
// DFS with three colours: 0 unseen, 1 on the current stack, 2 finished. An edge
// into a colour-1 vertex is a back edge, so the parent chain from here back to
// that vertex is a directed cycle.
#include <bits/stdc++.h>
using namespace std;

int n, m;
vector<vector<int>> adj;
vector<int> color, parent;
vector<int> cycle;

bool dfs(int x) {
    color[x] = 1;
    for (int y : adj[x]) {
        if (color[y] == 1) {
            for (int v = x; v != y; v = parent[v]) cycle.push_back(v);
            cycle.push_back(y);
            reverse(cycle.begin(), cycle.end());
            cycle.push_back(y);              // the trip returns to where it began
            return true;
        }
        if (color[y] == 0) {
            parent[y] = x;
            if (dfs(y)) return true;
        }
    }
    color[x] = 2;
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;
    adj.assign(n + 1, {});
    color.assign(n + 1, 0);
    parent.assign(n + 1, 0);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
    }

    for (int i = 1; i <= n; i++)
        if (color[i] == 0 && dfs(i)) {
            cout << cycle.size() << '\n';
            for (int x : cycle) cout << x << ' ';
            cout << '\n';
            return 0;
        }

    cout << "IMPOSSIBLE\n";
}
