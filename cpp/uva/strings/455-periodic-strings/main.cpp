// UVa 455 - Periodic Strings
// Try each period that divides the length, from the shortest up.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int tests;
    cin >> tests;
    while (tests--) {
        string s;
        cin >> s;
        int n = s.size(), period = 1;
        for (; period < n; period++) {
            if (n % period) continue;
            bool ok = true;
            for (int i = period; i < n && ok; i++) ok = s[i] == s[i - period];
            if (ok) break;
        }
        cout << period << '\n';
        if (tests) cout << '\n';
    }
}
