// CSES 1729 - Stick Game
// A position is winning if some allowed move leads to a losing position.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    vector<int> moves(k);
    for (auto &m : moves) cin >> m;

    vector<bool> win(n + 1, false);
    for (int i = 1; i <= n; i++) {
        for (int m : moves) {
            if (m <= i && !win[i - m]) {
                win[i] = true;
                break;
            }
        }
        cout << (win[i] ? 'W' : 'L');
    }
    cout << '\n';
}
