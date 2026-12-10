// CodeChef ZCO23001 - Parchment (ZCO 2023, problem 1)
// pieces(k) = how many pieces of width k are needed to cover all the sorted
// points greedily; it decreases as k grows. Memoise it and binary search the
// smallest k with pieces(k) <= f for each query.
#include <bits/stdc++.h>
using namespace std;

int n;
long long a;
vector<long long> p;      // sorted points, 1-based
vector<long long> memo;   // pieces(k), -1 if not computed yet

long long pieces(long long k) {
    if (memo[k] != -1) return memo[k];
    long long count = 0;
    for (int l = 1; l <= n;) {
        l = upper_bound(p.begin() + 1, p.end(), p[l] + k) - p.begin();
        count++;
    }
    return memo[k] = count;
}

long long smallestWidth(long long f) {
    if (pieces(0) <= f) return 0;
    long long lo = 0, hi = a;  // pieces(lo) > f, pieces(hi) <= f
    while (lo + 1 < hi) {
        long long mid = (lo + hi) / 2;
        (pieces(mid) <= f ? hi : lo) = mid;
    }
    return hi;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> a;
    p.assign(n + 1, 0);
    for (int i = 1; i <= n; i++) cin >> p[i];
    sort(p.begin() + 1, p.end());
    memo.assign(a + 1, -1);

    int q;
    cin >> q;
    while (q--) {
        long long f;
        cin >> f;
        cout << smallestWidth(f) << '\n';
    }
}
