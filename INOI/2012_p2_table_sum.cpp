// CodeChef INOI1202 - Table Sum (INOI 2012, problem 2)
// For each rotation k, the answer is max over i of a[i] + (position of i). Keep
// a[i] + offset values in a max-multiset; each rotation moves one element from
// the end to the front, which changes only that element's offset (store it
// relative to the global shift n - i and add the shift back when reading).
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<long long> a(n);
    for (auto &x : a) cin >> x;

    multiset<long long, greater<long long>> s;
    for (int i = 0; i < n; i++) s.insert(a[i] + i + 1);
    cout << *s.begin() << ' ';
    for (int i = n - 1; i > 0; i--) {
        s.erase(s.find(a[i] + i + 1));
        s.insert(a[i] - n + 1 + i);
        cout << *s.begin() + n - i << ' ';
    }
    cout << '\n';
}
