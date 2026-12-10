// CSES 2183 - Missing Coin Sum
// Sorted, if every sum in 1..reach is makeable and the next coin is <= reach + 1,
// the range extends to reach + coin; otherwise reach + 1 is the answer.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<long long> coins(n);
    for (auto &c : coins) cin >> c;
    sort(coins.begin(), coins.end());

    long long reach = 0;
    for (long long c : coins) {
        if (c > reach + 1) break;
        reach += c;
    }
    cout << reach + 1 << '\n';
}
