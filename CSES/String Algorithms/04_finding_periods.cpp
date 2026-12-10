// CSES 1733 - Finding Periods
// len is a period when every block s[i..i+len-1] (the last may be cut short)
// matches the prefix of the same length. Checking all len costs n/1 + n/2 + ...
// = O(n log n) hash comparisons.
#include <bits/stdc++.h>
using namespace std;

const long long A = 911382323, B = 972663749;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;
    int n = s.size();
    s = " " + s;
    vector<long long> h(n + 1, 0), pw(n + 1, 1);
    for (int i = 1; i <= n; i++) {
        h[i] = (h[i - 1] * A + s[i]) % B;
        pw[i] = pw[i - 1] * A % B;
    }
    auto hash = [&](int l, int r) {  // 1-based, inclusive
        return ((h[r] - h[l - 1] * pw[r - l + 1]) % B + B) % B;
    };

    for (int len = 1; len <= n; len++) {
        bool periodic = true;
        for (int i = 1; i <= n && periodic; i += len) {
            int r = min(n, i + len - 1);
            if (hash(i, r) != hash(1, r - i + 1)) periodic = false;
        }
        if (periodic) cout << len << ' ';
    }
    cout << '\n';
}
