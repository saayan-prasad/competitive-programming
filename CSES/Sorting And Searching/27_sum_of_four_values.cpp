// CSES 1642 - Sum of Four Values
// Split as (j, i) and (k, l) with j < i < k < l. For each i, the set holds the
// pair sums a[k] + a[l] with i < k < l; try every j < i and look up the rest.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long x;
    cin >> n >> x;
    vector<long long> a(n);
    for (auto &v : a) cin >> v;
    if (n < 4) {
        cout << "IMPOSSIBLE\n";
        return 0;
    }

    set<pair<long long, pair<int, int>>> pairsAfter;  // (a[k] + a[l], (k, l))
    for (int k = 2; k < n; k++)
        for (int l = k + 1; l < n; l++) pairsAfter.insert({a[k] + a[l], {k, l}});

    for (int i = 1; i <= n - 3; i++) {
        if (i != 1)
            for (int l = i + 1; l < n; l++) pairsAfter.erase({a[i] + a[l], {i, l}});
        for (int j = 0; j < i; j++) {
            long long need = x - a[i] - a[j];
            auto it = pairsAfter.lower_bound({need, {-1, -1}});
            if (it == pairsAfter.end() || it->first != need) continue;
            auto [k, l] = it->second;
            cout << j + 1 << ' ' << i + 1 << ' ' << k + 1 << ' ' << l + 1 << '\n';
            return 0;
        }
    }
    cout << "IMPOSSIBLE\n";
}
