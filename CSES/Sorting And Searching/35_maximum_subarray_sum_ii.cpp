// CSES 1644 - Maximum Subarray Sum II
// Best sum ending at i is prefix[i] minus the smallest prefix[j] with
// i - b <= j <= i - a. A monotonic deque keeps that sliding-window minimum.
#include <bits/stdc++.h>
using namespace std;

const long long INF = 1e17;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, a, b;
    cin >> n >> a >> b;
    vector<long long> prefix(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        cin >> prefix[i];
        prefix[i] += prefix[i - 1];
    }

    long long best = -INF;
    deque<int> dq;  // indices; front is newest, back holds the minimum
    for (int i = 1; i <= n; i++) {
        if (i - a >= 0) {
            while (!dq.empty() && prefix[dq.front()] >= prefix[i - a]) dq.pop_front();
            dq.push_front(i - a);
        }
        while (!dq.empty() && dq.back() < i - b) dq.pop_back();
        long long minPrefix = dq.empty() ? INF : prefix[dq.back()];
        best = max(best, prefix[i] - minPrefix);
    }
    cout << best << '\n';
}
