// CSES 1073 - Towers
// Keep the top cube of each tower in a multiset. Each cube goes on the tower with
// the smallest top strictly larger than it, or starts a new tower.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    multiset<int> tops;
    while (n--) {
        int k;
        cin >> k;
        auto it = tops.upper_bound(k);
        if (it != tops.end()) tops.erase(it);
        tops.insert(k);
    }
    cout << tops.size() << '\n';
}
