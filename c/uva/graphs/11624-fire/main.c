// UVa 11624 - Fire!
// Multi-source BFS for the fire, then BFS for Joe, who may only enter a cell before the fire
// does.
#include <stdio.h>

#define MAXN 1000
#define INF 1000000000

const int DR[] = {1, -1, 0, 0}, DC[] = {0, 0, 1, -1};

char g[MAXN][MAXN + 1];
int fire[MAXN][MAXN], joe[MAXN][MAXN];
int queue[MAXN * MAXN];  // cells stored as r * cols + c

int main(void) {
    int tests;
    scanf("%d", &tests);
    while (tests--) {
        int rows, cols, front = 0, back = 0;
        scanf("%d %d", &rows, &cols);
        for (int r = 0; r < rows; r++) scanf("%1000s", g[r]);
        for (int r = 0; r < rows; r++)
            for (int c = 0; c < cols; c++) {
                fire[r][c] = joe[r][c] = INF;
                if (g[r][c] == 'F') {
                    fire[r][c] = 0;
                    queue[back++] = r * cols + c;
                }
            }
        while (front < back) {
            int r = queue[front] / cols, c = queue[front] % cols;
            front++;
            for (int d = 0; d < 4; d++) {
                int nr = r + DR[d], nc = c + DC[d];
                if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) continue;
                if (g[nr][nc] == '#' || fire[nr][nc] != INF) continue;
                fire[nr][nc] = fire[r][c] + 1;
                queue[back++] = nr * cols + nc;
            }
        }
        front = back = 0;
        for (int r = 0; r < rows; r++)
            for (int c = 0; c < cols; c++)
                if (g[r][c] == 'J') {
                    joe[r][c] = 0;
                    queue[back++] = r * cols + c;
                }
        int answer = -1;
        while (front < back && answer < 0) {
            int r = queue[front] / cols, c = queue[front] % cols;
            front++;
            for (int d = 0; d < 4; d++) {
                int nr = r + DR[d], nc = c + DC[d], time = joe[r][c] + 1;
                if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) {
                    answer = time;
                    break;
                }
                if (g[nr][nc] == '#' || joe[nr][nc] != INF || time >= fire[nr][nc]) continue;
                joe[nr][nc] = time;
                queue[back++] = nr * cols + nc;
            }
        }
        if (answer < 0) puts("IMPOSSIBLE");
        else printf("%d\n", answer);
    }
    return 0;
}
