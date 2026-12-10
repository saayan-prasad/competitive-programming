// CSES 1077 - Sliding Window Cost
// The cost of a window is the total distance to its median. Two Fenwick trees
// over compressed values hold the count and the sum of the window's elements,
// giving the count/sum below the median, so the cost is
// (med * below - sumBelow) + (sumAbove - med * above).
#include <bits/stdc++.h>
using namespace std;

int m;  // number of distinct values
vector<long long> cnt, sum;

void add(int i, int c, long long v) {
    for (; i <= m; i += i & -i) {
        cnt[i] += c;
        sum[i] += v;
    }
}
long long prefix(const vector<long long> &t, int i) {
    long long s = 0;
    for (; i > 0; i -= i & -i) s += t[i];
    return s;
}
// Smallest rank whose prefix count reaches k.
int kth(int k) {
    int pos = 0;
    long long seen = 0;
    for (int step = 1 << 20; step > 0; step >>= 1) {
        if (pos + step <= m && seen + cnt[pos + step] < k) {
            pos += step;
            seen += cnt[pos];
        }
    }
    return pos + 1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    vector<long long> a(n);
    for (auto &x : a) cin >> x;

    vector<long long> vals = a;
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    m = vals.size();
    vector<int> rank(n);
    for (int i = 0; i < n; i++) rank[i] = lower_bound(vals.begin(), vals.end(), a[i]) - vals.begin() + 1;

    cnt.assign(m + 1, 0);
    sum.assign(m + 1, 0);
    long long total = 0;
    for (int i = 0; i < n; i++) {
        add(rank[i], 1, a[i]);
        total += a[i];
        if (i >= k) {
            add(rank[i - k], -1, -a[i - k]);
            total -= a[i - k];
        }
        if (i + 1 >= k) {
            int med = kth((k + 1) / 2);
            long long medVal = vals[med - 1];
            long long below = prefix(cnt, med), sumBelow = prefix(sum, med);
            long long cost = (medVal * below - sumBelow) + (total - sumBelow - (k - below) * medVal);
            cout << cost << ' ';
        }
    }
    cout << '\n';
}
