// CodeChef INOI1301 - Calvins Game (INOI 2013, problem 1)
// Forward phase from k: fwd[i] = a[i] + max(fwd[i-1], fwd[i-2]) (moves of 1 or
// 2 to the right). Backward phase from n down to 1 reuses the same array: the
// best score reaching i on the way back is max(its forward value,
// a[i] + best of i+1 or i+2). The answer is the value at square 1.
// (Your earlier Java submission used the same two-phase DP.)
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    vector<long long> a(n + 1), dp(n + 1, LLONG_MIN);
    for (int i = 1; i <= n; i++) cin >> a[i];
    if (n == 1) {
        cout << 0 << '\n';
        return 0;
    }

    dp[k] = 0;
    for (int i = k + 1; i <= n; i++)
        dp[i] = (i == k + 1) ? a[i] : a[i] + max(dp[i - 1], dp[i - 2]);

    for (int i = n - 1; i > 0; i--) {
        if (i == n - 1) dp[i] = max(dp[i], dp[i + 1] + a[i]);
        else dp[i] = max({dp[i], dp[i + 1] + a[i], dp[i + 2] + a[i]});
    }
    cout << dp[1] << '\n';
}
