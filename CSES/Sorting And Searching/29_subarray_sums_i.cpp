// CSES 1660 - Subarray Sums I
// All values are positive, so prefix sums are strictly increasing. For each
// start, binary search for prefix[start] + x among the later prefix sums.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long x;
    cin >> n >> x;
    vector<long long> prefix(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        cin >> prefix[i];
        prefix[i] += prefix[i - 1];
    }

    long long count = 0;
    for (int i = 0; i < n; i++) {
        auto [lo, hi] = equal_range(prefix.begin() + i + 1, prefix.end(), prefix[i] + x);
        count += hi - lo;
    }
    cout << count << '\n';
}
