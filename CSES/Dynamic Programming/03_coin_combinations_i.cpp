// CSES 1635 - Coin Combinations I
// Ordered sequences, so the sum is the outer loop: every permutation of the
// same multiset is reached along a different path.
#include <bits/stdc++.h>
using namespace std;

const int MOD = 1'000'000'007;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, x;
    cin >> n >> x;
    vector<int> coin(n);
    for (int &c : coin) cin >> c;

    vector<int> dp(x + 1, 0);
    dp[0] = 1;
    for (int s = 1; s <= x; s++)
        for (int c : coin) {
            if (c > s) continue;
            if ((dp[s] += dp[s - c]) >= MOD) dp[s] -= MOD;
        }

    cout << dp[x] << '\n';
}
