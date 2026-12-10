// CSES 1736 - Polynomial Queries
// Adding 1, 2, 3, ... across a range is an arithmetic progression, and those
// compose: a node's pending work is just (first term, common difference).
// Applying it to a width-w block adds a*w + d*(w-1)*w/2, and pushing to the
// right child shifts the first term forward by the left child's width.
#include <bits/stdc++.h>
using namespace std;

struct Node {
    long long val = 0;
    long long first = 0;      // pending progression: first term
    long long step = 0;       // pending progression: common difference
};

struct LazySegTree {
    int size;
    vector<Node> t;

    explicit LazySegTree(int n) {
        size = 1;
        while (size < n) size *= 2;
        t.assign(2 * size, Node{});
    }

    static Node apply(Node x, const Node &pending, long long width) {
        if (pending.first == 0 && pending.step == 0) return x;
        x.val += pending.first * width + pending.step * (width - 1) * width / 2;
        x.first += pending.first;
        x.step += pending.step;
        return x;
    }

    void push(int x, int lo, int hi) {
        if (lo == hi) {
            t[x].first = t[x].step = 0;
            return;
        }
        long long half = (hi - lo + 1) / 2;
        t[2 * x] = apply(t[2 * x], t[x], half);
        t[x].first += t[x].step * half;      // the right half starts further along
        t[2 * x + 1] = apply(t[2 * x + 1], t[x], half);
        t[x].first = t[x].step = 0;
    }

    void update(int x, int lo, int hi, int l, int r, Node v) {
        push(x, lo, hi);
        if (hi < l || r < lo) return;
        if (l <= lo && hi <= r) {
            v.first += (lo - l) * v.step;     // this block starts (lo - l) terms in
            t[x] = apply(t[x], v, hi - lo + 1);
            return;
        }
        int mid = (lo + hi) / 2;
        update(2 * x, lo, mid, l, r, v);
        update(2 * x + 1, mid + 1, hi, l, r, v);
        t[x].val = t[2 * x].val + t[2 * x + 1].val;
    }

    long long query(int x, int lo, int hi, int l, int r) {
        push(x, lo, hi);
        if (hi < l || r < lo) return 0;
        if (l <= lo && hi <= r) return t[x].val;
        int mid = (lo + hi) / 2;
        return query(2 * x, lo, mid, l, r) + query(2 * x + 1, mid + 1, hi, l, r);
    }

    void update(int l, int r) {
        Node v;
        v.first = v.step = 1;
        update(1, 0, size - 1, l, r, v);
    }
    long long query(int l, int r) { return query(1, 0, size - 1, l, r); }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    LazySegTree tree(n);
    for (int i = 0; i < n; i++) cin >> tree.t[tree.size + i].val;
    for (int i = tree.size - 1; i > 0; i--)
        tree.t[i].val = tree.t[2 * i].val + tree.t[2 * i + 1].val;

    while (m--) {
        int op, l, r;
        cin >> op >> l >> r;
        l--, r--;
        if (op == 1) tree.update(l, r);
        else cout << tree.query(l, r) << '\n';
    }
}
