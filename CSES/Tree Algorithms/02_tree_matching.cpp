// CSES 1130 - Tree Matching
// Tree DP with two states per node: unmatched[x] is the best matching in its
// subtree leaving x free, matched[x] pairs x with one child. Pairing with child
// y costs the difference between y's best and y's unmatched value, so the best
// choice is the child where that difference is smallest.
#include <bits/stdc++.h>
using namespace std;

int n;
vector<vector<int>> adj;
vector<long long> unmatched, matched;

long long best(int x) { return max(unmatched[x], matched[x]); }

void dfs(int x, int p) {
    unmatched[x] = 0;
    long long bestGain = LLONG_MIN;
    for (int y : adj[x]) {
        if (y == p) continue;
        dfs(y, x);
        unmatched[x] += best(y);
        bestGain = max(bestGain, unmatched[y] - best(y));
    }
    matched[x] = (bestGain == LLONG_MIN ? LLONG_MIN      // a leaf cannot be matched down
                                        : unmatched[x] + bestGain + 1);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;
    adj.assign(n + 1, {});
    unmatched.assign(n + 1, 0);
    matched.assign(n + 1, 0);
    for (int i = 1; i < n; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    dfs(1, 0);
    cout << best(1) << '\n';
}
