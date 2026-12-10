// CodeChef ZCO14003 - Smart Phone (ZCO 2014, problem 3)
// Charging price a[i] (sorted) sells to everyone willing to pay at least that,
// i.e. n - i customers; take the best revenue.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<long long> a(n);
    for (auto &x : a) cin >> x;
    sort(a.begin(), a.end());

    long long best = 0;
    for (int i = 0; i < n; i++) best = max(best, a[i] * (n - i));
    cout << best << '\n';
}
