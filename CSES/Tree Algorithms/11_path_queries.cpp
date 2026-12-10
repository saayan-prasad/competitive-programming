// CSES 1138 - Path Queries
// Euler tour again, but read the other way round: if every node adds its value
// across its whole subtree range, then the value sitting at a single position
// is the sum over all its ancestors -- exactly the root-to-node path sum.
// That is range update plus point query, so the Fenwick holds a difference array.
#include <bits/stdc++.h>
using namespace std;

struct Fenwick {
    vector<long long> t;
    explicit Fenwick(int n) : t(n + 2, 0) {}

    void add(int i, long long v) {
        for (; i < (int)t.size(); i += i & -i) t[i] += v;
    }

    void addRange(int l, int r, long long v) {
        add(l, v);
        add(r + 1, -v);
    }

    long long at(int i) const {
        long long s = 0;
        for (; i > 0; i -= i & -i) s += t[i];
        return s;
    }
};

int n, q, timer = 0;
vector<vector<int>> adj;
vector<int> tin, tout;

void dfs(int x, int p) {
    tin[x] = ++timer;
    for (int y : adj[x])
        if (y != p) dfs(y, x);
    tout[x] = timer;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> q;
    vector<long long> val(n + 1);
    for (int i = 1; i <= n; i++) cin >> val[i];
    adj.assign(n + 1, {});
    tin.assign(n + 1, 0);
    tout.assign(n + 1, 0);
    for (int i = 1; i < n; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    dfs(1, 0);
    Fenwick bit(n);
    for (int i = 1; i <= n; i++) bit.addRange(tin[i], tout[i], val[i]);

    while (q--) {
        int type;
        cin >> type;
        if (type == 1) {
            int s;
            long long x;
            cin >> s >> x;
            bit.addRange(tin[s], tout[s], x - val[s]);
            val[s] = x;
        } else {
            int s;
            cin >> s;
            cout << bit.at(tin[s]) << '\n';
        }
    }
}
