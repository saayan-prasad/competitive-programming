// CSES 1662 - Subarray Divisibility
// A subarray sum is divisible by n when two prefix sums share a remainder mod n.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<long long> seen(n, 0);
    seen[0] = 1;
    long long prefix = 0, count = 0;
    for (int i = 0; i < n; i++) {
        long long a;
        cin >> a;
        prefix += a;
        int r = ((prefix % n) + n) % n;
        count += seen[r]++;
    }
    cout << count << '\n';
}
