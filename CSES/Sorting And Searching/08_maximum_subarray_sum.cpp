// CSES 1643 - Maximum Subarray Sum
// Kadane: best sum ending at i is a[i] or a[i] plus the best sum ending at i - 1.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    long long best = LLONG_MIN, endingHere = 0;
    for (int i = 0; i < n; i++) {
        long long a;
        cin >> a;
        endingHere = (i == 0) ? a : max(a, endingHere + a);
        best = max(best, endingHere);
    }
    cout << best << '\n';
}
