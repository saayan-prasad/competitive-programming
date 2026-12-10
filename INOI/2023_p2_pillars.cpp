// CodeChef INOI2302 - Pillars (INOI 2023, problem 2)
// The first n - 1 bridges form a tree; the extra bridges must "cover" every tree
// edge (each tree edge lies on the tree path of some extra bridge) for the
// pillars to stay connected after any single failure.
//  - Heavy-light decomposition maps tree paths to O(log n) segments; a lazy
//    segment tree counts how many chosen extra bridges cover each tree edge
//    (edge = position of its lower vertex).
//  - Initially, add extra bridges in decreasing weight until every edge is
//    covered; the answer is the weight of the last one added.
//  - For each new bridge: add it, then drop the lightest chosen bridges while
//    everything stays covered, put back the last one dropped, and report the
//    lightest weight still chosen.
#include <bits/stdc++.h>
using namespace std;

struct SegTree {
    int n;
    vector<int> mn, lazy;
    SegTree(int size) {
        n = size;
        while (n & (n - 1)) n++;
        mn.assign(2 * n, 0);
        lazy.assign(2 * n, 0);
    }
    void push(int x) {
        if (x >= n) return;
        for (int ch : {2 * x, 2 * x + 1}) {
            mn[ch] += lazy[x];
            lazy[ch] += lazy[x];
        }
        lazy[x] = 0;
    }
    void add(int x, int lx, int rx, int l, int r, int v) {
        if (r < lx || rx < l) return;
        if (l <= lx && rx <= r) {
            mn[x] += v;
            lazy[x] += v;
            return;
        }
        push(x);
        int mid = (lx + rx) / 2;
        add(2 * x, lx, mid, l, r, v);
        add(2 * x + 1, mid + 1, rx, l, r, v);
        mn[x] = min(mn[2 * x], mn[2 * x + 1]);
    }
    void add(int l, int r, int v) { add(1, 0, n - 1, l, r, v); }
    int minimum(int x, int lx, int rx, int l, int r) {
        if (r < lx || rx < l) return 1e9;
        if (l <= lx && rx <= r) return mn[x];
        push(x);
        int mid = (lx + rx) / 2;
        return min(minimum(2 * x, lx, mid, l, r), minimum(2 * x + 1, mid + 1, rx, l, r));
    }
    int minimum(int l, int r) { return minimum(1, 0, n - 1, l, r); }
};

const int N = 100'010;
int n, m;
vector<int> adj[N];
int head[N], subtree[N], pos[N], parent[N], depth[N];
SegTree tree(N);
int timer = 1;

int computeSizes(int x = 1, int p = 0) {
    parent[x] = p;
    subtree[x] = 1;
    for (int y : adj[x]) {
        if (y == p) continue;
        depth[y] = depth[x] + 1;
        subtree[x] += computeSizes(y, x);
    }
    return subtree[x];
}

void decompose(int x = 1, int p = 0, int h = 1) {
    head[x] = h;
    pos[x] = timer++;
    int heavy = 0;
    for (int y : adj[x])
        if (y != p && (heavy == 0 || subtree[heavy] < subtree[y])) heavy = y;
    if (heavy) decompose(heavy, x, h);
    for (int y : adj[x])
        if (y != p && y != heavy) decompose(y, x, y);
}

// Add v to the cover count of every tree edge on the path a - b.
void addPath(int a, int b, int v) {
    while (head[a] != head[b]) {
        if (depth[head[a]] < depth[head[b]]) swap(a, b);
        tree.add(pos[head[a]], pos[a], v);
        a = parent[head[a]];
    }
    if (pos[a] > pos[b]) swap(a, b);
    tree.add(pos[a] + 1, pos[b], v);
}

bool allCovered() { return tree.minimum(2, n) > 0; }

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    depth[1] = 0;
    computeSizes();
    decompose();

    using Bridge = array<int, 3>;  // weight, u, v
    vector<Bridge> extra;
    for (int i = 0; i < m - (n - 1); i++) {
        int u, v, w;
        cin >> u >> v >> w;
        if (u > v) swap(u, v);
        extra.push_back({w, u, v});
    }
    sort(extra.rbegin(), extra.rend());

    set<Bridge> chosen;
    int answer = -1;
    for (auto &br : extra) {
        addPath(br[1], br[2], 1);
        chosen.insert(br);
        if (allCovered()) {
            answer = br[0];
            break;
        }
    }
    cout << answer << '\n';

    int q;
    cin >> q;
    while (q--) {
        int u, v, w;
        cin >> u >> v >> w;
        if (u > v) swap(u, v);
        Bridge br = {w, u, v};
        addPath(u, v, 1);
        chosen.insert(br);
        if (!allCovered()) {
            cout << -1 << '\n';
            continue;
        }
        while (allCovered()) {
            br = *chosen.begin();
            addPath(br[1], br[2], -1);
            chosen.erase(chosen.begin());
        }
        addPath(br[1], br[2], 1);
        chosen.insert(br);
        cout << (*chosen.begin())[0] << '\n';
    }
}
