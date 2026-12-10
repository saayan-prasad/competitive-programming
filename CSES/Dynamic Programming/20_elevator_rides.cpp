// CSES 1653 - Elevator Rides
// dp[mask] = (rides used, weight already in the last ride) for the people in
// mask, minimised lexicographically -- fewest rides first, then the lightest
// final ride, which is exactly what leaves the most room for whoever is next.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, x;
    cin >> n >> x;
    vector<int> w(n);
    for (int &v : w) cin >> v;

    vector<pair<int, long long>> dp(1 << n, {n + 1, 0});
    dp[0] = {1, 0};
    for (int mask = 1; mask < (1 << n); mask++)
        for (int j = 0; j < n; j++) {
            if (!(mask >> j & 1)) continue;
            auto cand = dp[mask ^ (1 << j)];
            if (cand.second + w[j] > x) {         // j does not fit, start a new ride
                cand.first++;
                cand.second = 0;
            }
            cand.second += w[j];
            dp[mask] = min(dp[mask], cand);
        }

    cout << dp[(1 << n) - 1].first << '\n';
}
