// CSES 2181 - Counting Tilings
// Column DP. A mask marks the cells of a column covered by a horizontal domino
// sticking out into the next column. Cells *not* in the mask must pair off into
// vertical dominoes, which is what gapsPairUp checks.
#include <bits/stdc++.h>
using namespace std;

const int MOD = 1'000'000'007;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    int masks = 1 << n;

    auto gapsPairUp = [n](int mask) {
        for (int j = 0; j < n; j++) {
            if (mask >> j & 1) continue;
            j++;                                   // this gap must pair with the next cell
            if (j >= n || (mask >> j & 1)) return false;
        }
        return true;
    };

    vector<vector<int>> dp(masks, vector<int>(m, 0));
    for (int mask = 0; mask < masks; mask++)
        dp[mask][0] = gapsPairUp(mask);

    // from[cur] = masks the previous column may protrude, given cur protrudes next.
    vector<vector<int>> from(masks);
    for (int cur = 0; cur < masks; cur++)
        for (int prev = 0; prev < masks; prev++)
            if (!(cur & prev) && gapsPairUp(cur | prev))
                from[cur].push_back(prev);

    for (int col = 1; col < m; col++)
        for (int cur = 0; cur < masks; cur++)
            for (int prev : from[cur])
                if ((dp[cur][col] += dp[prev][col - 1]) >= MOD) dp[cur][col] -= MOD;

    cout << dp[0][m - 1] << '\n';   // nothing may stick out past the last column
}
