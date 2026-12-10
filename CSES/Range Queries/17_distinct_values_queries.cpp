// CSES 1734 - Distinct Values Queries
// Mo's algorithm: sort the queries by left block, alternating the direction of
// the right endpoint per block so it sweeps back and forth instead of resetting.
// The window then moves O((n + q) sqrt n) times overall, each step adjusting one
// count and the running distinct total.
#include <bits/stdc++.h>
using namespace std;

const int BLOCK = 450;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<int> x(n);
    for (int &v : x) cin >> v;

    // Compress values so they can index a plain counting array.
    vector<int> vals(x);
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    for (int &v : x) v = lower_bound(vals.begin(), vals.end(), v) - vals.begin();

    vector<int> ql(q), qr(q), order(q);
    for (int i = 0; i < q; i++) {
        cin >> ql[i] >> qr[i];
        ql[i]--, qr[i]--;
        order[i] = i;
    }
    sort(order.begin(), order.end(), [&](int i, int j) {
        int bi = ql[i] / BLOCK, bj = ql[j] / BLOCK;
        if (bi != bj) return bi < bj;
        return (bi & 1) ? qr[i] > qr[j] : qr[i] < qr[j];
    });

    vector<int> ans(q), count(vals.size(), 0);
    int distinct = 0, curL = 0, curR = -1;
    for (int id : order) {
        int l = ql[id], r = qr[id];
        while (curR < r) if (++count[x[++curR]] == 1) distinct++;
        while (curR > r) if (--count[x[curR--]] == 0) distinct--;
        while (curL < l) if (--count[x[curL++]] == 0) distinct--;
        while (curL > l) if (++count[x[--curL]] == 1) distinct++;
        ans[id] = distinct;
    }

    for (int v : ans) cout << v << '\n';
}
