// CSES 1669 - Round Trip
// DFS until an edge reaches an already-visited vertex that is not the parent:
// that closes a cycle, and the parent chain from here back to it spells it out.
#include <bits/stdc++.h>
using namespace std;

int n, m;
vector<vector<int>> adj;
vector<int> parent;
vector<bool> visited;
int cycleStart = -1;

void dfs(int x) {
    visited[x] = true;
    for (int y : adj[x]) {
        if (cycleStart != -1) return;
        if (y == parent[x]) continue;
        if (visited[y]) {
            cycleStart = y;
            parent[y] = x;          // close the loop so the walk below terminates
            return;
        }
        parent[y] = x;
        dfs(y);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;
    adj.assign(n + 1, {});
    parent.assign(n + 1, 0);
    visited.assign(n + 1, false);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    for (int i = 1; i <= n && cycleStart == -1; i++)
        if (!visited[i]) dfs(i);

    if (cycleStart == -1) {
        cout << "IMPOSSIBLE\n";
        return 0;
    }

    vector<int> cycle;
    for (int x = parent[cycleStart]; x != cycleStart; x = parent[x]) cycle.push_back(x);
    cycle.push_back(cycleStart);
    cycle.push_back(parent[cycleStart]);

    cout << cycle.size() << '\n';
    for (int x : cycle) cout << x << ' ';
    cout << '\n';
}
