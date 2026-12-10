// CSES 1068 - Weird Algorithm
// Simulate the Collatz sequence directly: halve if even, 3n + 1 if odd.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n;
    cin >> n;
    while (n != 1) {
        cout << n << ' ';
        n = (n & 1) ? 3 * n + 1 : n / 2;
    }
    cout << n << '\n';
}
