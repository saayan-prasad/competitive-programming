// CSES 1090 - Ferris Wheel
// Sort weights. The heaviest child always gets a gondola, sharing it with the
// lightest remaining child if they fit together.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, x;
    cin >> n >> x;
    vector<int> p(n);
    for (auto &w : p) cin >> w;
    sort(p.begin(), p.end());

    int lo = 0, hi = n - 1, gondolas = 0;
    while (lo <= hi) {
        if (p[lo] + p[hi] <= x) lo++;
        hi--;
        gondolas++;
    }
    cout << gondolas << '\n';
}
