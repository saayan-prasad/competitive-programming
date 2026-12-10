// CSES 1617 - Bit Strings
// 2^n mod 1e9+7, doubling n times.
#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1'000'000'007;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    long long ans = 1;
    while (n--) ans = ans * 2 % MOD;
    cout << ans << '\n';
}
