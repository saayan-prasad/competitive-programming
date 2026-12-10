// CSES 1623 - Apple Division
// n <= 20, so try every subset as the first group (2^n * n).
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<long long> p(n);
    long long total = 0;
    for (auto &x : p) cin >> x, total += x;

    long long best = total;
    for (int mask = 0; mask < (1 << n); mask++) {
        long long group = 0;
        for (int j = 0; j < n; j++)
            if (mask >> j & 1) group += p[j];
        best = min(best, llabs(group - (total - group)));
    }
    cout << best << '\n';
}
