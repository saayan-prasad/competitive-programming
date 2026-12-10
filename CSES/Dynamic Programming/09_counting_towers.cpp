// CSES 2413 - Counting Towers
// dp[i] = towers of height i, s[i] = prefix sum of dp.
// Recurrence dp[i] = 5*dp[i-1] - 2*s[i-2] (derived from the two-column
// merge/split cases). Answers are precomputed once to the maximum height.
#include <bits/stdc++.h>
using namespace std;

const int MOD = 1'000'000'007;
const int MAXH = 1'000'000;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<int> dp(MAXH + 1), s(MAXH + 1);
    dp[0] = s[0] = 1;
    dp[1] = 2;
    s[1] = s[0] + dp[1];

    for (int i = 2; i <= MAXH; i++) {
        long long v = (5LL * dp[i - 1] - 2LL * s[i - 2]) % MOD;
        dp[i] = v < 0 ? v + MOD : v;
        s[i] = s[i - 1] + dp[i];
        if (s[i] >= MOD) s[i] -= MOD;
    }

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        cout << dp[n] << '\n';
    }
}
