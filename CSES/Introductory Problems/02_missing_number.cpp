// CSES 1083 - Missing Number
// The missing value is 1 + 2 + ... + n minus the sum of the n - 1 given numbers.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n;
    cin >> n;
    long long missing = n * (n + 1) / 2;
    for (int i = 1; i < n; i++) {
        long long a;
        cin >> a;
        missing -= a;
    }
    cout << missing << '\n';
}
