// CSES 1137 - Subtree Queries
// An Euler tour numbers each subtree as one contiguous range, which turns the
// problem into point update plus range sum -- a Fenwick tree.
#include <bits/stdc++.h>
using namespace std;

struct Fenwick {
    vector<long long> t;
    explicit Fenwick(int n) : t(n + 1, 0) {}

    void add(int i, long long v) {
        for (; i < (int)t.size(); i += i & -i) t[i] += v;
    }

    long long prefix(int i) const {
        long long s = 0;
        for (; i > 0; i -= i & -i) s += t[i];
        return s;
    }

    long long range(int l, int r) const { return prefix(r) - prefix(l - 1); }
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
    for (int i = 1; i <= n; i++) bit.add(tin[i], val[i]);

    while (q--) {
        int type;
        cin >> type;
        if (type == 1) {
            int s;
            long long x;
            cin >> s >> x;
            bit.add(tin[s], x - val[s]);
            val[s] = x;
        } else {
            int s;
            cin >> s;
            cout << bit.range(tin[s], tout[s]) << '\n';
        }
    }
}
