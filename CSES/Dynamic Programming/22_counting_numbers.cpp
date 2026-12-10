// CSES 2220 - Counting Numbers
// Digit DP over the decimal expansion, counting values with no two equal
// adjacent digits. countUpTo(v) handles [0, v], so the answer is a difference.
#include <bits/stdc++.h>
using namespace std;

// tight[j] : prefix still equals n's prefix, last digit j
// loose[j] : prefix already strictly below n's, last digit j
//            (also absorbs shorter numbers, which start mid-way through)
long long countUpTo(long long n) {
    if (n < 0) return 0;
    if (n == 0) return 1;

    vector<int> digit;
    for (long long t = n; t > 0; t /= 10) digit.push_back(t % 10);
    reverse(digit.begin(), digit.end());
    int len = digit.size();

    vector<long long> tight(10, 0), loose(10, 0);
    for (int j = 1; j <= digit[0]; j++)
        (j < digit[0] ? loose : tight)[j] = 1;

    for (int i = 1; i < len; i++) {
        vector<long long> ntight(10, 0), nloose(10, 0);
        for (int j = 0; j < 10; j++) {
            if (j != 0) nloose[j]++;                      // a shorter number starts here
            for (int p = 0; p < 10; p++) {
                if (p == j) continue;
                nloose[j] += loose[p];
                if (j < digit[i]) nloose[j] += tight[p];  // first digit to go below n
            }
        }
        if (digit[i] != digit[i - 1]) ntight[digit[i]] = tight[digit[i - 1]];
        tight = ntight;
        loose = nloose;
    }

    long long total = 1;                                  // zero itself
    for (int j = 0; j < 10; j++) total += tight[j] + loose[j];
    return total;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long a, b;
    cin >> a >> b;
    cout << countUpTo(b) - countUpTo(a - 1) << '\n';
}
