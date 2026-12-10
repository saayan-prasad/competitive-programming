// CSES 1712 - Exponentiation II
// By Fermat's little theorem the exponent can be reduced mod p - 1:
// a^(b^c) mod p = a^(b^c mod (p-1)) mod p.
#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1'000'000'007;

long long power(long long x, long long y, long long mod) {
    if (y == 0) return 1;
    long long half = power(x, y / 2, mod);
    long long result = half * half % mod;
    if (y & 1) result = result * x % mod;
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        long long a, b, c;
        cin >> a >> b >> c;
        cout << power(a, power(b, c, MOD - 1), MOD) << '\n';
    }
}
