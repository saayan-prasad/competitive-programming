// CSES 2079 - Finding a Centroid
// One DFS. For each node the largest piece left after removing it is either its
// biggest child subtree or everything above it; a node where that maximum is at
// most n/2 is a centroid.
#include <bits/stdc++.h>
using namespace std;

int n, answer = 1;
vector<vector<int>> adj;
vector<int> subtree;

void dfs(int x, int p) {
    subtree[x] = 1;
    int biggest = 0;
    for (int y : adj[x]) {
        if (y == p) continue;
        dfs(y, x);
        subtree[x] += subtree[y];
        biggest = max(biggest, subtree[y]);
    }
    biggest = max(biggest, n - subtree[x]);
    if (biggest <= n / 2) answer = x;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;
    adj.assign(n + 1, {});
    subtree.assign(n + 1, 0);
    for (int i = 1; i < n; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    dfs(1, 0);
    cout << answer << '\n';
}
