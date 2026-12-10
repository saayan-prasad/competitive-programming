// CSES 1628 - Meet in the Middle
// Drop values larger than x, then split: count the subset sums of the first part
// in a hash map, and for each subset sum s of the last (up to 20) values add the
// count of x - s.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long x;
    cin >> n >> x;
    vector<long long> t(n);
    for (auto &v : t) cin >> v;
    sort(t.begin(), t.end());
    while (n > 0 && t[n - 1] > x) n--;

    int firstLen = n - min(20, n);
    unordered_map<long long, int> freq;
    freq.reserve(1 << (firstLen + 1));
    for (int mask = 0; mask < (1 << firstLen); mask++) {
        long long sum = 0;
        for (int i = 0, bits = mask; bits && sum <= x; i++, bits >>= 1)
            if (bits & 1) sum += t[i];
        if (sum <= x) freq[sum]++;
    }

    long long ways = 0;
    int secondLen = n - firstLen;
    for (int mask = 0; mask < (1 << secondLen); mask++) {
        long long sum = 0;
        for (int i = firstLen, bits = mask; bits && sum <= x; i++, bits >>= 1)
            if (bits & 1) sum += t[i];
        auto it = freq.find(x - sum);
        if (it != freq.end()) ways += it->second;
    }
    cout << ways << '\n';
}
