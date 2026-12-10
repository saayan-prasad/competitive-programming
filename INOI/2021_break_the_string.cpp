// CodeChef BREAKSTR - Break the String (INOI 2021)
// Make 1 the majority character (flip every bit if 0s outnumber 1s). Then scan
// greedily: start a new piece (print 1) whenever both the remaining total and
// the running balance exceed k, consuming k from each; otherwise print 0.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        long long k;
        string s;
        cin >> n >> k >> s;

        long long total = 0;
        for (char c : s) total += (c == '1') ? 1 : -1;
        if (total < 0) {
            for (char &c : s) c = (c == '1') ? '0' : '1';
            total = -total;
        }

        long long balance = (s[0] == '1') ? 1 : -1;
        string out = "1";
        for (int i = 1; i < n; i++) {
            balance += (s[i] == '1') ? 1 : -1;
            if (total > k && balance > k) {
                balance -= k;
                total -= k;
                out += '1';
            } else {
                out += '0';
            }
        }
        cout << out << '\n';
    }
}
