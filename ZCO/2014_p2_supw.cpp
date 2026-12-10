// CodeChef ZCO14002 - SUPW (ZCO 2014, problem 2)
// No three consecutive days may all be skipped. dp[i] = least time if day i is
// worked: a[i] + min(dp[i-1], dp[i-2], dp[i-3]) (any of the first three days can
// be the first worked day). The answer is the best of the last three days.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<long long> a(n), dp(n);
    for (auto &x : a) cin >> x;

    for (int i = 0; i < n; i++) {
        dp[i] = a[i];
        if (i > 2) dp[i] += min({dp[i - 1], dp[i - 2], dp[i - 3]});
    }
    long long best = dp[n - 1];
    if (n > 1) best = min(best, dp[n - 2]);
    if (n > 2) best = min(best, dp[n - 3]);
    cout << best << '\n';
}
