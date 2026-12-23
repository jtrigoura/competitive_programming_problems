// UVa 572 - Oil Deposits
// Flood fill in eight directions, counting how many times a new fill starts.
#include <stdio.h>

int rows, cols;
char grid[101][102];

void fill(int r, int c) {
    if (r < 0 || r >= rows || c < 0 || c >= cols || grid[r][c] != '@') return;
    grid[r][c] = '*';
    for (int dr = -1; dr <= 1; dr++)
        for (int dc = -1; dc <= 1; dc++) fill(r + dr, c + dc);
}

int main(void) {
    while (scanf("%d %d", &rows, &cols) == 2 && rows) {
        for (int r = 0; r < rows; r++) scanf("%101s", grid[r]);
        int deposits = 0;
        for (int r = 0; r < rows; r++)
            for (int c = 0; c < cols; c++)
                if (grid[r][c] == '@') {
                    deposits++;
                    fill(r, c);
                }
        printf("%d\n", deposits);
    }
    return 0;
}
