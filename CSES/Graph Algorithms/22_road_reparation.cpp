// CSES 1675 - Road Reparation
// Minimum spanning tree by Kruskal: take edges cheapest first, keeping any that
// joins two separate components. Fewer than n-1 kept means the graph is split.
#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> parent, size;

    explicit DSU(int n) : parent(n), size(n, 1) {
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int a) { return a == parent[a] ? a : parent[a] = find(parent[a]); }

    bool unite(int a, int b) {
        a = find(a), b = find(b);
        if (a == b) return false;
        if (size[a] < size[b]) swap(a, b);
        parent[b] = a;
        size[a] += size[b];
        return true;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<tuple<long long, int, int>> edges(m);
    for (auto &[cost, a, b] : edges) cin >> a >> b >> cost;
    sort(edges.begin(), edges.end());

    DSU dsu(n + 1);
    long long total = 0;
    int kept = 0;
    for (auto [cost, a, b] : edges)
        if (dsu.unite(a, b)) {
            total += cost;
            kept++;
        }

    if (kept == n - 1) cout << total << '\n';
    else cout << "IMPOSSIBLE\n";
}
