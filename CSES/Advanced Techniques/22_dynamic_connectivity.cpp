// CSES 2133 - Dynamic Connectivity
// Offline divide and conquer over time. Every edge is alive during an interval
// of event times; insert it into the O(log) segment-tree nodes covering that
// interval. Then walk the tree leaf by leaf (in time order) with a DSU that
// supports rollback (union by size, no path compression): uniting a node's
// edges on the way down and undoing them on the way back up.
#include <bits/stdc++.h>
using namespace std;

struct RollbackDSU {
    int components;
    vector<int> parent, size;
    vector<pair<int, int>> history;  // (root, attached child), (-1, -1) = checkpoint

    RollbackDSU(int n = 0) : components(n), parent(n + 1), size(n + 1, 1) {
        iota(parent.begin(), parent.end(), 0);
    }
    int find(int x) {
        while (x != parent[x]) x = parent[x];
        return x;
    }
    void unite(int x, int y) {
        x = find(x), y = find(y);
        if (x == y) return;
        if (size[x] < size[y]) swap(x, y);
        parent[y] = x;
        size[x] += size[y];
        history.push_back({x, y});
        components--;
    }
    void checkpoint() { history.push_back({-1, -1}); }
    // Undo every union since the last checkpoint.
    void rollback() {
        while (history.back().first != -1) {
            auto [x, y] = history.back();
            size[x] -= size[y];
            parent[y] = y;
            components++;
            history.pop_back();
        }
        history.pop_back();
    }
};

struct Edge {
    int u, v, from, to;  // alive during event times from..to
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, initial, ops;
    cin >> n >> initial >> ops;
    int m = initial + ops;  // events 0..m-1; the first `initial` are additions

    map<pair<int, int>, int> addedAt;  // currently alive edge -> time added
    vector<Edge> edges;
    vector<int> answerTimes;
    for (int i = 0; i < m; i++) {
        bool add = true;
        if (i >= initial) {
            int type;
            cin >> type;
            add = (type == 1);
        }
        if (i >= initial - 1) answerTimes.push_back(i);
        int a, b;
        cin >> a >> b;
        if (a > b) swap(a, b);
        if (add) {
            addedAt[{a, b}] = i;
        } else {
            edges.push_back({a, b, addedAt[{a, b}], i - 1});
            addedAt.erase({a, b});
        }
    }
    for (auto &[e, t] : addedAt) edges.push_back({e.first, e.second, t, m - 1});

    // Segment tree over times 0..size-1 (size a power of two >= m).
    int size = 1;
    while (size < m) size *= 2;
    vector<vector<pair<int, int>>> nodeEdges(2 * size);
    for (auto [u, v, from, to] : edges) {
        for (int l = from + size, r = to + size; l <= r; l /= 2, r /= 2) {
            if (l & 1) nodeEdges[l++].push_back({u, v});
            if (!(r & 1)) nodeEdges[r--].push_back({u, v});
        }
    }

    RollbackDSU dsu(n);
    for (auto [u, v] : nodeEdges[1]) dsu.unite(u, v);  // edges alive the whole time
    int x = 1, lo = 0, hi = size - 1;  // current node and its range
    for (int t : answerTimes) {
        // Climb until the current node covers t, undoing its edges.
        while (t < lo || hi < t) {
            dsu.rollback();
            int len = hi - lo + 1;
            if (x % 2 == 0) hi += len;
            else lo -= len;
            x /= 2;
        }
        // Descend to leaf t, applying each node's edges.
        while (lo != hi) {
            int mid = (lo + hi) / 2;
            if (t <= mid) x = 2 * x, hi = mid;
            else x = 2 * x + 1, lo = mid + 1;
            dsu.checkpoint();
            for (auto [u, v] : nodeEdges[x]) dsu.unite(u, v);
        }
        cout << dsu.components << ' ';
    }
    cout << '\n';
}
