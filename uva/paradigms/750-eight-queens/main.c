// UVa 750 - 8 Queens Chess Problem
// Backtracking one column at a time, skipping any branch that ignores the fixed queen.
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

int row[9], fixedRow, fixedCol, found;

bool safe(int r, int c) {
    for (int p = 1; p < c; p++)
        if (row[p] == r || abs(row[p] - r) == c - p) return false;
    return true;
}

void place(int c) {
    if (c == 9) {
        printf("%2d     ", ++found);
        for (int i = 1; i <= 8; i++) printf(" %d", row[i]);
        puts("");
        return;
    }
    for (int r = 1; r <= 8; r++) {
        if (c == fixedCol && r != fixedRow) continue;
        if (safe(r, c)) {
            row[c] = r;
            place(c + 1);
        }
    }
}

int main(void) {
    int tests;
    scanf("%d", &tests);
    while (tests--) {
        scanf("%d %d", &fixedRow, &fixedCol);
        found = 0;
        puts("SOLN       COLUMN");
        puts(" #      1 2 3 4 5 6 7 8\n");
        place(1);
        if (tests) puts("");
    }
    return 0;
}
