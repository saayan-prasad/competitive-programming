// CSES 1630 - Tasks and Deadlines
// Reward = sum(deadlines) - sum(finish times). Deadlines don't depend on the
// order, so do the shortest tasks first to minimise the finish times.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<long long> duration(n);
    long long reward = 0;
    for (int i = 0; i < n; i++) {
        long long d;
        cin >> duration[i] >> d;
        reward += d;
    }
    sort(duration.begin(), duration.end());
    long long time = 0;
    for (long long a : duration) {
        time += a;
        reward -= time;
    }
    cout << reward << '\n';
}
