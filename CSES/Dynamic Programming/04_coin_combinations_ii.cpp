// CSES 1636 - Coin Combinations II
// Unordered combinations, so the coin is the outer loop: each coin is offered
// once, which fixes a canonical order and stops permutations being recounted.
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
    for (int c : coin)
        for (int s = c; s <= x; s++)
            if ((dp[s] += dp[s - c]) >= MOD) dp[s] -= MOD;

    cout << dp[x] << '\n';
}
