// CSES 1143 - Hotel Queries
// Segment tree over "largest room count still free". To place a group, descend
// from the root always taking the left child if it can still fit them -- that
// lands on the first suitable hotel without a separate search.
#include <bits/stdc++.h>
using namespace std;

struct MaxTree {
    int size;
    vector<int> t;

    explicit MaxTree(const vector<int> &a) {
        size = 1;
        while (size < (int)a.size()) size *= 2;
        t.assign(2 * size, 0);
        for (int i = 0; i < (int)a.size(); i++) t[size + i] = a[i];
        for (int i = size - 1; i > 0; i--) t[i] = max(t[2 * i], t[2 * i + 1]);
    }

    int firstAtLeast(int need) const {
        if (t[1] < need) return -1;
        int x = 1;
        while (x < size) x = (t[2 * x] >= need ? 2 * x : 2 * x + 1);
        return x - size;
    }

    void reduce(int i, int by) {
        t[i += size] -= by;
        for (i /= 2; i > 0; i /= 2) t[i] = max(t[2 * i], t[2 * i + 1]);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<int> rooms(n);
    for (int &r : rooms) cin >> r;

    MaxTree tree(rooms);
    while (m--) {
        int group;
        cin >> group;
        int i = tree.firstAtLeast(group);
        cout << i + 1 << ' ';          // -1 becomes 0, the "no hotel" answer
        if (i >= 0) tree.reduce(i, group);
    }
    cout << '\n';
}
