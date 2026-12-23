// UVa 10405 - Longest Common Subsequence
// Classic LCS table. Lines are read whole because they may contain spaces or be empty.
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#define MAXN 1001

char a[MAXN + 2], b[MAXN + 2];
int dp[MAXN + 1][MAXN + 1];

bool readLine(char *s) {
    if (!fgets(s, MAXN + 2, stdin)) return false;
    s[strcspn(s, "\r\n")] = '\0';
    return true;
}

int max(int x, int y) { return x > y ? x : y; }

int main(void) {
    while (readLine(a) && readLine(b)) {
        int n = strlen(a), m = strlen(b);
        // Row 0 and column 0 always stay at zero.
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= m; j++)
                dp[i][j] = a[i - 1] == b[j - 1] ? dp[i - 1][j - 1] + 1 : max(dp[i - 1][j], dp[i][j - 1]);
        printf("%d\n", dp[n][m]);
    }
    return 0;
}
