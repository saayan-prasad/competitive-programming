// CSES 2195 - Convex Hull
// Andrew's monotone chain. Points are sorted, then the upper and lower chains
// are built separately; collinear boundary points are kept (only strict turns
// pop), and a set merges the two chains.
#include <bits/stdc++.h>
using namespace std;

using Point = pair<long long, long long>;

// > 0 for a clockwise turn a -> b -> c, < 0 for counter-clockwise, 0 if collinear.
long long orient(Point a, Point b, Point c) {
    return a.first * (b.second - c.second) - b.first * (a.second - c.second) +
           c.first * (a.second - b.second);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<Point> pts(n);
    for (auto &[x, y] : pts) cin >> x >> y;
    sort(pts.begin(), pts.end());

    vector<Point> upper, lower;
    for (auto &p : pts) {
        while (upper.size() >= 2 && orient(upper[upper.size() - 2], upper.back(), p) > 0)
            upper.pop_back();
        upper.push_back(p);
    }
    for (auto &p : pts) {
        while (lower.size() >= 2 && orient(lower[lower.size() - 2], lower.back(), p) < 0)
            lower.pop_back();
        lower.push_back(p);
    }

    set<Point> hull(upper.begin(), upper.end());
    hull.insert(lower.begin(), lower.end());
    cout << hull.size() << '\n';
    for (auto [x, y] : hull) cout << x << ' ' << y << '\n';
}
