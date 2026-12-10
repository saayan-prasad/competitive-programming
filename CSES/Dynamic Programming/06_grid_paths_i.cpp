// CSES 1638 - Grid Paths I
// dp[i][j] = paths from the corner to (i,j) moving only right or down.
// A trap square keeps its count at 0, so nothing ever routes through it.
#include <bits/stdc++.h>
using namespace std;

const int MOD = 1'000'000'007;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<string> grid(n);
    for (string &row : grid) cin >> row;

    vector<vector<int>> dp(n, vector<int>(n, 0));
    dp[0][0] = (grid[0][0] == '.');
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            if ((i == 0 && j == 0) || grid[i][j] == '*') continue;
            int ways = (i > 0 ? dp[i - 1][j] : 0) + (j > 0 ? dp[i][j - 1] : 0);
            dp[i][j] = ways >= MOD ? ways - MOD : ways;
        }

    cout << dp[n - 1][n - 1] << '\n';
}
