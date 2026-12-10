// CSES 1749 - List Removals
// Segment tree of "is this position still present". Descending by the counts
// finds the k-th surviving element and removes it in the same pass.
#include <bits/stdc++.h>
using namespace std;

struct CountTree {
    int size;
    vector<int> t;

    explicit CountTree(int n) {
        size = 1;
        while (size < n) size *= 2;
        t.assign(2 * size, 0);
        for (int i = 0; i < n; i++) t[size + i] = 1;
        for (int i = size - 1; i > 0; i--) t[i] = t[2 * i] + t[2 * i + 1];
    }

    int removeKth(int k) {             // k is 1-based among the present entries
        int x = 1;
        while (x < size) {
            x *= 2;
            if (t[x] < k) k -= t[x], x++;
        }
        t[x] = 0;
        for (int i = x / 2; i > 0; i /= 2) t[i] = t[2 * i] + t[2 * i + 1];
        return x - size;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> x(n);
    for (int &v : x) cin >> v;

    CountTree tree(n);
    for (int i = 0; i < n; i++) {
        int p;
        cin >> p;
        cout << x[tree.removeKth(p)] << ' ';
    }
    cout << '\n';
}
