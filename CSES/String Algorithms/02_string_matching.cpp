// CSES 1753 - String Matching
// Rolling hash: compare the hash of every length-m window of s with the hash of t.
#include <bits/stdc++.h>
using namespace std;

const long long A = 911382323, B = 972663749;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s, t;
    cin >> s >> t;
    int n = s.size(), m = t.size();
    if (m > n) {
        cout << 0 << '\n';
        return 0;
    }

    long long target = 0;
    for (char c : t) target = (target * A + c) % B;

    // h[i] = hash of s[0..i-1], pw[i] = A^i
    vector<long long> h(n + 1, 0), pw(n + 1, 1);
    for (int i = 0; i < n; i++) {
        h[i + 1] = (h[i] * A + s[i]) % B;
        pw[i + 1] = pw[i] * A % B;
    }

    int matches = 0;
    for (int i = m; i <= n; i++) {
        long long window = ((h[i] - h[i - m] * pw[m]) % B + B) % B;
        if (window == target) matches++;
    }
    cout << matches << '\n';
}
