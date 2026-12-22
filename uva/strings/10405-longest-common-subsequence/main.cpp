// UVa 10405 - Longest Common Subsequence
// Classic LCS table. Lines are read whole because they may contain spaces or be empty.
#include <bits/stdc++.h>
using namespace std;

int main() {
    string a, b;
    while (getline(cin, a) && getline(cin, b)) {
        vector<vector<int>> dp(a.size() + 1, vector<int>(b.size() + 1, 0));
        for (size_t i = 1; i <= a.size(); i++)
            for (size_t j = 1; j <= b.size(); j++)
                dp[i][j] = a[i - 1] == b[j - 1] ? dp[i - 1][j - 1] + 1 : max(dp[i - 1][j], dp[i][j - 1]);
        cout << dp[a.size()][b.size()] << '\n';
    }
}
