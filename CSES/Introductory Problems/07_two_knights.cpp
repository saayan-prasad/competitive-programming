// CSES 1072 - Two Knights
// Grow the board from (k-1)x(k-1) to kxk by adding a new row and column one cell
// at a time. Each new cell pairs with every cell placed before it (`free`),
// minus the earlier cells a knight there would attack.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    long long ans = 0;
    cout << ans << '\n';
    for (int k = 2; k <= n; k++) {
        long long free = (long long)k * k - 1;
        // new column, cells 1..k
        for (int j = 1; j <= k; j++) {
            ans += free;
            if (k > 2) {
                if (j - 1 > 0) ans--;
                if (j + 1 <= k) ans--;
            }
            if (j - 2 > 0) ans--;
            if (j + 2 <= k) ans--;
            free--;
        }
        // new row, cells 1..k-1
        for (int j = 1; j < k; j++) {
            ans += free;
            if (k > 2) {
                if (j - 1 > 0) ans--;
                if (j + 1 < k) ans--;
            }
            if (j - 2 > 0) ans--;
            if (j + 2 < k) ans--;
            free--;
        }
        cout << ans << '\n';
    }
}
