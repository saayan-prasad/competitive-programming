// CodeChef INOI1201 - Triathlon (INOI 2012, problem 1)
// The first event (x) is sequential; the other two (y + z) run in parallel.
// Send citizens in decreasing order of y + z: finish time = max over i of
// (sum of x up to i) + (y + z of i).
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<pair<long long, long long>> c(n);  // (x, y + z)
    for (auto &[first, rest] : c) {
        long long x, y, z;
        cin >> x >> y >> z;
        first = x, rest = y + z;
    }
    sort(c.begin(), c.end(), [](const auto &l, const auto &r) { return l.second > r.second; });

    long long finish = 0, elapsed = 0;
    for (auto [x, rest] : c) {
        elapsed += x;
        finish = max(finish, elapsed + rest);
    }
    cout << finish << '\n';
}
