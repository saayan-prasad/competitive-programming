// CSES 1632 - Movie Festival II
// Sort by end time. Keep when each of the k members becomes free; give each
// movie to the member who became free latest but still in time for it.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    vector<pair<int, int>> movies(n);
    for (auto &[a, b] : movies) cin >> a >> b;
    sort(movies.begin(), movies.end(),
         [](const auto &l, const auto &r) { return l.second < r.second; });

    multiset<int> freeAt;
    for (int i = 0; i < k; i++) freeAt.insert(0);
    int watched = 0;
    for (auto [a, b] : movies) {
        auto it = freeAt.upper_bound(a);
        if (it == freeAt.begin()) continue;
        freeAt.erase(prev(it));
        freeAt.insert(b);
        watched++;
    }
    cout << watched << '\n';
}
