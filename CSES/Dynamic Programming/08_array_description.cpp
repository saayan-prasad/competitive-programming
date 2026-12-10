// CSES 1746 - Array Description
// dp[j] = ways to fill the prefix so the current position holds value j.
// Neighbours differ by at most 1, so each step gathers dp[j-1..j+1]; a fixed
// x[i] simply restricts which j survive. Only the previous row is ever needed.
#include <bits/stdc++.h>
using namespace std;

const int MOD = 1'000'000'007;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<int> x(n);
    for (int &v : x) cin >> v;

    // Sized m + 2 so the j-1 and j+1 lookups stay in range and read as 0.
    vector<int> dp(m + 2, 0), ndp(m + 2, 0);
    if (x[0]) dp[x[0]] = 1;
    else for (int j = 1; j <= m; j++) dp[j] = 1;

    for (int i = 1; i < n; i++) {
        fill(ndp.begin(), ndp.end(), 0);
        for (int j = 1; j <= m; j++) {
            if (x[i] && x[i] != j) continue;
            ndp[j] = (0LL + dp[j - 1] + dp[j] + dp[j + 1]) % MOD;
        }
        swap(dp, ndp);
    }

    int ans = 0;
    for (int j = 1; j <= m; j++)
        if ((ans += dp[j]) >= MOD) ans -= MOD;
    cout << ans << '\n';
}
