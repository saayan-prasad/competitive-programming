// CSES 1735 - Range Updates and Sums
// Lazy segment tree carrying two kinds of pending work: an assignment and an
// increment. An assignment wipes any increment beneath it, while an increment
// folds into whichever is already pending -- that ordering is the whole trick.
#include <bits/stdc++.h>
using namespace std;

struct Node {
    long long val = 0;
    long long assign = -1;      // -1 means "no pending assignment"
    long long add = 0;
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
        if (pending.assign == -1 && pending.add == 0) return x;

        if (pending.assign != -1) {
            x.assign = pending.assign;
            x.add = 0;
            x.val = width * pending.assign;
        } else {
            x.val += width * pending.add;
            if (x.assign != -1) x.assign += pending.add;
            else x.add += pending.add;
        }
        return x;
    }

    void push(int x, int lo, int hi) {
        if (lo == hi) {
            t[x].assign = -1;
            t[x].add = 0;
            return;
        }
        long long half = (hi - lo + 1) / 2;
        t[2 * x] = apply(t[2 * x], t[x], half);
        t[2 * x + 1] = apply(t[2 * x + 1], t[x], half);
        t[x].assign = -1;
        t[x].add = 0;
    }

    void update(int x, int lo, int hi, int l, int r, const Node &v) {
        push(x, lo, hi);
        if (hi < l || r < lo) return;
        if (l <= lo && hi <= r) {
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

    void update(int l, int r, const Node &v) { update(1, 0, size - 1, l, r, v); }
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
        if (op == 3) {
            cout << tree.query(l, r) << '\n';
            continue;
        }
        long long v;
        cin >> v;
        Node pending;
        if (op == 1) pending.add = v;       // add v across the range
        else pending.assign = v;            // set the range to v
        tree.update(l, r, pending);
    }
}
