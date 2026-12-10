// CSES 3304 - Visible Buildings Queries
// Answered offline, sweeping right to left. The stack holds exactly the
// buildings visible from the current position, strictly increasing in height
// as you look further right -- so their indices, read back-to-front, are
// increasing, and a binary search counts how many fall within [a, b].
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<int> h(n + 1);
    for (int i = 1; i <= n; i++) cin >> h[i];

    vector<vector<pair<int, int>>> queriesAt(n + 1);   // (right end, query id)
    for (int i = 0; i < q; i++) {
        int a, b;
        cin >> a >> b;
        queriesAt[a].push_back({b, i});
    }

    vector<int> ans(q);
    vector<int> visible;                               // indices, decreasing
    for (int i = n; i >= 1; i--) {
        while (!visible.empty() && h[i] >= h[visible.back()]) visible.pop_back();
        visible.push_back(i);
        for (auto [b, id] : queriesAt[i])
            ans[id] = upper_bound(visible.rbegin(), visible.rend(), b) - visible.rbegin();
    }

    for (int v : ans) cout << v << '\n';
}
