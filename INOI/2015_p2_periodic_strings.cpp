// CodeChef INOI1502 - Periodic Strings (INOI 2015, problem 2)
// Count non-periodic binary strings of length n (mod m): of the 2^n strings,
// subtract those whose smallest period d is a proper divisor of n, i.e.
// dp[n] = 2^n - sum of dp[d] over proper divisors d of n.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n, m;
    cin >> n >> m;
    if (n <= 2) {
        cout << 2 % m << '\n';
        return 0;
    }

    vector<long long> dp(n + 1);
    dp[1] = dp[2] = 2 % m;
    long long pow2 = 4 % m;
    for (long long i = 3; i <= n; i++) {
        pow2 = pow2 * 2 % m;
        dp[i] = pow2;
        for (long long j = 1; j * j <= i; j++) {
            if (i % j != 0) continue;
            dp[i] = ((dp[i] - dp[j]) % m + m) % m;
            if (j != 1 && j * j != i) dp[i] = ((dp[i] - dp[i / j]) % m + m) % m;
        }
    }
    cout << dp[n] << '\n';
}
