// CodeChef INOI1602 - Brackets (INOI 2016, problem 2)
// Interval DP: dp[i][j] = best sum of a well-bracketed subsequence of i..j.
// Either drop an end, or match bracket i with a closing x (b[x] = b[i] + k) and
// solve the inside (i+1..x-1) and the rest (x+1..j) independently.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    vector<long long> v(n + 1);
    vector<int> b(n + 1);
    for (int i = 1; i <= n; i++) cin >> v[i];
    for (int i = 1; i <= n; i++) cin >> b[i];

    vector<vector<long long>> dp(n + 2, vector<long long>(n + 2, 0));
    for (int i = n - 1; i > 0; i--) {
        for (int j = i + 1; j <= n; j++) {
            dp[i][j] = max(dp[i][j - 1], dp[i + 1][j]);
            for (int x = i + 1; x <= j; x++) {
                if (b[i] + k != b[x]) continue;
                long long pair = max(0LL, v[i] + v[x]);
                dp[i][j] = max(dp[i][j], dp[i + 1][x - 1] + pair + dp[x + 1][j]);
            }
        }
    }
    cout << dp[1][n] << '\n';
}
