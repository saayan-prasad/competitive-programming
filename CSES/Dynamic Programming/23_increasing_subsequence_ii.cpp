// CSES 1748 - Increasing Subsequence II
// ways[v] = increasing subsequences ending in value v. Each element extends
// every subsequence ending in something smaller, or starts a new one, so the
// step needs a prefix sum over compressed values -- a Fenwick tree.
#include <bits/stdc++.h>
using namespace std;

const int MOD = 1'000'000'007;

struct Fenwick {
    vector<int> t;
    explicit Fenwick(int n) : t(n + 1, 0) {}

    void add(int i, int v) {
        for (; i < (int)t.size(); i += i & -i)
            if ((t[i] += v) >= MOD) t[i] -= MOD;
    }

    int sum(int i) const {
        int s = 0;
        for (; i > 0; i -= i & -i)
            if ((s += t[i]) >= MOD) s -= MOD;
        return s;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> x(n);
    for (int &v : x) cin >> v;

    vector<int> vals(x);
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());

    Fenwick bit(vals.size());
    int ans = 0;
    for (int v : x) {
        int rank = lower_bound(vals.begin(), vals.end(), v) - vals.begin() + 1;
        int ways = bit.sum(rank - 1) + 1;
        if (ways >= MOD) ways -= MOD;
        bit.add(rank, ways);
        if ((ans += ways) >= MOD) ans -= MOD;
    }

    cout << ans << '\n';
}
