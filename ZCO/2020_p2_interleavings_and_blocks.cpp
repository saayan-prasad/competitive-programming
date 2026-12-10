// CodeChef ZCO20002 - Interleavings and Blocks (ZCO 2020, problem 2)
// dp[i][j][b] = (ways ending with a[i], ways ending with b[j]) for interleavings
// of a[1..i] and b[1..j] with exactly b blocks. Appending an element starts a
// new block unless it equals the previous last element. Base cases are the
// pure prefixes of a and of b.
#include <bits/stdc++.h>
using namespace std;

const long long MOD = 100'000'007;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n, m, k;
        cin >> n >> m >> k;
        vector<long long> a(n + 1), b(m + 1);
        for (int i = 1; i <= n; i++) cin >> a[i];
        for (int j = 1; j <= m; j++) cin >> b[j];
        a[0] = b[0] = -1;

        using Ways = pair<long long, long long>;  // (ends with a, ends with b)
        vector<vector<vector<Ways>>> dp(n + 1, vector<vector<Ways>>(m + 1, vector<Ways>(k + 1, {0, 0})));
        int blocks = 1;
        for (int i = 1; i <= n; i++) {
            if (i > 1) blocks += a[i] != a[i - 1];
            if (blocks <= k) dp[i][0][blocks] = {1, 0};
        }
        blocks = 1;
        for (int j = 1; j <= m; j++) {
            if (j > 1) blocks += b[j] != b[j - 1];
            if (blocks <= k) dp[0][j][blocks] = {0, 1};
        }

        for (int bl = 1; bl <= k; bl++) {
            for (int i = 1; i <= n; i++) {
                for (int j = 1; j <= m; j++) {
                    // last element is a[i]; previous last was a[i-1] or b[j]
                    long long endA = dp[i - 1][j][a[i] == a[i - 1] ? bl : bl - 1].first;
                    endA += dp[i - 1][j][a[i] == b[j] ? bl : bl - 1].second;
                    // last element is b[j]; previous last was b[j-1] or a[i]
                    long long endB = dp[i][j - 1][b[j] == b[j - 1] ? bl : bl - 1].second;
                    endB += dp[i][j - 1][b[j] == a[i] ? bl : bl - 1].first;
                    dp[i][j][bl] = {endA % MOD, endB % MOD};
                }
            }
        }
        cout << (dp[n][m][k].first + dp[n][m][k].second) % MOD << '\n';
    }
}
