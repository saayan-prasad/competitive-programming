// CSES 2431 - Digit Queries
// The d-digit numbers fill d * 9 * 10^(d-1) positions. Skip whole blocks until
// k falls inside one, then find the exact number and the digit within it.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q;
    cin >> q;
    while (q--) {
        long long k;
        cin >> k;
        long long digits = 1, count = 9;  // count = how many d-digit numbers
        while (k > digits * count) {
            k -= digits * count;
            digits++;
            count *= 10;
        }
        long long number = count / 9 + (k - 1) / digits;
        cout << to_string(number)[(k - 1) % digits] << '\n';
    }
}
