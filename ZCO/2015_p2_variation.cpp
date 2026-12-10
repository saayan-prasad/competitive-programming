// CodeChef ZCO15002 - Variation (ZCO 2015, problem 2)
// Count pairs with difference >= k. After sorting, for each r the indices
// 0..l-1 are exactly those with a[r] - a[i] >= k, and l only moves right.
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
    int l = 0;
    for (int r = 0; r < n; r++) {
        while (a[r] - a[l] >= k) l++;
        pairs += l;
    }
    cout << pairs << '\n';
}
