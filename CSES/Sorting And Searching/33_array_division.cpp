// CSES 1085 - Array Division
// Binary search on the largest allowed subarray sum; greedily cut whenever the
// next element would exceed it and check we need at most k parts.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    vector<long long> a(n);
    for (auto &v : a) cin >> v;

    auto fits = [&](long long limit) {
        int parts = 1;
        long long sum = 0;
        for (long long v : a) {
            if (v > limit) return false;
            if (sum + v > limit) {
                parts++;
                sum = v;
            } else {
                sum += v;
            }
            if (parts > k) return false;
        }
        return true;
    };

    long long lo = 0, hi = 1e15;  // fits(lo) is false, fits(hi) is true
    while (lo + 1 < hi) {
        long long mid = (lo + hi) / 2;
        (fits(mid) ? hi : lo) = mid;
    }
    cout << hi << '\n';
}
