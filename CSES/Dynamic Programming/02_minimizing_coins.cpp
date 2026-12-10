// CSES 1634 - Minimizing Coins
// dp[s] = fewest coins summing to exactly s. INF marks "unreachable"; it is
// chosen larger than any real answer so no explicit reachability test is needed.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, x;
    cin >> n >> x;
    vector<int> coin(n);
    for (int &c : coin) cin >> c;

    const int INF = x + 1;
    vector<int> dp(x + 1, INF);
    dp[0] = 0;
    for (int s = 1; s <= x; s++)
        for (int c : coin)
            if (c <= s) dp[s] = min(dp[s], dp[s - c] + 1);

    cout << (dp[x] == INF ? -1 : dp[x]) << '\n';
}
