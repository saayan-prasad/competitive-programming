// CSES 1133 - Tree Distances II
// Rerooting. down[x] sums the distances to x's own subtree. Moving the root
// from x to a child y pulls the cnt[y] nodes below y one step closer and pushes
// the other n - cnt[y] one step further, so the answer shifts by n - 2*cnt[y].
#include <bits/stdc++.h>
using namespace std;

int n;
vector<vector<int>> adj;
vector<long long> down, ans;
vector<int> cnt;

void dfsDown(int x, int p) {
    cnt[x] = 1;
    down[x] = 0;
    for (int y : adj[x]) {
        if (y == p) continue;
        dfsDown(y, x);
        cnt[x] += cnt[y];
        down[x] += down[y] + cnt[y];
    }
}

void dfsUp(int x, int p) {
    for (int y : adj[x]) {
        if (y == p) continue;
        ans[y] = ans[x] + n - 2LL * cnt[y];
        dfsUp(y, x);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;
    adj.assign(n + 1, {});
    down.assign(n + 1, 0);
    ans.assign(n + 1, 0);
    cnt.assign(n + 1, 0);
    for (int i = 1; i < n; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    dfsDown(1, 0);
    ans[1] = down[1];
    dfsUp(1, 0);

    for (int i = 1; i <= n; i++) cout << ans[i] << ' ';
    cout << '\n';
}
