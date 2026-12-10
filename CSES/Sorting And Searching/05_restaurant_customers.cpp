// CSES 1619 - Restaurant Customers
// Sweep over arrival (+1) and departure (-1) events in time order and track the
// running count.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<pair<int, int>> events;
    for (int i = 0; i < n; i++) {
        int a, b;
        cin >> a >> b;
        events.push_back({a, 1});
        events.push_back({b, -1});
    }
    sort(events.begin(), events.end());

    int best = 0, cur = 0;
    for (size_t i = 0; i < events.size();) {
        int t = events[i].first;
        while (i < events.size() && events[i].first == t) cur += events[i++].second;
        best = max(best, cur);
    }
    cout << best << '\n';
}
