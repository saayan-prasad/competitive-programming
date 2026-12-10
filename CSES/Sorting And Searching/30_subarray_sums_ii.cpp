// CSES 1661 - Subarray Sums II
// Count pairs of prefix sums with prefix[r] - prefix[l] = x using a map of how
// often each prefix sum has appeared so far.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long x;
    cin >> n >> x;
    map<long long, long long> seen;
    long long prefix = 0, count = 0;
    seen[0] = 1;
    for (int i = 0; i < n; i++) {
        long long a;
        cin >> a;
        prefix += a;
        auto it = seen.find(prefix - x);
        if (it != seen.end()) count += it->second;
        seen[prefix]++;
    }
    cout << count << '\n';
}
