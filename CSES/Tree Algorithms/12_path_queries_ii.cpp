// CSES 2134 - Path Queries II
// Heavy-light decomposition. Each node is placed so that every heavy chain is
// contiguous, letting a max segment tree answer a chain slice directly. A path
// query then climbs chain by chain -- O(log n) chains, each one segment query.
#include <bits/stdc++.h>
using namespace std;

struct MaxTree {
    int size;
    vector<long long> t;

    explicit MaxTree(int n) {
        size = 1;
        while (size < n) size *= 2;
        t.assign(2 * size, LLONG_MIN);
    }

    void set(int i, long long v) {
        t[i += size] = v;
        for (i /= 2; i > 0; i /= 2) t[i] = max(t[2 * i], t[2 * i + 1]);
    }

    long long query(int l, int r) const {
        long long res = LLONG_MIN;
        for (l += size, r += size; l <= r; l /= 2, r /= 2) {
            if (l % 2 == 1) res = max(res, t[l++]);
            if (r % 2 == 0) res = max(res, t[r--]);
        }
        return res;
    }
};

int n, q, timer = 0;
vector<vector<int>> adj;
vector<int> parent, heavy, depth, subtree, head, pos;

int computeSizes(int x, int p) {
    parent[x] = p;
    subtree[x] = 1;
    int biggest = 0;
    for (int y : adj[x]) {
        if (y == p) continue;
        depth[y] = depth[x] + 1;
        int s = computeSizes(y, x);
        subtree[x] += s;
        if (s > biggest) {
            biggest = s;
            heavy[x] = y;
        }
    }
    return subtree[x];
}

void decompose(int x, int chainHead) {
    head[x] = chainHead;
    pos[x] = timer++;
    if (heavy[x]) decompose(heavy[x], chainHead);      // the heavy child stays in the chain
    for (int y : adj[x])
        if (y != parent[x] && y != heavy[x]) decompose(y, y);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> q;
    vector<long long> val(n + 1);
    for (int i = 1; i <= n; i++) cin >> val[i];
    adj.assign(n + 1, {});
    parent.assign(n + 1, 0);
    heavy.assign(n + 1, 0);
    depth.assign(n + 1, 0);
    subtree.assign(n + 1, 0);
    head.assign(n + 1, 0);
    pos.assign(n + 1, 0);
    for (int i = 1; i < n; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    computeSizes(1, 0);
    decompose(1, 1);

    MaxTree tree(n);
    for (int i = 1; i <= n; i++) tree.set(pos[i], val[i]);

    while (q--) {
        int type;
        cin >> type;
        if (type == 1) {
            int s;
            long long x;
            cin >> s >> x;
            val[s] = x;
            tree.set(pos[s], x);
        } else {
            int a, b;
            cin >> a >> b;
            long long res = LLONG_MIN;
            while (head[a] != head[b]) {
                if (depth[head[a]] < depth[head[b]]) swap(a, b);
                res = max(res, tree.query(pos[head[a]], pos[a]));
                a = parent[head[a]];
            }
            if (pos[a] > pos[b]) swap(a, b);
            res = max(res, tree.query(pos[a], pos[b]));
            cout << res << ' ';
        }
    }
    cout << '\n';
}
