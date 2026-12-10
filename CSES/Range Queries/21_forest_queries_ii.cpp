// CSES 1739 - Forest Queries II
// 2D Fenwick tree. Toggling a square is a point update of +1 or -1 depending on
// what is there now; a rectangle count is inclusion-exclusion over four
// prefix rectangles.
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1001;

int n, q;
long long fen[MAXN][MAXN];
bool tree_[MAXN][MAXN];

void add(int x, int y, int delta) {
    for (int i = x; i <= n; i += i & -i)
        for (int j = y; j <= n; j += j & -j) fen[i][j] += delta;
}

long long prefix(int x, int y) {
    long long res = 0;
    for (int i = x; i > 0; i -= i & -i)
        for (int j = y; j > 0; j -= j & -j) res += fen[i][j];
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> q;
    for (int i = 1; i <= n; i++) {
        string row;
        cin >> row;
        for (int j = 1; j <= n; j++)
            if (row[j - 1] == '*') {
                tree_[i][j] = true;
                add(i, j, 1);
            }
    }

    while (q--) {
        int type;
        cin >> type;
        if (type == 1) {
            int y, x;
            cin >> y >> x;
            add(y, x, tree_[y][x] ? -1 : 1);
            tree_[y][x] = !tree_[y][x];
        } else {
            int y1, x1, y2, x2;
            cin >> y1 >> x1 >> y2 >> x2;
            cout << prefix(y2, x2) - prefix(y1 - 1, x2) - prefix(y2, x1 - 1)
                    + prefix(y1 - 1, x1 - 1) << '\n';
        }
    }
}
