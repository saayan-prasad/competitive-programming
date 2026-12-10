// CSES 1620 - Factory Machines
// Binary search on the time: in time T the machines make sum(T / k_i) products.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long target;
    cin >> n >> target;
    vector<long long> k(n);
    for (auto &x : k) cin >> x;

    auto enough = [&](long long time) {
        long long made = 0;
        for (long long x : k) {
            made += time / x;
            if (made >= target) return true;
        }
        return false;
    };

    long long lo = 0, hi = 1e18;  // enough(lo) is false, enough(hi) is true
    while (lo + 1 < hi) {
        long long mid = lo + (hi - lo) / 2;
        (enough(mid) ? hi : lo) = mid;
    }
    cout << hi << '\n';
}
