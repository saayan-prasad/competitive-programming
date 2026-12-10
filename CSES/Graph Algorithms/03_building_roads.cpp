// CSES 1666 - Building Roads
// Union-find over the existing roads, then chain the surviving components
// together: k components need exactly k-1 new roads, in any order.
#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> parent, size;

    explicit DSU(int n) : parent(n), size(n, 1) {
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int a) { return a == parent[a] ? a : parent[a] = find(parent[a]); }

    void unite(int a, int b) {
        a = find(a), b = find(b);
        if (a == b) return;
        if (size[a] < size[b]) swap(a, b);
        parent[b] = a;
        size[a] += size[b];
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    DSU dsu(n + 1);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        dsu.unite(a, b);
    }

    vector<int> roots;
    for (int i = 1; i <= n; i++)
        if (dsu.find(i) == i) roots.push_back(i);

    cout << roots.size() - 1 << '\n';
    for (size_t i = 1; i < roots.size(); i++)
        cout << roots[i - 1] << ' ' << roots[i] << '\n';
}
