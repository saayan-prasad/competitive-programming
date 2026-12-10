// CodeChef ZCO26P2 - Rows (ZCO 2026, problem 2)
// Bitmask DP over the k columns. dp[i][mask] = best value using rows 0..i with
// the columns in mask covered. Taking row i costs a[i] once and lets it cover
// any set of columns, built up one column at a time from smaller masks;
// otherwise row i is skipped. The answer is the best full-mask value.
#include <bits/stdc++.h>
using namespace std;

const int NEG_INF = -1e9;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    vector<vector<int>> b(n, vector<int>(k));
    for (int i = 0; i < n; i++) {
        cin >> a[i];
        for (auto &x : b[i]) cin >> x;
    }

    int full = 1 << k;
    vector<vector<int>> dp(n, vector<int>(full, NEG_INF));
    dp[0][0] = 0;
    for (int mask = 1; mask < full; mask++) {
        int value = -a[0];
        for (int j = 0; j < k; j++)
            if (mask >> j & 1) value += b[0][j];
        dp[0][mask] = value;
    }
    int best = dp[0][full - 1];

    for (int i = 1; i < n; i++) {
        // Take row i: pay a[i], then add its columns one by one.
        for (int mask = 0; mask < full; mask++) {
            dp[i][mask] = dp[i - 1][mask] - a[i];
            for (int j = 0; j < k; j++)
                if (mask >> j & 1) dp[i][mask] = max(dp[i][mask], dp[i][mask ^ (1 << j)] + b[i][j]);
        }
        // Or skip row i.
        for (int mask = 0; mask < full; mask++) dp[i][mask] = max(dp[i][mask], dp[i - 1][mask]);
        best = max(best, dp[i][full - 1]);
    }
    cout << best << '\n';
}
