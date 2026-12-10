// CodeChef ZCO13001 - Tournament (ZCO 2013, problem 1)
// Sum of |s_i - s_j| over all pairs: after sorting, s[i] contributes
// s[i] * i - (sum of the i smaller values).
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<long long> s(n);
    for (auto &x : s) cin >> x;
    sort(s.begin(), s.end());

    long long total = 0, prefix = 0;
    for (int i = 0; i < n; i++) {
        total += s[i] * i - prefix;
        prefix += s[i];
    }
    cout << total << '\n';
}
