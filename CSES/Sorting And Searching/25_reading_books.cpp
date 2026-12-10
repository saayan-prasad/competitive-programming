// CSES 1631 - Reading Books
// The answer is max(total, 2 * longest): if the longest book takes more than all
// the others combined, someone has to wait for it.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<long long> t(n);
    for (auto &x : t) cin >> x;
    sort(t.begin(), t.end());

    long long others = accumulate(t.begin(), t.end() - 1, 0LL);
    long long longest = t.back();
    cout << max(others, longest) + longest << '\n';
}
