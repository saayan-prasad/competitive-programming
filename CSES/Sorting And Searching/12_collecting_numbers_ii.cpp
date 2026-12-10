// CSES 2217 - Collecting Numbers II
// rounds = 1 + #{v : pos[v] < pos[v-1]}. A swap only affects the pairs around the
// two swapped values, so remove their contributions, swap, and add them back.
// Sentinels pos[0] = 0 and pos[n+1] = n+1 keep the edges uniform; the `!= x`
// checks stop a pair shared by x and y from being counted twice.
#include <bits/stdc++.h>
using namespace std;

int n;
vector<int> pos, a;

// Breaks contributed by value x with its neighbours x - 1 and x + 1.
int around(int x) { return (pos[x] < pos[x - 1]) + (pos[x] > pos[x + 1]); }
// Same for y, skipping a neighbour that is x (already counted by around(x)).
int aroundExcept(int y, int x) {
    return (y - 1 != x && pos[y] < pos[y - 1]) + (y + 1 != x && pos[y] > pos[y + 1]);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q;
    cin >> n >> q;
    pos.assign(n + 2, 0);
    a.assign(n + 2, 0);
    pos[0] = 0;
    pos[n + 1] = n + 1;
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        pos[a[i]] = i;
    }

    int rounds = 1;
    for (int v = 1; v <= n; v++) rounds += pos[v] < pos[v - 1];

    while (q--) {
        int u, v;
        cin >> u >> v;
        int x = a[u], y = a[v];
        rounds -= around(x) + aroundExcept(y, x);
        swap(pos[x], pos[y]);
        swap(a[u], a[v]);
        x = a[u], y = a[v];
        rounds += around(x) + aroundExcept(y, x);
        cout << rounds << '\n';
    }
}
