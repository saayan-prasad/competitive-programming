// CodeChef INOI1501 - Special Sums (INOI 2015, problem 1)
// SSum(i, j) = a[i] + a[j] + sum of b strictly between them, going round the
// circle. With prefix sums of b:
//  - i <= j (no wrap): a Kadane-style scan keeping the best left end l.
//  - wrap-around (j < i): a[i] + (b after i) + best over j < i of a[j] + b[1..j-1],
//    tracked as a running prefix maximum.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<long long> a(n + 1), b(n + 1, 0);
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 1; i <= n; i++) cin >> b[i];
    for (int i = 1; i <= n; i++) b[i] += b[i - 1];  // prefix sums

    auto ssum = [&](int l, int r) { return l == r ? a[l] : a[l] + a[r] + b[r - 1] - b[l]; };

    long long best = LLONG_MIN;
    int l = 1;
    for (int r = 1; r <= n; r++) {
        best = max({best, a[r], ssum(l, r)});
        if (a[r] > a[l] + b[r] - b[l]) l = r;
    }

    vector<long long> bestLeft(n + 1);  // max over j <= i of a[j] + b[j-1]
    bestLeft[1] = a[1];
    for (int i = 2; i <= n; i++) bestLeft[i] = max(bestLeft[i - 1], a[i] + b[i - 1]);
    for (int i = n; i > 1; i--) best = max(best, a[i] + b[n] - b[i] + bestLeft[i - 1]);

    cout << best << '\n';
}
