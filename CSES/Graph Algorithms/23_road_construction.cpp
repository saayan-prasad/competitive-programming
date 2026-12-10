// CSES 1676 - Road Construction
// Union-find, reporting after every road. A successful union drops the
// component count by one, and the largest component only ever grows.
#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> parent, size;

    explicit DSU(int n) : parent(n), size(n, 1) {
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int a) { return a == parent[a] ? a : parent[a] = find(parent[a]); }

    int unite(int a, int b) {           // returns the merged size, or 0 if already joined
        a = find(a), b = find(b);
        if (a == b) return 0;
        if (size[a] < size[b]) swap(a, b);
        parent[b] = a;
        size[a] += size[b];
        return size[a];
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    DSU dsu(n + 1);

    int components = n, largest = 1;
    while (m--) {
        int a, b;
        cin >> a >> b;
        if (int merged = dsu.unite(a, b)) {
            components--;
            largest = max(largest, merged);
        }
        cout << components << ' ' << largest << '\n';
    }
}
