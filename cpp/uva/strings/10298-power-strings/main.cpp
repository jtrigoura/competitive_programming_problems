// UVa 10298 - Power Strings
// The KMP failure function gives the smallest period. It counts only if it divides the length.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    while (getline(cin, s) && s != ".") {
        int n = s.size();
        vector<int> fail(n + 1, 0);
        for (int i = 1, k = 0; i < n; i++) {
            while (k && s[i] != s[k]) k = fail[k];
            if (s[i] == s[k]) k++;
            fail[i + 1] = k;
        }
        int period = n - fail[n];
        cout << (n % period == 0 ? n / period : 1) << '\n';
    }
}
