// CSES 2206 - Pizzeria Queries
// Each node stores the best price reachable from its own left end and from its
// own right end, i.e. min(p[i] + i - lo) and min(p[i] + hi - i). Rebasing those
// to a query position costs only the distance between the two endpoints, so a
// single root-to-leaf descent answers a query.
#include <bits/stdc++.h>
using namespace std;

const long long INF = 1e18;

struct SegTree {
    int size;
    vector<long long> fromLeft, fromRight;

    explicit SegTree(int n) {
        size = 1;
        while (size < n) size *= 2;
        fromLeft.assign(2 * size, INF);
        fromRight.assign(2 * size, INF);
    }

    void set(int x, int lo, int hi, int p, long long v) {
        if (lo == hi) {
            fromLeft[x] = fromRight[x] = v;
            return;
        }
        int mid = (lo + hi) / 2;
        if (p <= mid) set(2 * x, lo, mid, p, v);
        else set(2 * x + 1, mid + 1, hi, p, v);
        fromLeft[x] = min(fromLeft[2 * x], fromLeft[2 * x + 1] + (mid - lo + 1));
        fromRight[x] = min(fromRight[2 * x + 1], fromRight[2 * x] + (hi - mid));
    }

    long long query(int x, int lo, int hi, int p) const {
        if (lo == hi) return fromLeft[x];
        int mid = (lo + hi) / 2;
        if (p <= mid)
            return min(query(2 * x, lo, mid, p), fromLeft[2 * x + 1] + (mid - p + 1));
        return min(query(2 * x + 1, mid + 1, hi, p), fromRight[2 * x] + (p - mid));
    }

    void set(int p, long long v) { set(1, 0, size - 1, p, v); }
    long long query(int p) const { return query(1, 0, size - 1, p); }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    SegTree tree(n);
    for (int i = 0; i < n; i++) {
        long long p;
        cin >> p;
        tree.set(i, p);
    }

    while (q--) {
        int type;
        cin >> type;
        if (type == 1) {
            int k;
            long long x;
            cin >> k >> x;
            tree.set(k - 1, x);
        } else {
            int k;
            cin >> k;
            cout << tree.query(k - 1) << '\n';
        }
    }
}
