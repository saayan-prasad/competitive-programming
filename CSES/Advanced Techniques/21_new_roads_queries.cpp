// CSES 2101 - New Roads Queries
// Union by size without path compression, stamping each merge link with the
// day it happened. The resulting forest has depth O(log n), and two cities are
// first connected on the largest stamp on the path between them in that forest
// (-1 if they are never in the same tree).
// (See 21_new_roads_queries_alt.cpp for an MST + binary lifting version.)
#include <bits/stdc++.h>
using namespace std;

struct TimedDSU {
    int n;
    vector<int> parent, size, linkTime, depth;
    vector<vector<int>> children;

    TimedDSU(int n) : n(n), parent(n), size(n, 1), linkTime(n, 0), depth(n, -1), children(n) {
        iota(parent.begin(), parent.end(), 0);
    }
    int find(int x) {
        while (x != parent[x]) x = parent[x];
        return x;
    }
    void unite(int x, int y, int day) {
        x = find(x), y = find(y);
        if (x == y) return;
        if (size[x] < size[y]) swap(x, y);
        parent[y] = x;
        linkTime[y] = day;
        size[x] += size[y];
    }
    void setDepth(int x, int d) {
        depth[x] = d;
        for (int c : children[x]) setDepth(c, d + 1);
    }
    // Call once after all unions.
    void build() {
        for (int i = 0; i < n; i++)
            if (parent[i] != i) children[parent[i]].push_back(i);
        for (int i = 0; i < n; i++)
            if (parent[i] == i) setDepth(i, 0);
    }
    int connectedOn(int x, int y) {
        int latest = 0;
        if (depth[x] < depth[y]) swap(x, y);
        while (depth[x] > depth[y]) {
            latest = max(latest, linkTime[x]);
            x = parent[x];
        }
        while (x != y && x != parent[x] && y != parent[y]) {
            latest = max({latest, linkTime[x], linkTime[y]});
            x = parent[x];
            y = parent[y];
        }
        return x == y ? latest : -1;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, q;
    cin >> n >> m >> q;
    TimedDSU dsu(n + 1);
    for (int day = 1; day <= m; day++) {
        int a, b;
        cin >> a >> b;
        dsu.unite(a, b, day);
    }
    dsu.build();
    while (q--) {
        int a, b;
        cin >> a >> b;
        cout << dsu.connectedOn(a, b) << '\n';
    }
}
