// CSES 1640 - Sum of Two Values
// Scan left to right, keeping the values seen so far (with their index) in a set
// and looking up x - a[i] each time.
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

    set<pair<long long, int>> seen;
    for (int i = 0; i < n; i++) {
        auto it = seen.lower_bound({x - a[i], -1});
        if (it != seen.end() && it->first + a[i] == x) {
            cout << it->second + 1 << ' ' << i + 1 << '\n';
            return 0;
        }
        seen.insert({a[i], i});
    }
    cout << "IMPOSSIBLE\n";
}
