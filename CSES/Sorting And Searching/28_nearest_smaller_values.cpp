// CSES 1645 - Nearest Smaller Values
// Monotonic stack of indices with strictly increasing values; index 0 holds a
// sentinel value 0 that is smaller than everything.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> x(n + 1, 0);
    for (int i = 1; i <= n; i++) cin >> x[i];

    vector<int> st = {0};
    for (int i = 1; i <= n; i++) {
        while (x[st.back()] >= x[i]) st.pop_back();
        cout << st.back() << ' ';
        st.push_back(i);
    }
    cout << '\n';
}
