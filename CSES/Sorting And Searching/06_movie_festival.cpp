// CSES 1629 - Movie Festival
// Classic interval scheduling: sort by end time and greedily take every movie
// that starts after the last one taken ends.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<pair<int, int>> movies(n);
    for (auto &[a, b] : movies) cin >> a >> b;
    sort(movies.begin(), movies.end(),
         [](const auto &l, const auto &r) { return l.second < r.second; });

    int freeAt = 0, watched = 0;
    for (auto [a, b] : movies) {
        if (a < freeAt) continue;
        freeAt = b;
        watched++;
    }
    cout << watched << '\n';
}
