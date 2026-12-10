// CSES 1074 - Stick Lengths
// Sum of absolute deviations is minimised at the median.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<long long> p(n);
    for (auto &x : p) cin >> x;
    sort(p.begin(), p.end());

    long long median = p[n / 2], cost = 0;
    for (long long x : p) cost += llabs(median - x);
    cout << cost << '\n';
}
