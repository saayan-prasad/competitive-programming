// CSES 1683 - Planets and Kingdoms
// Kosaraju: one DFS ordering vertices by finish time, then a DFS over the
// reversed graph taking them in reverse finish order. Each tree of that second
// pass is one strongly connected component.
#include <bits/stdc++.h>
using namespace std;

int n, m;
vector<vector<int>> adj, reverseAdj;
vector<bool> seen;
vector<int> order, component;
int kingdoms = 0;

void orderPass(int x) {
    seen[x] = true;
    for (int y : adj[x])
        if (!seen[y]) orderPass(y);
    order.push_back(x);
}

void assignPass(int x) {
    seen[x] = true;
    component[x] = kingdoms;
    for (int y : reverseAdj[x])
        if (!seen[y]) assignPass(y);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;
    adj.assign(n + 1, {});
    reverseAdj.assign(n + 1, {});
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        reverseAdj[b].push_back(a);
    }

    seen.assign(n + 1, false);
    for (int i = 1; i <= n; i++)
        if (!seen[i]) orderPass(i);

    seen.assign(n + 1, false);
    component.assign(n + 1, 0);
    for (auto it = order.rbegin(); it != order.rend(); ++it)
        if (!seen[*it]) {
            kingdoms++;
            assignPass(*it);
        }

    cout << kingdoms << '\n';
    for (int i = 1; i <= n; i++) cout << component[i] << ' ';
    cout << '\n';
}
