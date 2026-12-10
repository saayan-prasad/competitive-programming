// CSES 1646 - Static Range Sum Queries
// Nothing ever updates, so prefix sums answer each query in O(1):
// sum(a..b) = pre[b] - pre[a-1].
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<long long> pre(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        long long v;
        cin >> v;
        pre[i] = pre[i - 1] + v;
    }

    while (q--) {
        int a, b;
        cin >> a >> b;
        cout << pre[b] - pre[a - 1] << '\n';
    }
}
