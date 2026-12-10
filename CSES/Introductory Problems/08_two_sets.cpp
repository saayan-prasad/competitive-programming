// CSES 1092 - Two Sets
// Possible exactly when n(n+1)/2 is even, i.e. n % 4 is 0 or 3. Number i takes
// the current side of i/2, which then flips; this splits 1..n evenly.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    if (n % 4 != 0 && (n + 1) % 4 != 0) {
        cout << "NO\n";
        return 0;
    }
    cout << "YES\n";

    vector<int> side(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        int j = i / 2;
        side[i] = side[j];
        side[j] ^= 1;
    }
    vector<int> sets[2];
    for (int i = 1; i <= n; i++) sets[side[i]].push_back(i);
    for (auto &s : sets) {
        cout << s.size() << '\n';
        for (int x : s) cout << x << ' ';
        cout << '\n';
    }
}
