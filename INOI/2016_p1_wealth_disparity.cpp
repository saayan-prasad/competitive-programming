// CodeChef INOI1601 - Wealth Disparity (INOI 2016, problem 1)
// DFS from the root returning the minimum wealth in each subtree; the answer is
// the largest a[x] - (minimum in x's subtree).
#include <bits/stdc++.h>
using namespace std;

vector<long long> a;
vector<vector<int>> children;
long long best = -1;

long long subtreeMin(int x) {
    long long mn = a[x];
    for (int y : children[x]) mn = min(mn, subtreeMin(y));
    best = max(best, a[x] - mn);
    return mn;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    if (n == 1) {
        cout << 0 << '\n';
        return 0;
    }
    a.resize(n);
    for (auto &x : a) cin >> x;

    children.assign(n, {});
    int root = -1;
    for (int i = 0; i < n; i++) {
        int p;
        cin >> p;
        if (p == -1) root = i;
        else children[p - 1].push_back(i);
    }
    subtreeMin(root);
    cout << best << '\n';
}
