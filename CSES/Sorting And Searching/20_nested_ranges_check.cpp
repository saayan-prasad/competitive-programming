// CSES 2168 - Nested Ranges Check
// Reports whether each range contains / is contained in another.
// Turn every range into a start and an end event and sort them; at equal
// coordinates, ends come before starts, starts of longer ranges first and ends
// of shorter ranges first. Then sweep, with two Fenwick trees over event
// positions:
//  - inner: starts already closed. When range x ends, the ranges it contains
//    are those whose start lies strictly between x's start and end.
//  - outer: ends of ranges that are open. When range x starts, the ranges
//    containing it are those whose end lies outside x's span.
#include <bits/stdc++.h>
using namespace std;

struct Fenwick {
    int n;
    vector<int> tree;
    Fenwick(int size) : n(size + 10), tree(n + 1, 0) {}
    void add(int i, int v) {
        for (++i; i <= n; i += i & -i) tree[i] += v;
    }
    int prefix(int i) {
        int s = 0;
        for (++i; i > 0; i -= i & -i) s += tree[i];
        return s;
    }
    int range(int l, int r) { return l > r ? 0 : prefix(r) - prefix(l - 1); }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<pair<int, int>> rng(n);
    // event = (coordinate, -(i+1) for the start of range i, +(i+1) for its end)
    vector<pair<int, int>> events(2 * n);
    for (int i = 0; i < n; i++) {
        cin >> rng[i].first >> rng[i].second;
        events[2 * i] = {rng[i].first, -(i + 1)};
        events[2 * i + 1] = {rng[i].second, i + 1};
    }
    sort(events.begin(), events.end(), [&](const auto &l, const auto &r) {
        if (l.first != r.first) return l.first < r.first;
        bool lEnd = l.second > 0, rEnd = r.second > 0;
        if (lEnd != rEnd) return lEnd;
        if (!lEnd) return rng[-l.second - 1].second > rng[-r.second - 1].second;
        return rng[l.second - 1].first > rng[r.second - 1].first;
    });

    // Position of each range's start and end in the sorted order.
    vector<int> startAt(n), endAt(n);
    for (int i = 0; i < 2 * n; i++) {
        int id = events[i].second;
        if (id > 0) endAt[id - 1] = i;
        else startAt[-id - 1] = i;
    }

    int m = 2 * n + 10;
    Fenwick inner(m), outer(m);
    vector<int> contains(n), containedBy(n);
    for (int i = 0; i < 2 * n; i++) {
        int id = events[i].second;
        if (id < 0) {
            int x = -id - 1;
            outer.add(endAt[x], 1);
            containedBy[x] = outer.range(0, startAt[x] - 1) + outer.range(endAt[x] + 1, m - 5);
        } else {
            int x = id - 1;
            outer.add(endAt[x], -1);
            contains[x] = inner.range(startAt[x] + 1, endAt[x] - 1);
            inner.add(startAt[x], 1);
        }
    }

    for (int x : contains) cout << (x > 0) << ' ';
    cout << '\n';
    for (int x : containedBy) cout << (x > 0) << ' ';
    cout << '\n';
}
