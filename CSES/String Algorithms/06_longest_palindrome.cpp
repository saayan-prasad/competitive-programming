// CSES 1111 - Longest Palindrome
// Forward and backward rolling hashes test a substring for being a palindrome
// in O(1). Palindromes of odd length (2r - 1) and even length (2r) are each
// monotone in r, so binary search the largest r for each parity.
#include <bits/stdc++.h>
using namespace std;

const long long A = 911382323, B = 972663749;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string t;
    cin >> t;
    int n = t.size();
    t = " " + t + " ";
    // h = forward prefix hashes, g = backward suffix hashes (1-based)
    vector<long long> h(n + 2, 0), g(n + 2, 0), pw(n + 2, 1);
    for (int i = 1; i <= n; i++) {
        h[i] = (h[i - 1] * A + t[i]) % B;
        g[n + 1 - i] = (g[n + 2 - i] * A + t[n + 1 - i]) % B;
        pw[i] = pw[i - 1] * A % B;
    }
    auto fwd = [&](int s, int e) { return ((h[e] - h[s - 1] * pw[e - s + 1]) % B + B) % B; };
    auto bwd = [&](int s, int e) { return ((g[s] - g[e + 1] * pw[e - s + 1]) % B + B) % B; };

    string best = t.substr(1, 1);
    // Look for any palindrome of length len; record it if it beats the best.
    auto exists = [&](int len) {
        for (int s = 1, e = len; e <= n; s++, e++) {
            if (fwd(s, e) == bwd(s, e)) {
                if (len > (int)best.size()) best = t.substr(s, len);
                return true;
            }
        }
        return false;
    };

    for (int parity : {1, 0}) {  // length 2r - parity
        int lo = 1, hi = (n + 2 + parity) / 2;
        while (lo + 1 < hi) {
            int mid = (lo + hi) / 2;
            (exists(2 * mid - parity) ? lo : hi) = mid;
        }
        exists(2 * lo - parity);
    }
    cout << best << '\n';
}
