// CSES 1648 - Dynamic Range Sum Queries
// Point assignment plus range sum is exactly a Fenwick tree's job. Assignment
// is turned into an addition by keeping the current values alongside.
#include <bits/stdc++.h>
using namespace std;

struct Fenwick {
    vector<long long> t;
    explicit Fenwick(int n) : t(n + 1, 0) {}

    void add(int i, long long v) {
        for (; i < (int)t.size(); i += i & -i) t[i] += v;
    }

    long long prefix(int i) const {
        long long s = 0;
        for (; i > 0; i -= i & -i) s += t[i];
        return s;
    }

    long long range(int l, int r) const { return prefix(r) - prefix(l - 1); }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<long long> x(n + 1);
    Fenwick bit(n);
    for (int i = 1; i <= n; i++) {
        cin >> x[i];
        bit.add(i, x[i]);
    }

    while (q--) {
        int type;
        cin >> type;
        if (type == 1) {
            int k;
            long long u;
            cin >> k >> u;
            bit.add(k, u - x[k]);
            x[k] = u;
        } else {
            int a, b;
            cin >> a >> b;
            cout << bit.range(a, b) << '\n';
        }
    }
}
