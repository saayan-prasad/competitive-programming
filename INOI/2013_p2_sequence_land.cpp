// CodeChef INOI1302 - Sequence Land (INOI 2013, problem 2)
// Two people are related when their sorted ID lists share at least k values.
// Build that graph over all pairs and count everyone reachable from person 0.
#include <bits/stdc++.h>
using namespace std;

int n, k;
vector<vector<int>> ids, adj;
vector<bool> visited;

bool related(int l, int r) {
    int common = 0;
    size_t i = 0, j = 0;
    while (i < ids[l].size() && j < ids[r].size()) {
        if (ids[l][i] < ids[r][j]) i++;
        else if (ids[l][i] > ids[r][j]) j++;
        else common++, j++;
    }
    return common >= k;
}

int countReachable(int x) {
    visited[x] = true;
    int count = 1;
    for (int y : adj[x])
        if (!visited[y]) count += countReachable(y);
    return count;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> k;
    ids.resize(n);
    for (auto &list : ids) {
        int p;
        cin >> p;
        list.resize(p);
        for (auto &x : list) cin >> x;
        sort(list.begin(), list.end());
    }

    adj.assign(n, {});
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            if (related(i, j)) {
                adj[i].push_back(j);
                adj[j].push_back(i);
            }

    visited.assign(n, false);
    cout << countReachable(0) << '\n';
}
