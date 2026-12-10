// CSES 3356 - Distinct Values Queries II
// A range holds all-distinct values exactly when no element in it has a twin
// inside the range. So track, per position, the previous and next index holding
// the same value; the range [a,b] is distinct iff max(prev) < a and min(next) > b.
// Two segment trees give those extremes; a set per value maintains the links.
#include <bits/stdc++.h>
using namespace std;

struct MinOp { int operator()(int a, int b) const { return min(a, b); } };
struct MaxOp { int operator()(int a, int b) const { return max(a, b); } };

template <class Op>
struct SegTree {
    int size, id;
    vector<int> t;
    Op op;

    SegTree(int n, int identity) : id(identity) {
        size = 1;
        while (size < n) size *= 2;
        t.assign(2 * size, id);
    }

    void set(int i, int v) {
        t[i += size] = v;
        for (i /= 2; i > 0; i /= 2) t[i] = op(t[2 * i], t[2 * i + 1]);
    }

    int query(int l, int r) const {
        int res = id;
        for (l += size, r += size; l <= r; l /= 2, r /= 2) {
            if (l % 2 == 1) res = op(res, t[l++]);
            if (r % 2 == 0) res = op(res, t[r--]);
        }
        return res;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    map<int, int> comp;
    int labels = 0;
    auto label = [&](int v) {
        auto it = comp.find(v);
        if (it != comp.end()) return it->second;
        return comp[v] = labels++;
    };

    vector<int> x(n);
    vector<set<int>> pos(n + q + 1);
    for (int i = 0; i < n; i++) {
        int v;
        cin >> v;
        x[i] = label(v);
        pos[x[i]].insert(i);
    }

    SegTree<MaxOp> prevTree(n, -1);
    SegTree<MinOp> nextTree(n, n);

    auto refresh = [&](int i) {
        const set<int> &occ = pos[x[i]];
        auto it = occ.find(i);
        auto after = next(it);
        nextTree.set(i, after == occ.end() ? n : *after);
        prevTree.set(i, it == occ.begin() ? -1 : *prev(it));
    };
    for (int i = 0; i < n; i++) refresh(i);

    while (q--) {
        int type;
        cin >> type;
        if (type == 1) {
            int k, u;
            cin >> k >> u;
            k--;

            int old = x[k];
            pos[old].erase(k);
            {   // the two entries that were k's neighbours in the old value
                set<int> &occ = pos[old];
                auto it = occ.upper_bound(k);
                if (it != occ.end()) refresh(*it);
                if (it != occ.begin()) refresh(*prev(it));
            }

            x[k] = label(u);
            pos[x[k]].insert(k);
            refresh(k);
            {   // and k's new neighbours in the new value
                set<int> &occ = pos[x[k]];
                auto it = occ.find(k);
                auto after = next(it);
                if (after != occ.end()) refresh(*after);
                if (it != occ.begin()) refresh(*prev(it));
            }
        } else {
            int a, b;
            cin >> a >> b;
            a--, b--;
            bool distinct = prevTree.query(a, b) < a && nextTree.query(a, b) > b;
            cout << (distinct ? "YES" : "NO") << '\n';
        }
    }
}
