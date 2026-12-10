// CSES 1084 - Apartments
// Sort applicants and apartments, then sweep both with two pointers: match when
// within k, otherwise advance whichever side is smaller.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, k;
    cin >> n >> m >> k;
    vector<int> want(n), size(m);
    for (auto &x : want) cin >> x;
    for (auto &x : size) cin >> x;
    sort(want.begin(), want.end());
    sort(size.begin(), size.end());

    int i = 0, j = 0, matched = 0;
    while (i < n && j < m) {
        if (abs(want[i] - size[j]) <= k) {
            matched++;
            i++;
            j++;
        } else if (want[i] > size[j]) {
            j++;
        } else {
            i++;
        }
    }
    cout << matched << '\n';
}
