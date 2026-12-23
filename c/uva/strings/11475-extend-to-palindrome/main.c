// UVa 11475 - Extend to Palindrome
// Use KMP to match the reversed string against the text. What matches at the end is the longest
// palindromic suffix.
#include <stdio.h>
#include <string.h>

#define MAXN 100000

char s[MAXN + 1], p[MAXN + 1];
int fail[MAXN + 1];

int main(void) {
    while (scanf("%100000s", s) == 1) {
        int n = strlen(s);
        for (int i = 0; i < n; i++) p[i] = s[n - 1 - i];
        p[n] = '\0';
        for (int i = 1, k = 0; i < n; i++) {
            while (k && p[i] != p[k]) k = fail[k];
            if (p[i] == p[k]) k++;
            fail[i + 1] = k;
        }
        int k = 0;
        for (int i = 0; i < n; i++) {
            while (k && s[i] != p[k]) k = fail[k];
            if (s[i] == p[k]) k++;
        }
        printf("%s%s\n", s, p + k);
    }
    return 0;
}
