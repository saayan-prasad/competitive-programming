// CodeChef TINOI17A - Fence (INOI 2017, problem 1)
// BFS over each connected patch of plant cells (4-neighbours); the patch's fence
// length is the number of sides that touch a non-plant cell. Report the longest.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int r, c, n;
    cin >> r >> c >> n;
    set<pair<int, int>> plants;
    for (int i = 0; i < n; i++) {
        int x, y;
        cin >> x >> y;
        plants.insert({x, y});
    }

    const int dx[] = {-1, 1, 0, 0}, dy[] = {0, 0, -1, 1};
    set<pair<int, int>> visited;
    long long longest = 0;
    for (auto start : plants) {
        if (visited.count(start)) continue;
        visited.insert(start);
        long long fence = 0;
        queue<pair<int, int>> q;
        q.push(start);
        while (!q.empty()) {
            auto [u, v] = q.front();
            q.pop();
            for (int d = 0; d < 4; d++) {
                pair<int, int> nb = {u + dx[d], v + dy[d]};
                if (visited.count(nb)) continue;
                if (!plants.count(nb)) {
                    fence++;
                    continue;
                }
                visited.insert(nb);
                q.push(nb);
            }
        }
        longest = max(longest, fence);
    }
    cout << longest << '\n';
}
