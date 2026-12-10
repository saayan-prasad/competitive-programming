// CodeChef INOI1401 - Highway Bypass (INOI 2014, problem 1)
// Count paths moving only down or right, never more than d steps in a straight
// line. dp[i][j] = (ways arriving from above, ways arriving from the left); a
// run of up to d moves in one direction must follow a turn, so add the
// opposite-direction counts from the cells up to d back along that line.
#include <bits/stdc++.h>
using namespace std;

const int MOD = 20011;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int r, c, d;
    cin >> r >> c >> d;
    vector<vector<int>> open(r + 1, vector<int>(c + 1, 0));
    for (int i = 1; i <= r; i++)
        for (int j = 1; j <= c; j++) cin >> open[i][j];

    // (arrived moving down, arrived moving right)
    vector<vector<pair<int, int>>> dp(r + 1, vector<pair<int, int>>(c + 1, {0, 0}));
    dp[1][1] = {1, 1};
    for (int i = 1; i <= r; i++) {
        for (int j = 1; j <= c; j++) {
            if (!open[i][j]) continue;
            for (int k = i - 1; k >= i - d && k > 0 && open[k][j]; k--)
                dp[i][j].first = (dp[i][j].first + dp[k][j].second) % MOD;
            for (int k = j - 1; k >= j - d && k > 0 && open[i][k]; k--)
                dp[i][j].second = (dp[i][j].second + dp[i][k].first) % MOD;
        }
    }
    cout << (dp[r][c].first + dp[r][c].second) % MOD << '\n';
}
