// CSES 1725 - Dice Probability
// dp[i][s] = probability that i throws sum to s; add the rows a..b at the end.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, a, b;
    cin >> n >> a >> b;
    vector<vector<double>> dp(n + 1, vector<double>(6 * n + 1, 0.0));
    dp[0][0] = 1.0;
    for (int i = 0; i < n; i++)
        for (int s = 0; s <= 6 * i; s++)
            for (int face = 1; face <= 6; face++)
                dp[i + 1][s + face] += dp[i][s] / 6;

    double prob = 0;
    for (int s = a; s <= b; s++) prob += dp[n][s];
    cout << fixed << setprecision(6) << prob << '\n';
}
