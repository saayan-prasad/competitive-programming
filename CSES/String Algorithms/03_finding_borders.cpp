// CSES 1732 - Finding Borders
// Rolling hash: a length is a border when the prefix and suffix of that length
// have equal hashes.
#include <bits/stdc++.h>
using namespace std;

const long long A = 911382323, B = 972663749;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;
    int n = s.size();
    // h[i] = hash of s[0..i-1], pw[i] = A^i
    vector<long long> h(n + 1, 0), pw(n + 1, 1);
    for (int i = 0; i < n; i++) {
        h[i + 1] = (h[i] * A + s[i]) % B;
        pw[i + 1] = pw[i] * A % B;
    }

    for (int len = 1; len < n; len++) {
        long long prefix = h[len];
        long long suffix = ((h[n] - h[n - len] * pw[len]) % B + B) % B;
        if (prefix == suffix) cout << len << ' ';
    }
    cout << '\n';
}
