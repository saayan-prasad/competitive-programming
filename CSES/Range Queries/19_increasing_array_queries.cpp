// CSES 2416 - Increasing Array Queries
// A merge-sort tree where each node stores its values already made
// non-decreasing, their prefix sums, the cost of doing so (cost), and the
// resulting maximum (maxVal). Answering a query walks the covering nodes left
// to right carrying the running maximum: within a node, every stored value
// below that maximum must be raised to it, and a binary search plus one prefix
// sum gives that bill in O(log n).
#include <bits/stdc++.h>
using namespace std;

struct MergeTree {
    int size;
    vector<vector<long long>> vals, prefix;   // both carry a leading 0 sentinel
    vector<long long> cost, maxVal;

    MergeTree(int n, const vector<long long> &a) {
        size = 1;
        while (size < n) size *= 2;
        vals.assign(2 * size, {0});
        prefix.assign(2 * size, {0});
        cost.assign(2 * size, 0);
        maxVal.assign(2 * size, 0);

        for (int i = 0; i < n; i++) {
            vals[size + i].push_back(a[i]);
            prefix[size + i].push_back(a[i]);
            maxVal[size + i] = a[i];
        }

        for (int i = size - 1; i > 0; i--) {
            int l = 2 * i, r = 2 * i + 1;

            for (size_t j = 1; j < vals[l].size(); j++) {
                long long v = vals[l][j];
                vals[i].push_back(v);
                prefix[i].push_back(v + prefix[i].back());
            }
            cost[i] = cost[l];

            for (size_t j = 1; j < vals[r].size(); j++) {
                long long raise = max(0LL, vals[i].back() - vals[r][j]);
                long long v = vals[r][j] + raise;
                vals[i].push_back(v);
                prefix[i].push_back(v + prefix[i].back());
                cost[i] += raise;
            }
            cost[i] += cost[r];
            maxVal[i] = vals[i].back();
        }
    }

    long long query(int l, int r) const {
        vector<int> leftNodes, rightNodes;
        for (l += size, r += size; l <= r; l /= 2, r /= 2) {
            if (l % 2 == 1) leftNodes.push_back(l++);
            if (r % 2 == 0) rightNodes.push_back(r--);
        }
        for (auto it = rightNodes.rbegin(); it != rightNodes.rend(); ++it)
            leftNodes.push_back(*it);

        long long running = 0, total = 0;
        for (int x : leftNodes) {
            total += cost[x];
            // how many stored values sit below the running maximum
            int below = lower_bound(vals[x].begin() + 1, vals[x].end(), running)
                        - vals[x].begin() - 1;
            total += running * below - prefix[x][below];
            running = max(running, maxVal[x]);
        }
        return total;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<long long> a(n);
    for (long long &v : a) cin >> v;

    MergeTree tree(n, a);
    while (q--) {
        int l, r;
        cin >> l >> r;
        cout << tree.query(l - 1, r - 1) << '\n';
    }
}
