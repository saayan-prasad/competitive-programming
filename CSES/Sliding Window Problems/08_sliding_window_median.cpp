// CSES 1076 - Sliding Window Median
// Compress values, keep a Fenwick tree of counts for the current window, and find
// the ((k+1)/2)-th smallest by binary descent on the tree.
#include <bits/stdc++.h>
using namespace std;

int m;  // number of distinct values
vector<int> bit;

void add(int i, int v) {
    for (; i <= m; i += i & -i) bit[i] += v;
}

// Smallest rank whose prefix count reaches k.
int kth(int k) {
    int pos = 0, sum = 0;
    for (int step = 1 << 20; step > 0; step >>= 1) {
        if (pos + step <= m && sum + bit[pos + step] < k) {
            pos += step;
            sum += bit[pos];
        }
    }
    return pos + 1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (auto &x : a) cin >> x;

    vector<int> sorted = a;
    sort(sorted.begin(), sorted.end());
    sorted.erase(unique(sorted.begin(), sorted.end()), sorted.end());
    m = sorted.size();
    for (auto &x : a) x = lower_bound(sorted.begin(), sorted.end(), x) - sorted.begin() + 1;

    bit.assign(m + 1, 0);
    for (int i = 0; i < n; i++) {
        add(a[i], 1);
        if (i >= k) add(a[i - k], -1);
        if (i + 1 >= k) cout << sorted[kth((k + 1) / 2) - 1] << ' ';
    }
    cout << '\n';
}
