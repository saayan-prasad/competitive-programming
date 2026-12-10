// CSES 3223 - Sliding Window Inversions
// Maintain the inversion count as the window slides, with a Fenwick tree of the
// window's compressed values: adding x on the right adds the number of larger
// values already inside; removing x on the left removes the number of smaller
// values still inside.
#include <bits/stdc++.h>
using namespace std;

int m;
vector<int> bit;

void add(int i, int v) {
    for (; i <= m; i += i & -i) bit[i] += v;
}
int prefix(int i) {
    int s = 0;
    for (; i > 0; i -= i & -i) s += bit[i];
    return s;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    vector<int> x(n + 1);
    for (int i = 1; i <= n; i++) cin >> x[i];

    vector<int> vals(x.begin() + 1, x.end());
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    m = vals.size();
    for (int i = 1; i <= n; i++) x[i] = lower_bound(vals.begin(), vals.end(), x[i]) - vals.begin() + 1;

    bit.assign(m + 1, 0);
    long long inversions = 0;
    int inWindow = 0;
    for (int i = 1; i <= n; i++) {
        inversions += inWindow - prefix(x[i]);
        add(x[i], 1);
        inWindow++;
        if (i - k > 0) {
            add(x[i - k], -1);
            inWindow--;
            inversions -= prefix(x[i - k] - 1);
        }
        if (i >= k) cout << inversions << ' ';
    }
    cout << '\n';
}
