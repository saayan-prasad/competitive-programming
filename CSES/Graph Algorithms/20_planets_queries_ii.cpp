// CSES 1160 - Planets Queries II
// O(n + q): peel to find cycles, then one iterative DFS over the reverse
// forest for depth / root / tin / tout.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<int> succ(n + 1), indeg(n + 1, 0);
    for (int v = 1; v <= n; v++) {
        cin >> succ[v];
        indeg[succ[v]]++;
    }

    // ---- 1. peel everything that is not on a cycle ----
    vector<char> onCycle(n + 1, 1);
    vector<int> stk;
    stk.reserve(n);
    for (int v = 1; v <= n; v++)
        if (indeg[v] == 0) stk.push_back(v);
    while (!stk.empty()) {
        int u = stk.back();
        stk.pop_back();
        onCycle[u] = 0;
        if (--indeg[succ[u]] == 0) stk.push_back(succ[u]);
    }

    // ---- 2. label each cycle: id, position, length ----
    vector<int> cyc(n + 1, -1), pos(n + 1, 0), cycLen;
    for (int v = 1; v <= n; v++) {
        if (!onCycle[v] || cyc[v] != -1) continue;
        int id = cycLen.size(), len = 0;
        for (int u = v; cyc[u] == -1; u = succ[u]) {
            cyc[u] = id;
            pos[u] = len++;
        }
        cycLen.push_back(len);
    }

    // ---- 3. reverse edges, tree nodes only (intrusive linked lists) ----
    // Only non-cycle v is ever inserted, so a DFS over these lists can never
    // wander onto the cycle itself.
    vector<int> head(n + 1, 0), nxt(n + 1, 0);
    for (int v = 1; v <= n; v++) {
        if (onCycle[v]) continue;
        nxt[v] = head[succ[v]];
        head[succ[v]] = v;
    }

    // ---- 4. iterative DFS from every cycle node ----
    vector<int> root(n + 1), depth(n + 1), tin(n + 1), tout(n + 1), it(n + 1);
    int timer = 0;
    for (int r = 1; r <= n; r++) {
        if (!onCycle[r]) continue;
        root[r] = r;
        depth[r] = 0;
        tin[r] = timer++;
        it[r] = head[r];
        stk.push_back(r);
        while (!stk.empty()) {
            int u = stk.back();
            if (it[u]) {
                int v = it[u];
                it[u] = nxt[v];
                root[v] = root[u];
                depth[v] = depth[u] + 1;
                tin[v] = timer++;
                it[v] = head[v];
                stk.push_back(v);
            } else {
                tout[u] = timer++;
                stk.pop_back();
            }
        }
    }

    // ---- 5. queries ----
    auto isAncestor = [&](int b, int a) {  // b ancestor-or-equal of a
        return tin[b] <= tin[a] && tout[a] <= tout[b];
    };

    string out;
    for (int i = 0; i < q; i++) {
        int a, b;
        cin >> a >> b;
        long long ans;
        if (onCycle[b]) {
            int r = root[a];
            if (cyc[r] != cyc[b]) {
                ans = -1;
            } else {
                int len = cycLen[cyc[b]];
                ans = depth[a] + (pos[b] - pos[r] + len) % len;
            }
        } else {
            ans = isAncestor(b, a) ? depth[a] - depth[b] : -1;
        }
        out += to_string(ans);
        out += '\n';
    }
    cout << out;
    return 0;
}
