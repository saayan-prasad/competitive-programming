// CodeChef TWOPATHS - Two Paths (INOI 2018, problem 2)
// Row prefix sums s[i][j]. Each path goes from row 1 to row n, moving from
// column j-1 or j of the row above into column j, with at most k diagonal
// moves. A pair of paths (left at column l, right at column r) is scored as the
// difference of row prefix sums:
//  - dp[i][j][x]:  max total of s[row][col] along a path ending at (i, j) using x diagonals
//  - sub[i][j][x]: min total of s[row][col - 1] along such a path
// The answer is the best dp[n][r][k] - sub[n][l][k] with r >= l + k + 1.
#include <bits/stdc++.h>
using namespace std;

const long long INF = 1e18;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n, m, k;
        cin >> n >> m >> k;
        vector<vector<long long>> s(n + 1, vector<long long>(m + 1, 0));
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= m; j++) {
                cin >> s[i][j];
                s[i][j] += s[i][j - 1];
            }

        auto grid = [&]() {
            return vector<vector<vector<long long>>>(n + 1, vector<vector<long long>>(m + 1, vector<long long>(k + 1, 0)));
        };
        auto dp = grid(), sub = grid();
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= m; j++) {
                for (int x = 0; x <= k; x++) {
                    long long add = -INF;
                    if (i == 1) {
                        add = 0;
                    } else {
                        add = max(add, dp[i - 1][j][x]);
                        if (x > 0) {
                            add = max(add, dp[i - 1][j][x - 1]);
                            if (j != 1) add = max(add, dp[i - 1][j - 1][x - 1]);
                        }
                    }
                    dp[i][j][x] = s[i][j] + add;

                    long long take = INF;
                    if (i == 1 || j == 1) {
                        take = 0;
                    } else {
                        take = min(take, sub[i - 1][j][x]);
                        if (x > 0) take = min({take, sub[i - 1][j][x - 1], sub[i - 1][j - 1][x - 1]});
                    }
                    sub[i][j][x] = s[i][j - 1] + take;
                }
            }
        }

        long long best = -INF;
        for (int l = 1; l <= m; l++)
            for (int r = l + k + 1; r <= m; r++) best = max(best, dp[n][r][k] - sub[n][l][k]);
        cout << best << '\n';
    }
}
