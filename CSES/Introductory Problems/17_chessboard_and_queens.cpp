// CSES 1624 - Chessboard and Queens
// Backtracking one queen per row, with used columns and both diagonals marked.
#include <bits/stdc++.h>
using namespace std;

const int N = 8;
bool freeCell[N][N], colUsed[N], diag1[2 * N], diag2[2 * N];
int ways = 0;

void place(int r) {
    if (r == N) {
        ways++;
        return;
    }
    for (int c = 0; c < N; c++) {
        if (!freeCell[r][c] || colUsed[c] || diag1[r + c] || diag2[r - c + N]) continue;
        colUsed[c] = diag1[r + c] = diag2[r - c + N] = true;
        place(r + 1);
        colUsed[c] = diag1[r + c] = diag2[r - c + N] = false;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) {
            char c;
            cin >> c;
            freeCell[i][j] = (c == '.');
        }
    place(0);
    cout << ways << '\n';
}
