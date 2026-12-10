// CSES 1091 - Concert Tickets
// Keep prices in a multiset. Each customer takes the most expensive ticket not
// above their maximum (predecessor of upper_bound).
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    multiset<int> prices;
    for (int i = 0; i < n; i++) {
        int h;
        cin >> h;
        prices.insert(h);
    }
    while (m--) {
        int t;
        cin >> t;
        auto it = prices.upper_bound(t);
        if (it == prices.begin()) {
            cout << -1 << '\n';
            continue;
        }
        --it;
        cout << *it << '\n';
        prices.erase(it);
    }
}
