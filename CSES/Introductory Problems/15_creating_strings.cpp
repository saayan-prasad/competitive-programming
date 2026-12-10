// CSES 1622 - Creating Strings
// Try every permutation of positions and keep the distinct strings in a set,
// which also leaves them in alphabetical order.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;
    int n = s.size();
    vector<int> perm(n);
    iota(perm.begin(), perm.end(), 0);

    set<string> seen;
    do {
        string t;
        for (int i : perm) t += s[i];
        seen.insert(t);
    } while (next_permutation(perm.begin(), perm.end()));

    cout << seen.size() << '\n';
    for (auto &t : seen) cout << t << '\n';
}
