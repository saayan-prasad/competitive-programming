// CodeChef ZCO12004 - Round Table (ZCO 2012, problem 4)
// No two neighbours round the table may both be skipped, so at least one of the
// first three knights is chosen. Try each of them as a fixed chosen knight i,
// unroll the circle starting just after i, and solve the line with
// dp[j][1] = a[j] + min(dp[j-1][0], dp[j-1][1])  (knight j chosen)
// dp[j][0] = dp[j-1][1]                            (knight j skipped)
// A zero-cost sentinel at the end lets the last knight be skipped, since it sits
// next to the fixed knight i.
#include <bits/stdc++.h>
using namespace std;

const long long INF = 1e10;

// Cheapest valid choice along b[1..n]; b[n + 1] must be 0.
long long solveLine(const vector<long long> &b, int n) {
    vector<array<long long, 2>> dp(n + 2, {INF, INF});
    dp[0] = {0, 0};
    for (int j = 1; j < n + 2; j++) {
        dp[j][1] = b[j] + min(dp[j - 1][0], dp[j - 1][1]);
        dp[j][0] = dp[j - 1][1];
    }
    return min(dp[n + 1][0], dp[n + 1][1]);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<long long> a(n + 2, 0);
    for (int i = 1; i <= n; i++) cin >> a[i];

    if (n <= 3) {
        cout << *min_element(a.begin() + 1, a.begin() + n + 1) << '\n';
        return 0;
    }

    vector<long long> b(n + 1, 0);
    long long best = 0;
    for (int i = 1; i <= 3; i++) {
        int len = 0;
        for (int j = i + 1; j <= n; j++) b[++len] = a[j];
        for (int j = 1; j < i; j++) b[++len] = a[j];
        long long cost = a[i] + solveLine(b, n - 1);
        if (i == 1 || cost < best) best = cost;
    }
    cout << best << '\n';
}
