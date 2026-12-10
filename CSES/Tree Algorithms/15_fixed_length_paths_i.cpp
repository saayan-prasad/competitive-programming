// CSES 2080 - Fixed-Length Paths I
// Centroid decomposition. Every path of length k either passes through the
// current centroid or lies wholly inside one piece left after removing it, so
// recursing on those pieces covers each path exactly once. At a centroid the
// subtrees are handled one at a time: first count against the depths already
// banked (which are all from *other* subtrees, so no path is counted twice),
// then bank this subtree's own depths.
#include <bits/stdc++.h>
using namespace std;

int n, k, deepest;
long long answer = 0;
vector<vector<int>> adj;
vector<int> subtree;
vector<bool> removed;
vector<long long> atDepth;

int computeSizes(int x, int p) {
    subtree[x] = 1;
    for (int y : adj[x])
        if (y != p && !removed[y]) subtree[x] += computeSizes(y, x);
    return subtree[x];
}

int findCentroid(int x, int p, int total) {
    for (int y : adj[x])
        if (y != p && !removed[y] && 2 * subtree[y] >= total)
            return findCentroid(y, x, total);
    return x;
}

void walk(int x, int p, int depth, bool bank) {
    if (depth > k) return;
    if (bank) atDepth[depth]++;
    else answer += atDepth[k - depth];
    deepest = max(deepest, depth);
    for (int y : adj[x])
        if (y != p && !removed[y]) walk(y, x, depth + 1, bank);
}

void decompose(int entry, int p) {
    int c = findCentroid(entry, p, computeSizes(entry, p));
    removed[c] = true;

    deepest = 0;
    atDepth[0] = 1;                       // the centroid itself, at depth 0
    for (int y : adj[c])
        if (!removed[y]) {
            walk(y, c, 1, false);
            walk(y, c, 1, true);
        }
    for (int d = 0; d <= deepest; d++) atDepth[d] = 0;

    for (int y : adj[c])
        if (!removed[y]) decompose(y, c);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> k;
    adj.assign(n + 1, {});
    subtree.assign(n + 1, 0);
    removed.assign(n + 1, false);
    atDepth.assign(n + 2, 0);
    for (int i = 1; i < n; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    decompose(1, 0);
    cout << answer << '\n';
}
