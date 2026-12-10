// CSES 1687 - Company Queries I
// Binary lifting: up[k][x] is x's 2^k-th boss, so climbing k levels is just the
// set bits of k. Node 0 stands in for "off the top of the tree" and absorbs
// every further climb, which makes the too-high case answer itself.
#include <bits/stdc++.h>
using namespace std;

const int LOG = 18;                       // 2^18 > 2e5

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<vector<int>> up(LOG, vector<int>(n + 1, 0));
    vector<int> depth(n + 1, 0);
    for (int i = 2; i <= n; i++) cin >> up[0][i];
    for (int i = 2; i <= n; i++) depth[i] = depth[up[0][i]] + 1;
    for (int k = 1; k < LOG; k++)
        for (int i = 1; i <= n; i++) up[k][i] = up[k - 1][up[k - 1][i]];

    while (q--) {
        int x, k;
        cin >> x >> k;
        if (depth[x] < k) {
            cout << -1 << '\n';
            continue;
        }
        for (int b = 0; b < LOG; b++)
            if (k >> b & 1) x = up[b][x];
        cout << x << '\n';
    }
}
