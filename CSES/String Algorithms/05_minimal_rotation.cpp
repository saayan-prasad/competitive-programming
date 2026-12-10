// CSES 1110 - Minimal Rotation
// Keep the best rotation start j. For each other start i, binary search (with
// hashes) for the first position where the two rotations differ and compare
// the characters there.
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
    // Hash of the first len characters of the rotation starting at `start`.
    auto rotHash = [&](int start, int len) {
        if (start + len - 1 <= n) return hash(start, start + len - 1);
        int wrap = len - (n - start + 1);
        return (hash(start, n) * pw[wrap] + hash(1, wrap)) % B;
    };

    int best = 1;
    for (int i = 2; i <= n; i++) {
        if (rotHash(i, n) == rotHash(best, n)) continue;
        int lo = 0, hi = n;  // longest common prefix is lo, first mismatch at hi
        while (lo + 1 < hi) {
            int mid = (lo + hi) / 2;
            (rotHash(i, mid) == rotHash(best, mid) ? lo : hi) = mid;
        }
        int pi = i + hi - 1, pb = best + hi - 1;
        if (pi > n) pi -= n;
        if (pb > n) pb -= n;
        if (s[pi] < s[pb]) best = i;
    }
    cout << s.substr(best) + s.substr(1, best - 1) << '\n';
}
