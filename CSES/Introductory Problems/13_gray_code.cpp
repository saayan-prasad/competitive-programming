// CSES 2205 - Gray Code
// Reflected construction: the codes for k + 1 bits are the k-bit codes prefixed
// with 0, followed by the same codes in reverse order prefixed with 1.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<string> codes = {"0", "1"};
    for (int bits = 1; bits < n; bits++) {
        int len = codes.size();
        for (int i = len - 1; i >= 0; i--) codes.push_back("1" + codes[i]);
        for (int i = 0; i < len; i++) codes[i] = "0" + codes[i];
    }
    for (auto &c : codes) cout << c << '\n';
}
