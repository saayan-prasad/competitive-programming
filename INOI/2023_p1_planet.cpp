// CodeChef INOI2301 - Planet (INOI 2023, problem 1)
// Split the sequence into k + 1 consecutive groups; a group costs
// (max a in it) * (sum of b in it). dp[g][j] = least cost covering the first j
// items with g groups, trying every start i1 of the last group: O(k * n^2).
#include <bits/stdc++.h>
using namespace std;

const long long INF = 1e18 + 7;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    k++;  // number of groups
    vector<long long> a(n + 1), b(n + 1);
    for (int i = 1; i <= n; i++) cin >> b[i];
    for (int i = 1; i <= n; i++) cin >> a[i];

    vector<vector<long long>> dp(k + 1, vector<long long>(n + 1, INF));
    dp[0][0] = 0;
    for (int g = 1; g <= k; g++) {
        for (int j = g; j <= n; j++) {
            long long mx = 0, sum = 0;
            for (int start = j; start >= g; start--) {
                mx = max(mx, a[start]);
                sum += b[start];
                dp[g][j] = min(dp[g][j], dp[g - 1][start - 1] + mx * sum);
            }
        }
    }
    cout << dp[k][n] << '\n';
}
