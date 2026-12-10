// CSES 1750 - Planets Queries I
// Binary lifting: up[k][v] is where v lands after 2^k teleports, so a query of
// k steps is just the set bits of k applied in turn.
#include <bits/stdc++.h>
using namespace std;

const int LOG = 30;                 // 2^30 > 1e9, the largest k

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<vector<int>> up(LOG, vector<int>(n + 1));
    for (int v = 1; v <= n; v++) cin >> up[0][v];
    for (int k = 1; k < LOG; k++)
        for (int v = 1; v <= n; v++) up[k][v] = up[k - 1][up[k - 1][v]];

    while (q--) {
        int x, k;
        cin >> x >> k;
        for (int b = 0; b < LOG; b++)
            if (k >> b & 1) x = up[b][x];
        cout << x << '\n';
    }
}
