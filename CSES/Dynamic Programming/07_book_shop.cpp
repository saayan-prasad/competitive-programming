// CSES 1158 - Book Shop
// 0/1 knapsack. dp[b] = most pages buyable with budget b; the budget loop runs
// downwards so each book is folded in at most once.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, x;
    cin >> n >> x;
    vector<int> price(n), pages(n);
    for (int &p : price) cin >> p;
    for (int &p : pages) cin >> p;

    vector<int> dp(x + 1, 0);
    for (int i = 0; i < n; i++)
        for (int b = x; b >= price[i]; b--)
            dp[b] = max(dp[b], dp[b - price[i]] + pages[i]);

    cout << dp[x] << '\n';
}
