// CSES 1141 - Playlist
// Sliding window: extend right, and shrink from the left while the window has a
// repeated song (fewer distinct songs than its length).
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];

    map<int, int> freq;
    int distinct = 0, best = 1, l = 1;
    for (int r = 1; r <= n; r++) {
        if (++freq[a[r]] == 1) distinct++;
        while (distinct < r - l + 1) {
            if (--freq[a[l]] == 0) distinct--;
            l++;
        }
        best = max(best, r - l + 1);
    }
    cout << best << '\n';
}
