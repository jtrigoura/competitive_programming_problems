#pragma once
#include <vector>

using Image = std::vector<std::vector<int>>;

inline void fill(Image& image, int r, int c, int from, int to)
{
    const int rows = static_cast<int>(image.size());
    const int cols = static_cast<int>(image[0].size());
    if (r < 0 || r == rows || c < 0 || c == cols || image[r][c] != from)
        return;
    image[r][c] = to;
    fill(image, r + 1, c, from, to);
    fill(image, r - 1, c, from, to);
    fill(image, r, c + 1, from, to);
    fill(image, r, c - 1, from, to);
}

inline Image floodFill(Image image, int sr, int sc, int color)
{
    // Filling with the same color would never stop.
    if (image[sr][sc] != color)
        fill(image, sr, sc, image[sr][sc], color);
    return image;
}
