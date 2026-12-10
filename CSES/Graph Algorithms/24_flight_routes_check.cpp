// CSES 1682 - Flight Routes Check
// Strong connectivity reduces to two reachability sweeps from city 1: forward
// along the flights, and backward along them reversed. A city missed by either
// sweep is exactly the counterexample the problem asks for.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<vector<int>> adj(n + 1), reverseAdj(n + 1);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        reverseAdj[b].push_back(a);
    }

    auto reachable = [&](const vector<vector<int>> &g) {
        vector<bool> seen(n + 1, false);
        vector<int> stk{1};
        seen[1] = true;
        while (!stk.empty()) {
            int x = stk.back();
            stk.pop_back();
            for (int y : g[x])
                if (!seen[y]) {
                    seen[y] = true;
                    stk.push_back(y);
                }
        }
        return seen;
    };

    vector<bool> forward = reachable(adj), backward = reachable(reverseAdj);
    for (int i = 2; i <= n; i++)
        if (!forward[i]) {
            cout << "NO\n1 " << i << '\n';
            return 0;
        }
    for (int i = 2; i <= n; i++)
        if (!backward[i]) {
            cout << "NO\n" << i << " 1\n";
            return 0;
        }

    cout << "YES\n";
}
