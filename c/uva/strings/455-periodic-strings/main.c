// UVa 455 - Periodic Strings
// Try each period that divides the length, from the shortest up.
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    int tests;
    scanf("%d", &tests);
    while (tests--) {
        char s[101];
        scanf("%100s", s);
        int n = strlen(s), period = 1;
        for (; period < n; period++) {
            if (n % period) continue;
            bool ok = true;
            for (int i = period; i < n && ok; i++) ok = s[i] == s[i - period];
            if (ok) break;
        }
        printf("%d\n", period);
        if (tests) puts("");
    }
    return 0;
}
