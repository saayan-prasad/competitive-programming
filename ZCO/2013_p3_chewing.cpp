// CodeChef ZCO13003 - Chewing (ZCO 2013, problem 3)
// Count pairs with sum < k. After sorting, for each r keep l as the last index
// with a[l] + a[r] < k (it only moves left as r grows); r pairs with indices
// 0..min(l, r - 1).
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long k;
    cin >> n >> k;
    vector<long long> a(n);
    for (auto &x : a) cin >> x;
    sort(a.begin(), a.end());

    long long pairs = 0;
    int l = n - 1;
    for (int r = 0; r < n; r++) {
        while (l >= 0 && a[l] + a[r] >= k) l--;
        pairs += min(l + 1, r);
    }
    cout << pairs << '\n';
}
