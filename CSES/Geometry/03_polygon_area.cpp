// CSES 2191 - Polygon Area
// Shoelace formula. The task asks for 2 * area, which is exactly |sum of cross
// products| and so stays an integer.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<pair<long long, long long>> p(n);
    for (auto &[x, y] : p) cin >> x >> y;

    long long twiceArea = 0;
    for (int i = 0; i < n; i++) {
        auto [x1, y1] = p[i];
        auto [x2, y2] = p[(i + 1) % n];
        twiceArea += x1 * y2 - x2 * y1;
    }
    cout << llabs(twiceArea) << '\n';
}
