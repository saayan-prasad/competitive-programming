// CSES 1681 - Game Routes
// Count paths in a DAG. In topological order every predecessor of a level is
// already final, so its count can simply be pushed forward along each edge.
#include <bits/stdc++.h>
using namespace std;

const int MOD = 1'000'000'007;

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
        adj[a].push_back(b);
        indegree[b]++;
    }

    queue<int> q;
    for (int i = 1; i <= n; i++)
        if (indegree[i] == 0) q.push(i);

    vector<int> order;
    while (!q.empty()) {
        int a = q.front();
        q.pop();
        order.push_back(a);
        for (int b : adj[a])
            if (--indegree[b] == 0) q.push(b);
    }

    vector<int> ways(n + 1, 0);
    ways[1] = 1;
    for (int a : order)
        for (int b : adj[a])
            if ((ways[b] += ways[a]) >= MOD) ways[b] -= MOD;

    cout << ways[n] << '\n';
}
