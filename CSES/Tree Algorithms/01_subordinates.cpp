// CSES 1674 - Subordinates
// One DFS accumulating subtree sizes; a node's subordinate count is its subtree
// size minus itself.
#include <bits/stdc++.h>
using namespace std;

int n;
vector<vector<int>> children;
vector<int> subtree;

void dfs(int x) {
    subtree[x] = 1;
    for (int y : children[x]) {
        dfs(y);
        subtree[x] += subtree[y];
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;
    children.assign(n + 1, {});
    subtree.assign(n + 1, 0);
    for (int i = 2; i <= n; i++) {
        int boss;
        cin >> boss;
        children[boss].push_back(i);
    }

    dfs(1);
    for (int i = 1; i <= n; i++) cout << subtree[i] - 1 << ' ';
    cout << '\n';
}
