#include "leetcode.h"

static void fill(int **image, int rows, int cols, int r, int c, int from, int to) {
    if (r < 0 || r == rows || c < 0 || c == cols || image[r][c] != from) return;
    image[r][c] = to;
    fill(image, rows, cols, r + 1, c, from, to);
    fill(image, rows, cols, r - 1, c, from, to);
    fill(image, rows, cols, r, c + 1, from, to);
    fill(image, rows, cols, r, c - 1, from, to);
}

// Changes the image in place.
void floodFill(int **image, int rows, int cols, int sr, int sc, int color) {
    // Filling with the same color would never stop.
    if (image[sr][sc] != color) fill(image, rows, cols, sr, sc, image[sr][sc], color);
}
