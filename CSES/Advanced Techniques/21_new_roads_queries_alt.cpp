// CSES 2101 - New Roads Queries (alternative, earlier accepted version)
// Build a spanning forest from the roads in order, weighting each edge with its
// day. Two cities are first connected on the largest weight on their forest
// path, found with binary lifting (ancestor and max weight per power of two).
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 200'001;
const int LOG = 21;

struct DSU {
    vector<int> parent, size;
    DSU(int n) : parent(n), size(n, 1) { iota(parent.begin(), parent.end(), 0); }
    int find(int a) { return a == parent[a] ? a : parent[a] = find(parent[a]); }
    bool same(int a, int b) { return find(a) == find(b); }
    void unite(int a, int b) {
        a = find(a), b = find(b);
        if (a == b) return;
        if (size[a] < size[b]) swap(a, b);
        parent[b] = a;
        size[a] += size[b];
    }
};

int n, m, q;
vector<pair<int, int>> forest[MAXN];  // (neighbour, day)
int up[MAXN][LOG + 1], maxDay[MAXN][LOG + 1], depth[MAXN];
DSU dsu(MAXN);

void dfs(int cur, int from) {
    for (auto [next, day] : forest[cur]) {
        if (next == from) continue;
        up[next][0] = cur;
        maxDay[next][0] = day;
        depth[next] = depth[cur] + 1;
        dfs(next, cur);
    }
}

void buildLifting() {
    for (int i = 1; i <= n; i++) {
        if (dsu.find(i) == i) {
            depth[i] = 0;
            up[i][0] = maxDay[i][0] = -1;
            dfs(i, -1);
        }
    }
    for (int j = 1; j <= LOG; j++) {
        for (int i = 1; i <= n; i++) {
            if (depth[i] < (1 << j)) {
                up[i][j] = maxDay[i][j] = -1;
                continue;
            }
            up[i][j] = up[up[i][j - 1]][j - 1];
            maxDay[i][j] = max(maxDay[i][j - 1], maxDay[up[i][j - 1]][j - 1]);
        }
    }
}

int query(int u, int v) {
    if (!dsu.same(u, v)) return -1;
    int res = 0;
    if (depth[u] > depth[v]) swap(u, v);
    int diff = depth[v] - depth[u];
    for (int j = LOG; j >= 0; j--) {
        if (up[v][j] != -1 && (diff >> j & 1)) {
            res = max(res, maxDay[v][j]);
            v = up[v][j];
        }
    }
    if (u == v) return res;
    for (int j = LOG; j >= 0; j--) {
        if (up[u][j] == -1 || up[v][j] == -1) continue;
        if (up[u][j] != up[v][j]) {
            res = max({res, maxDay[u][j], maxDay[v][j]});
            u = up[u][j];
            v = up[v][j];
        }
    }
    return max({res, maxDay[u][0], maxDay[v][0]});
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m >> q;
    for (int day = 1; day <= m; day++) {
        int a, b;
        cin >> a >> b;
        if (!dsu.same(a, b)) {
            dsu.unite(a, b);
            forest[a].push_back({b, day});
            forest[b].push_back({a, day});
        }
    }
    buildLifting();
    while (q--) {
        int u, v;
        cin >> u >> v;
        cout << query(u, v) << '\n';
    }
}
