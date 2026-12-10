// CSES 1730 - Nim Game I
// Standard Nim: the first player wins iff the XOR of the heaps is non-zero.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n, x = 0;
        cin >> n;
        while (n--) {
            int heap;
            cin >> heap;
            x ^= heap;
        }
        cout << (x ? "first" : "second") << '\n';
    }
}
