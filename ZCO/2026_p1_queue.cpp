// CodeChef ZCO26P1 - Queue (ZCO 2026, problem 1)
// Answer = sum(b) + min(0, min prefix sum of c), where c[i] = a[i] - b[i]. A lazy
// segment tree over the prefix sums of c handles point updates as suffix adds
// (changing c[i] shifts every prefix from i on) and gives the minimum.
#include <bits/stdc++.h>
using namespace std;

const long long INF = 1e10;

struct SegTree {
    int n;
    vector<long long> tree, lazy;

    SegTree(const vector<long long> &c) {
        int m = c.size();
        n = 1;
        while (n < m) n *= 2;
        tree.assign(2 * n, 0);
        lazy.assign(2 * n, 0);
        for (int i = 0; i < m; i++) tree[i + n] = c[i] + (i ? tree[i + n - 1] : 0);
        for (int i = n - 1; i > 0; i--) tree[i] = min(tree[2 * i], tree[2 * i + 1]);
    }
    void push(int x, int lx, int rx) {
        if (lx != rx) {
            for (int ch : {2 * x, 2 * x + 1}) {
                tree[ch] += lazy[x];
                lazy[ch] += lazy[x];
            }
        }
        lazy[x] = 0;
    }
    void add(int x, int lx, int rx, int l, int r, long long v) {
        push(x, lx, rx);
        if (rx < l || r < lx) return;
        if (l <= lx && rx <= r) {
            tree[x] += v;
            lazy[x] += v;
            return;
        }
        int mid = (lx + rx) / 2;
        add(2 * x, lx, mid, l, r, v);
        add(2 * x + 1, mid + 1, rx, l, r, v);
        tree[x] = min(tree[2 * x], tree[2 * x + 1]);
    }
    void add(int l, int r, long long v) { add(1, 0, n - 1, l, r, v); }
    long long minimum(int x, int lx, int rx, int l, int r) {
        push(x, lx, rx);
        if (rx < l || r < lx) return INF;
        if (l <= lx && rx <= r) return tree[x];
        int mid = (lx + rx) / 2;
        return min(minimum(2 * x, lx, mid, l, r), minimum(2 * x + 1, mid + 1, rx, l, r));
    }
    long long minimum() { return minimum(1, 0, n - 1, 0, n - 1); }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<long long> a(n), b(n), c(n);
    for (auto &x : a) cin >> x;
    for (auto &x : b) cin >> x;
    long long totalB = 0;
    for (int i = 0; i < n; i++) {
        c[i] = a[i] - b[i];
        totalB += b[i];
    }

    SegTree tree(c);
    cout << totalB + min(0LL, tree.minimum()) << '\n';
    while (q--) {
        int i;
        long long av, bv;
        cin >> i >> av >> bv;
        i--;
        tree.add(i, n - 1, (av - bv) - c[i]);
        totalB += bv - b[i];
        a[i] = av, b[i] = bv, c[i] = av - bv;
        cout << totalB + min(0LL, tree.minimum()) << '\n';
    }
}
