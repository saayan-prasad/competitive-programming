// CodeChef ZCO12001 - Matched Brackets (ZCO 2012, problem 1)
// Single pass with a stack of open positions (1 = open, 2 = close): track the
// deepest nesting and where it first occurs, and the longest matched pair and
// where it starts.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    int depth = 0, depthPos = 0, longest = 0, longestPos = 0, open = 0;
    vector<int> st;
    for (int i = 1; i <= n; i++) {
        int b;
        cin >> b;
        if (b == 1) {
            if (++open > depth) {
                depth = open;
                depthPos = i;
            }
            st.push_back(i);
        } else {
            open--;
            int len = i - st.back() + 1;
            if (len > longest) {
                longest = len;
                longestPos = st.back();
            }
            st.pop_back();
        }
    }
    cout << depth << ' ' << depthPos << ' ' << longest << ' ' << longestPos << '\n';
}
