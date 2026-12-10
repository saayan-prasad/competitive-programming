// CSES 1071 - Number Spiral
// Layer k = max(x, y) holds the numbers (k-1)^2 + 1 .. k^2. Its direction
// alternates with the parity of k, so the value is k^2 or (k-1)^2 + 1 plus an
// offset along the layer.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        long long x, y;
        cin >> x >> y;
        if (x > y) {
            long long start = (x & 1) ? x * x - 2 * x + 2 : x * x;
            cout << start + ((x & 1) ? y - 1 : 1 - y) << '\n';
        } else {
            long long start = (y & 1) ? y * y : y * y - 2 * y + 2;
            cout << start + ((y & 1) ? 1 - x : x - 1) << '\n';
        }
    }
}
