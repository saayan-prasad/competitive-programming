// CSES 1737 - Range Queries and Copies
// Persistent segment tree. An update rebuilds only the O(log n) nodes on one
// root-to-leaf path and shares everything else, so "copy the array" is just
// keeping another root pointer -- O(1) per copy.
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 200'000;
const int MAXNODES = 40 * MAXN;

struct Node {
    int left, right;
    long long val;
};

int n;
Node pool[MAXNODES];
int used = 2;                       // node 0 is the shared empty node

void update(int &x, int i, long long delta, int lo = 0, int hi = -1) {
    if (hi < 0) hi = n - 1;
    pool[used] = pool[x];
    pool[used].val += delta;
    x = used++;
    if (lo == hi) return;
    int mid = (lo + hi) / 2;
    if (i <= mid) update(pool[x].left, i, delta, lo, mid);
    else update(pool[x].right, i, delta, mid + 1, hi);
}

long long query(int x, int l, int r, int lo = 0, int hi = -1) {
    if (hi < 0) hi = n - 1;
    if (r < lo || hi < l) return 0;
    if (l <= lo && hi <= r) return pool[x].val;
    int mid = (lo + hi) / 2;
    return query(pool[x].left, l, r, lo, mid) + query(pool[x].right, l, r, mid + 1, hi);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q;
    cin >> n >> q;

    vector<int> roots{1};
    for (int i = 0; i < n; i++) {
        long long v;
        cin >> v;
        update(roots[0], i, v);
    }

    while (q--) {
        int type;
        cin >> type;
        if (type == 1) {
            int k, a;
            long long x;
            cin >> k >> a >> x;
            k--, a--;
            update(roots[k], a, x - query(roots[k], a, a));
        } else if (type == 2) {
            int k, a, b;
            cin >> k >> a >> b;
            k--, a--, b--;
            cout << query(roots[k], a, b) << '\n';
        } else {
            int k;
            cin >> k;
            roots.push_back(roots[k - 1]);
        }
    }
}
