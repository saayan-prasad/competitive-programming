// CSES 1649 - Dynamic Range Minimum Queries
// Min has no inverse, so a Fenwick will not do. An iterative segment tree with
// the leaves laid out at [size, size + n) keeps both operations to a few lines.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    int size = 1;
    while (size < n) size *= 2;
    vector<int> tree(2 * size, INT_MAX);
    for (int i = 0; i < n; i++) cin >> tree[size + i];
    for (int i = size - 1; i > 0; i--) tree[i] = min(tree[2 * i], tree[2 * i + 1]);

    while (q--) {
        int type;
        cin >> type;
        if (type == 1) {
            int k, u;
            cin >> k >> u;
            int i = size + k - 1;
            tree[i] = u;
            for (i /= 2; i > 0; i /= 2) tree[i] = min(tree[2 * i], tree[2 * i + 1]);
        } else {
            int a, b;
            cin >> a >> b;
            int res = INT_MAX;
            for (int l = size + a - 1, r = size + b - 1; l <= r; l /= 2, r /= 2) {
                if (l % 2 == 1) res = min(res, tree[l++]);
                if (r % 2 == 0) res = min(res, tree[r--]);
            }
            cout << res << '\n';
        }
    }
}
