// CSES 1093 - Two Sets II
// Count subsets of {1..n-1} summing to half the total: pinning n to the other
// side breaks the two-fold symmetry, so no division by 2 is needed.
#include <bits/stdc++.h>
using namespace std;

const int MOD = 1'000'000'007;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    long long total = 1LL * n * (n + 1) / 2;
    if (total % 2) {
        cout << 0 << '\n';
        return 0;
    }
    int target = total / 2;

    vector<int> dp(target + 1, 0);
    dp[0] = 1;
    for (int i = 1; i < n; i++)
        for (int j = target; j >= i; j--)
            if ((dp[j] += dp[j - i]) >= MOD) dp[j] -= MOD;

    cout << dp[target] << '\n';
}
