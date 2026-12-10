// CSES 1713 - Counting Divisors
// Trial division up to sqrt(x); each divisor i < sqrt(x) pairs with x / i.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int x;
        cin >> x;
        int divisors = 0;
        for (int i = 1; i * i <= x; i++) {
            if (x % i == 0) divisors += (i * i < x) ? 2 : 1;
        }
        cout << divisors << '\n';
    }
}
