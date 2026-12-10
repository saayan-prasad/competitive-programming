// CSES 1190 - Subarray Sum Queries
// Classic max-subarray segment tree: each node keeps its total, best prefix,
// best suffix and best inner subarray. Merging joins the left suffix to the
// right prefix. Only the root is ever read, since every query spans everything.
#include <bits/stdc++.h>
using namespace std;

struct Node {
    long long sum = 0, pref = 0, suf = 0, best = 0;
};

Node combine(const Node &l, const Node &r) {
    return {l.sum + r.sum,
            max(l.pref, l.sum + r.pref),
            max(r.suf, r.sum + l.suf),
            max({l.best, r.best, l.suf + r.pref})};
}

Node leaf(long long v) {
    long long positive = max(0LL, v);                  // the empty subarray is allowed
    return {v, positive, positive, positive};
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    int size = 1;
    while (size < n) size *= 2;
    vector<Node> t(2 * size);

    for (int i = 0; i < n; i++) {
        long long v;
        cin >> v;
        t[size + i] = leaf(v);
    }
    for (int i = size - 1; i > 0; i--) t[i] = combine(t[2 * i], t[2 * i + 1]);

    while (q--) {
        int k;
        long long v;
        cin >> k >> v;
        int i = size + k - 1;
        t[i] = leaf(v);
        for (i /= 2; i > 0; i /= 2) t[i] = combine(t[2 * i], t[2 * i + 1]);
        cout << t[1].best << '\n';
    }
}
