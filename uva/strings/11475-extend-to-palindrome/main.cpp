// UVa 11475 - Extend to Palindrome
// Use KMP to match the reversed string against the text. What matches at the end is the longest
// palindromic suffix.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    while (cin >> s) {
        int n = s.size();
        string p(s.rbegin(), s.rend());
        vector<int> fail(n + 1, 0);
        for (int i = 1, k = 0; i < n; i++) {
            while (k && p[i] != p[k]) k = fail[k];
            if (p[i] == p[k]) k++;
            fail[i + 1] = k;
        }
        int k = 0;
        for (char c : s) {
            while (k && c != p[k]) k = fail[k];
            if (c == p[k]) k++;
        }
        cout << s << p.substr(k) << '\n';
    }
}
