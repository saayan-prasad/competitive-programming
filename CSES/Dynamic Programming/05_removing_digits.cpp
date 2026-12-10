// CSES 1637 - Removing Digits
// dp[v] = fewest steps to reduce v to 0, each step subtracting one of v's digits.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> dp(n + 1, 0);
    for (int v = 1; v <= n; v++) {
        dp[v] = INT_MAX;
        for (int t = v; t > 0; t /= 10) {
            int digit = t % 10;
            if (digit) dp[v] = min(dp[v], dp[v - digit] + 1);
        }
    }

    cout << dp[n] << '\n';
}
