// CSES 1650 - Range Xor Queries
// Xor is its own inverse, so prefix xors work exactly like prefix sums:
// xor(a..b) = pre[b] ^ pre[a-1].
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<int> pre(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        int v;
        cin >> v;
        pre[i] = pre[i - 1] ^ v;
    }

    while (q--) {
        int a, b;
        cin >> a >> b;
        cout << (pre[a - 1] ^ pre[b]) << '\n';
    }
}
