// CSES 1751 - Planets Cycles
// Every component of a functional graph is one cycle with trees hanging off it.
// From any planet you walk down your tree to the cycle and then all the way
// around it, so the answer is your depth plus that cycle's length.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> succ(n + 1), indegree(n + 1, 0);
    for (int v = 1; v <= n; v++) {
        cin >> succ[v];
        indegree[succ[v]]++;
    }

    // Peel away everything that is not on a cycle.
    vector<char> onCycle(n + 1, 1);
    vector<int> stk;
    for (int v = 1; v <= n; v++)
        if (indegree[v] == 0) stk.push_back(v);
    while (!stk.empty()) {
        int u = stk.back();
        stk.pop_back();
        onCycle[u] = 0;
        if (--indegree[succ[u]] == 0) stk.push_back(succ[u]);
    }

    // Every planet on a cycle answers with that cycle's length.
    vector<int> ans(n + 1, 0);
    for (int v = 1; v <= n; v++) {
        if (!onCycle[v] || ans[v]) continue;
        vector<int> cycle;
        for (int u = v;; u = succ[u]) {
            cycle.push_back(u);
            if (succ[u] == v) break;
        }
        for (int u : cycle) ans[u] = cycle.size();
    }

    // Reverse edges of the trees only, then sweep outward from the cycles.
    vector<int> head(n + 1, 0), nxt(n + 1, 0);
    for (int v = 1; v <= n; v++) {
        if (onCycle[v]) continue;
        nxt[v] = head[succ[v]];
        head[succ[v]] = v;
    }

    vector<int> order;
    for (int v = 1; v <= n; v++)
        if (onCycle[v]) order.push_back(v);
    for (size_t i = 0; i < order.size(); i++) {
        int u = order[i];
        for (int c = head[u]; c; c = nxt[c]) {
            ans[c] = ans[u] + 1;
            order.push_back(c);
        }
    }

    for (int v = 1; v <= n; v++) cout << ans[v] << ' ';
    cout << '\n';
}
