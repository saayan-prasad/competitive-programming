// CSES 1163 - Traffic Lights
// A set of light positions finds the segment each new light splits; a multiset of
// segment lengths gives the longest one after every insertion.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int x, n;
    cin >> x >> n;
    set<int> lights = {0, x};
    multiset<int> lengths = {x};
    while (n--) {
        int p;
        cin >> p;
        int hi = *lights.upper_bound(p);
        int lo = *prev(lights.lower_bound(p));
        lights.insert(p);
        lengths.erase(lengths.find(hi - lo));
        lengths.insert(hi - p);
        lengths.insert(p - lo);
        cout << *lengths.rbegin() << ' ';
    }
    cout << '\n';
}
