// CSES 2163 - Josephus Problem II
// Same as Josephus I but skipping k children each time: the next removal is k
// places further round the circle of those remaining. A Fenwick tree with
// binary descent finds the child of a given rank in O(log n).
#include <bits/stdc++.h>
using namespace std;

int n;
vector<int> bit;

void add(int i, int v) {
    for (; i <= n; i += i & -i) bit[i] += v;
}

// Smallest index whose prefix count reaches k.
int kth(int k) {
    int pos = 0, sum = 0;
    for (int step = 1 << 20; step > 0; step >>= 1) {
        if (pos + step <= n && sum + bit[pos + step] < k) {
            pos += step;
            sum += bit[pos];
        }
    }
    return pos + 1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long k;
    cin >> n >> k;
    bit.assign(n + 1, 0);
    for (int i = 1; i <= n; i++) add(i, 1);

    long long cur = k;  // 0-based rank of the next child to remove
    for (int remaining = n; remaining > 0; remaining--) {
        cur %= remaining;
        int child = kth(cur + 1);
        add(child, -1);
        cout << child << ' ';
        cur += k;
    }
    cout << '\n';
}
