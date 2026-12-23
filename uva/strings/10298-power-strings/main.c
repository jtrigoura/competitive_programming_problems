// UVa 10298 - Power Strings
// The KMP failure function gives the smallest period. It counts only if it divides the length.
#include <stdio.h>
#include <string.h>

#define MAXN 1000002

char s[MAXN + 1];
int fail[MAXN + 1];

int main(void) {
    while (fgets(s, sizeof s, stdin)) {
        s[strcspn(s, "\r\n")] = '\0';
        if (strcmp(s, ".") == 0) break;
        int n = strlen(s);
        for (int i = 1, k = 0; i < n; i++) {
            while (k && s[i] != s[k]) k = fail[k];
            if (s[i] == s[k]) k++;
            fail[i + 1] = k;
        }
        int period = n - fail[n];
        printf("%d\n", n % period == 0 ? n / period : 1);
    }
    return 0;
}
