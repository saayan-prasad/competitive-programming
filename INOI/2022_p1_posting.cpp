// CodeChef INOI2201 - Posting (INOI 2022, problem 1)
// Sort people and posts by position. dp[i][j] = least total distance assigning
// the first j people to the first i posts, post i taking between lo_i and hi_i
// consecutive people. With cost[i][j] = prefix sum of |a - pos_i|:
//   dp[i][j] = cost[i][j] + min over r in [j - hi, j - lo] of (dp[i-1][r] - cost[i][r]),
// a sliding-window minimum kept in a monotonic deque.
#include <bits/stdc++.h>
using namespace std;

const long long INF = 1'000'000'000'000'000LL;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<long long> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];
    vector<array<long long, 3>> post(m + 1);  // position, min people, max people
    for (int i = 1; i <= m; i++) cin >> post[i][0] >> post[i][1] >> post[i][2];
    sort(a.begin() + 1, a.end());
    sort(post.begin() + 1, post.end());

    vector<vector<long long>> cost(m + 1, vector<long long>(n + 1, 0));
    for (int i = 1; i <= m; i++)
        for (int j = 1; j <= n; j++) cost[i][j] = cost[i][j - 1] + llabs(a[j] - post[i][0]);

    vector<vector<long long>> dp(m + 1, vector<long long>(n + 1, INF));
    dp[0][0] = 0;
    for (int i = 1; i <= m; i++) {
        auto value = [&](int r) { return dp[i - 1][r] - cost[i][r]; };
        deque<long long> window;  // non-decreasing values
        for (int j = 0; j <= n; j++) {
            int l = j - post[i][2], r = j - post[i][1];
            if (r >= 0) {
                while (!window.empty() && window.back() > value(r)) window.pop_back();
                window.push_back(value(r));
            }
            if (l > 0 && value(l - 1) == window.front()) window.pop_front();
            if (!window.empty()) dp[i][j] = min(dp[i][j], window.front() + cost[i][j]);
        }
    }
    if (dp[m][n] >= INF) cout << -1 << '\n';
    else cout << dp[m][n] << '\n';
}
