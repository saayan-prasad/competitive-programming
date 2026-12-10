// CSES 1647 - Static Range Minimum Queries
// Sparse table: table[k][i] is the minimum of the 2^k entries starting at i.
// Min is idempotent, so a query is covered by two possibly overlapping blocks.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<int> a(n);
    for (int &v : a) cin >> v;

    int levels = __lg(n) + 1;
    vector<vector<int>> table(levels, vector<int>(n));
    table[0] = a;
    for (int k = 1; k < levels; k++)
        for (int i = 0; i + (1 << k) <= n; i++)
            table[k][i] = min(table[k - 1][i], table[k - 1][i + (1 << (k - 1))]);

    while (q--) {
        int l, r;
        cin >> l >> r;
        l--, r--;
        int k = __lg(r - l + 1);
        cout << min(table[k][l], table[k][r - (1 << k) + 1]) << '\n';
    }
}
