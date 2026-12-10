// CSES 1633 - Dice Combinations
// dp[s] = number of ordered dice sequences summing to exactly s.
#include <bits/stdc++.h>
using namespace std;

const int MOD = 1'000'000'007;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> dp(n + 1, 0);
    dp[0] = 1;
    for (int s = 1; s <= n; s++)
        for (int roll = 1; roll <= 6 && roll <= s; roll++)
            if ((dp[s] += dp[s - roll]) >= MOD) dp[s] -= MOD;

    cout << dp[n] << '\n';
}
