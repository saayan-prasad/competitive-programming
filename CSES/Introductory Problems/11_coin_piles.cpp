// CSES 1754 - Coin Piles
// Say x moves take 1 from a and 2 from b, and y moves take 2 from a and 1 from b.
// Solve a = x + 2y, b = 2x + y and check x, y are non-negative integers.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        long long a, b;
        cin >> a >> b;
        long long total = (a + b) / 3;
        long long x = (total + (b - a)) / 2;
        long long y = (total - (b - a)) / 2;
        bool ok = x >= 0 && y >= 0 && a == x + 2 * y && b == 2 * x + y;
        cout << (ok ? "YES" : "NO") << '\n';
    }
}
