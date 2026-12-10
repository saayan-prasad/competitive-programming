// CSES 1641 - Sum of Three Values
// For each middle index i, the set holds (value, index) for indices after i.
// Try every j < i and look up x - a[i] - a[j] in the set: O(n^2 log n).
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, x;
    cin >> n >> x;
    vector<int> a(n);
    for (auto &v : a) cin >> v;

    set<pair<int, int>> after;
    for (int k = 2; k < n; k++) after.insert({a[k], k});
    for (int i = 1; i < n; i++) {
        if (i != 1) after.erase({a[i], i});
        for (int j = 0; j < i; j++) {
            int need = x - a[i] - a[j];
            auto it = after.lower_bound({need, -1});
            if (it != after.end() && it->first == need) {
                cout << j + 1 << ' ' << i + 1 << ' ' << it->second + 1 << '\n';
                return 0;
            }
        }
    }
    cout << "IMPOSSIBLE\n";
}
