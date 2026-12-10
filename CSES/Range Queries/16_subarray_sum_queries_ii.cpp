// CSES 3226 - Subarray Sum Queries II
// Same max-subarray node as the point-update version, but the queries are
// ranges, so the covering nodes are gathered left-to-right and folded in order
// -- combine is not commutative, so that order matters.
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
    long long positive = max(0LL, v);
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
        int l, r;
        cin >> l >> r;
        vector<int> leftNodes, rightNodes;
        for (l += size - 1, r += size - 1; l <= r; l /= 2, r /= 2) {
            if (l % 2 == 1) leftNodes.push_back(l++);
            if (r % 2 == 0) rightNodes.push_back(r--);
        }
        Node acc{};
        for (int i : leftNodes) acc = combine(acc, t[i]);
        for (auto it = rightNodes.rbegin(); it != rightNodes.rend(); ++it)
            acc = combine(acc, t[*it]);
        cout << acc.best << '\n';
    }
}
