// CSES 1070 - Permutations
// n = 2, 3 are impossible and n = 4 is a special case. Otherwise interleave the
// low half 1, 2, ... with the high half, so neighbours always differ by >= 2.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    if (n == 1) {
        cout << 1 << '\n';
    } else if (n < 4) {
        cout << "NO SOLUTION\n";
    } else if (n == 4) {
        cout << "2 4 1 3\n";
    } else {
        int low = 1, high = n + 1 - n / 2;
        for (int i = 0; i < n; i++)
            cout << (i & 1 ? high++ : low++) << ' ';
        cout << '\n';
    }
}
