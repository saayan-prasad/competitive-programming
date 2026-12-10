// CSES 3403 - Longest Common Subsequence
// dp[i][j] = LCS length of a[1..i] and b[1..j]. The table is then walked
// backwards from (n,m) to recover one witnessing subsequence.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<int> a(n + 1), b(m + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int j = 1; j <= m; j++) cin >> b[j];

    vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++)
            dp[i][j] = max({dp[i - 1][j],
                            dp[i][j - 1],
                            dp[i - 1][j - 1] + (a[i] == b[j])});

    vector<int> lcs;
    for (int i = n, j = m; i > 0 && j > 0; ) {
        if (a[i] == b[j] && dp[i][j] == dp[i - 1][j - 1] + 1) {
            lcs.push_back(a[i]);
            i--, j--;
        } else if (dp[i][j] == dp[i - 1][j]) {
            i--;
        } else {
            j--;
        }
    }
    reverse(lcs.begin(), lcs.end());

    cout << lcs.size() << '\n';
    for (int v : lcs) cout << v << ' ';
    cout << '\n';
}
