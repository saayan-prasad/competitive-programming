// CSES 1680 - Longest Flight Route
// Longest path in a DAG: relax edges in topological order, tracking the
// predecessor so the route can be rebuilt. Flights back into city 1 are
// dropped -- no route from 1 can use them, and it keeps 1 a source so the
// topological sweep starts there.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<vector<int>> adj(n + 1);
    vector<int> indegree(n + 1, 0);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        if (b == 1) continue;
        adj[a].push_back(b);
        indegree[b]++;
    }

    vector<int> best(n + 1, -1), from(n + 1, -1);
    queue<int> q;
    for (int i = 1; i <= n; i++)
        if (indegree[i] == 0) q.push(i);
    best[1] = 0;

    while (!q.empty()) {
        int a = q.front();
        q.pop();
        for (int b : adj[a]) {
            if (best[a] != -1 && best[a] + 1 > best[b]) {
                best[b] = best[a] + 1;
                from[b] = a;
            }
            if (--indegree[b] == 0) q.push(b);
        }
    }

    if (best[n] == -1) {
        cout << "IMPOSSIBLE\n";
        return 0;
    }

    vector<int> path;
    for (int x = n; x != -1; x = from[x]) path.push_back(x);
    reverse(path.begin(), path.end());

    cout << path.size() << '\n';
    for (int x : path) cout << x << ' ';
    cout << '\n';
}
