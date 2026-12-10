// CodeChef ZCO20001 - Weird Ordering (ZCO 2020, problem 1)
// The answer is idx with its lowest p bits written in reverse order.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        long long p, idx;
        cin >> p >> idx;
        long long ans = 0;
        for (int i = 0; i < p; i++) ans = ans * 2 + (idx >> i & 1);
        cout << ans << '\n';
    }
}
