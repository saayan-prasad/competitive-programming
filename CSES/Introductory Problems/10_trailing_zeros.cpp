// CSES 1618 - Trailing Zeros
// Count factors of 5 in n!: n/5 + n/25 + n/125 + ...
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n;
    cin >> n;
    long long zeros = 0;
    for (long long p = 5; p <= n; p *= 5) zeros += n / p;
    cout << zeros << '\n';
}
