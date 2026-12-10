// CSES 1097 - Removal Game
// d[j] = best achievable (my total - opponent's total) on a window, both
// players optimal. Rows go from short windows to long, and row i only reads
// row i+1 and its own earlier entries, so one array suffices.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<long long> x(n + 1);
    for (int i = 1; i <= n; i++) cin >> x[i];

    vector<long long> d(n + 1, 0);
    for (int i = n; i >= 1; i--) {
        d[i] = x[i];                                  // window [i, i]
        for (int j = i + 1; j <= n; j++)
            d[j] = max(x[i] - d[j],       // d[j] still holds dp[i+1][j]
                       x[j] - d[j - 1]);  // d[j-1] already holds dp[i][j-1]
    }

    long long total = accumulate(x.begin(), x.end(), 0LL);
    cout << (total + d[n]) / 2 << '\n';
}
