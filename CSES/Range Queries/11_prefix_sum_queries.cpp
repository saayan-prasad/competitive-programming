// CSES 2166 - Prefix Sum Queries
// Each node carries its total and its best prefix sum (never below 0, since an
// empty prefix is allowed). Merging keeps whichever is better: the left child's
// own best prefix, or all of the left child plus the right child's best prefix.
#include <bits/stdc++.h>
using namespace std;

struct Node {
    long long sum = 0, best = 0;
};

Node combine(const Node &l, const Node &r) {
    return {l.sum + r.sum, max({0LL, l.best, l.sum + r.best})};
}

Node leaf(long long v) { return {v, max(0LL, v)}; }

struct SegTree {
    int size;
    vector<Node> t;

    explicit SegTree(const vector<long long> &a) {
        size = 1;
        while (size < (int)a.size()) size *= 2;
        t.assign(2 * size, Node{});
        for (int i = 0; i < (int)a.size(); i++) t[size + i] = leaf(a[i]);
        for (int i = size - 1; i > 0; i--) t[i] = combine(t[2 * i], t[2 * i + 1]);
    }

    void set(int i, long long v) {
        t[i += size] = leaf(v);
        for (i /= 2; i > 0; i /= 2) t[i] = combine(t[2 * i], t[2 * i + 1]);
    }

    Node query(int x, int lo, int hi, int l, int r) const {
        if (r < lo || hi < l) return Node{};
        if (l <= lo && hi <= r) return t[x];
        int mid = (lo + hi) / 2;
        return combine(query(2 * x, lo, mid, l, r),
                       query(2 * x + 1, mid + 1, hi, l, r));
    }

    long long best(int l, int r) const { return query(1, 0, size - 1, l, r).best; }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<long long> x(n);
    for (long long &v : x) cin >> v;

    SegTree tree(x);
    while (q--) {
        int type;
        cin >> type;
        if (type == 1) {
            int k;
            long long u;
            cin >> k >> u;
            tree.set(k - 1, u);
        } else {
            int a, b;
            cin >> a >> b;
            cout << tree.best(a - 1, b - 1) << '\n';
        }
    }
}
