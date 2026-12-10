// CSES 2162 - Josephus Problem I
// A Fenwick tree marks who is still in the circle. Each step skips one child,
// so the next removal is the (cur + 1)-th remaining child, found by a binary
// descent on the tree.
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

    cin >> n;
    bit.assign(n + 1, 0);
    for (int i = 1; i <= n; i++) add(i, 1);

    int cur = 1;  // 0-based rank of the next child to remove
    for (int remaining = n; remaining > 0; remaining--) {
        cur %= remaining;
        int child = kth(cur + 1);
        add(child, -1);
        cout << child << ' ';
        cur += 1;
    }
    cout << '\n';
}
