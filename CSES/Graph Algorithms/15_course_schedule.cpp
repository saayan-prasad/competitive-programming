// CSES 1679 - Course Schedule
// Kahn's algorithm: repeatedly take a course with no unmet prerequisites.
// If fewer than n courses come out, something was stuck in a cycle.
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

    if ((int)order.size() != n) {
        cout << "IMPOSSIBLE\n";
        return 0;
    }
    for (int x : order) cout << x << ' ';
    cout << '\n';
}
