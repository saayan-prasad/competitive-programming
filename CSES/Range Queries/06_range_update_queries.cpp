// CSES 1651 - Range Update Queries
// Range add with point reads is the dual of point add with range sums: hold a
// Fenwick over the difference array, so adding u on [a,b] is two point updates
// and reading position k is a prefix sum.
#include <bits/stdc++.h>
using namespace std;

struct Fenwick {
    vector<long long> t;
    explicit Fenwick(int n) : t(n + 2, 0) {}

    void add(int i, long long v) {
        for (; i < (int)t.size(); i += i & -i) t[i] += v;
    }

    long long prefix(int i) const {
        long long s = 0;
        for (; i > 0; i -= i & -i) s += t[i];
        return s;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    Fenwick diff(n);
    long long previous = 0;
    for (int i = 1; i <= n; i++) {
        long long v;
        cin >> v;
        diff.add(i, v - previous);
        previous = v;
    }

    while (q--) {
        int type;
        cin >> type;
        if (type == 1) {
            int a, b;
            long long u;
            cin >> a >> b >> u;
            diff.add(a, u);
            diff.add(b + 1, -u);
        } else {
            int k;
            cin >> k;
            cout << diff.prefix(k) << '\n';
        }
    }
}
