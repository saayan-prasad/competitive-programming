// CodeChef ROADTRIP - Road Trips and Museums (INOI 2018, problem 1)
// Union-find gives the total museums in each connected component. Lavanya
// (odd trips) picks the largest remaining component and Nikhil (even trips) the
// smallest, so sort the totals and take alternately from the two ends.
#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> parent, size;
    vector<long long> museums;
    DSU(int n) : parent(n), size(n, 1), museums(n, 0) { iota(parent.begin(), parent.end(), 0); }
    int find(int a) { return a == parent[a] ? a : parent[a] = find(parent[a]); }
    void unite(int a, int b) {
        a = find(a), b = find(b);
        if (a == b) return;
        if (size[a] < size[b]) swap(a, b);
        parent[b] = a;
        size[a] += size[b];
        museums[a] += museums[b];
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n, m, k;
        cin >> n >> m >> k;
        vector<pair<int, int>> roads(m);
        for (auto &[u, v] : roads) cin >> u >> v;
        DSU dsu(n + 1);
        for (int i = 1; i <= n; i++) cin >> dsu.museums[i];
        for (auto [u, v] : roads) dsu.unite(u, v);

        vector<long long> totals;
        for (int i = 1; i <= n; i++)
            if (dsu.find(i) == i) totals.push_back(dsu.museums[i]);
        if ((int)totals.size() < k) {
            cout << -1 << '\n';
            continue;
        }
        sort(totals.begin(), totals.end());
        int hi = totals.size() - 1, lo = 0;
        long long visited = 0;
        for (int trip = 0; trip < k; trip++) visited += (trip % 2 == 0) ? totals[hi--] : totals[lo++];
        cout << visited << '\n';
    }
}
