// CodeChef INOI2001 - Department Strengths (INOI 2020, problem 1)
// Find the connected components (departments). An even-sized department is
// headed by its smallest member, an odd-sized one by its largest. Strength =
// sum over members of (1 + distance from the head), found with a DFS from each
// head (depth as in the DFS tree). Print the total for even, then odd.
#include <bits/stdc++.h>
using namespace std;

const int N = 100'001;
vector<int> adj[N];
bool visited[N];
long long smallest, largest, size_, strength;

void collect(int x) {
    visited[x] = true;
    smallest = min(smallest, (long long)x);
    largest = max(largest, (long long)x);
    size_++;
    for (int y : adj[x])
        if (!visited[y]) collect(y);
}

void addDepths(int x, long long depth) {
    visited[x] = true;
    strength += depth;
    for (int y : adj[x])
        if (!visited[y]) addDepths(y, depth + 1);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n, m;
        cin >> n >> m;
        for (int i = 1; i <= n; i++) {
            adj[i].clear();
            visited[i] = false;
        }
        for (int i = 0; i < m; i++) {
            int a, b;
            cin >> a >> b;
            adj[a].push_back(b);
            adj[b].push_back(a);
        }

        vector<int> oddHeads, evenHeads;
        for (int i = 1; i <= n; i++) {
            if (visited[i]) continue;
            smallest = N, largest = 0, size_ = 0;
            collect(i);
            if (size_ & 1) oddHeads.push_back(largest);
            else evenHeads.push_back(smallest);
        }

        fill(visited + 1, visited + n + 1, false);
        for (auto *heads : {&evenHeads, &oddHeads}) {
            strength = 0;
            for (int h : *heads)
                if (!visited[h]) addDepths(h, 1);
            cout << strength << ' ';
        }
        cout << '\n';
    }
}
