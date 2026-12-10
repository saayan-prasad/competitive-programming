// CodeChef TINOI17B - Training (INOI 2017, problem 2)
// Training j times turns the initial skill into s[j] (each step adds the cube of
// the digit sum). dp[i][j] = best total after i events having trained j times:
// either train at event i, or compete and earn s[j] * e[i].
#include <bits/stdc++.h>
using namespace std;

long long train(long long x) {
    long long digitSum = 0;
    for (long long y = x; y > 0; y /= 10) digitSum += y % 10;
    return x + digitSum * digitSum * digitSum;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<long long> s(n + 1), e(n + 1);
    cin >> s[0];
    for (int i = 1; i <= n; i++) s[i] = train(s[i - 1]);
    for (int i = 1; i <= n; i++) cin >> e[i];

    vector<vector<long long>> dp(n + 1, vector<long long>(n + 1, 0));
    dp[1][0] = s[0] * e[1];
    long long best = 0;
    for (int i = 2; i <= n; i++) {
        for (int j = 0; j <= i; j++) {
            if (j > 0) dp[i][j] = max(dp[i][j], dp[i - 1][j - 1]);           // train
            if (i - 1 >= j) dp[i][j] = max(dp[i][j], dp[i - 1][j] + s[j] * e[i]);  // compete
            if (i == n) best = max(best, dp[i][j]);
        }
    }
    cout << best << '\n';
}
