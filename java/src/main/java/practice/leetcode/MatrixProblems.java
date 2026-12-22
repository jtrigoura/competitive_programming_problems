package practice.leetcode;

import java.util.ArrayList;
import java.util.List;

/** Three LeetCode matrix problems. */
public final class MatrixProblems {

    private static final int[][] STEPS = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};

    private MatrixProblems() {}

    /** LeetCode 54, Spiral Matrix. */
    public static List<Integer> spiralOrder(int[][] m) {
        List<Integer> out = new ArrayList<>();
        int top = 0, left = 0, bottom = m.length - 1, right = m[0].length - 1;
        while (top <= bottom && left <= right) {
            for (int c = left; c <= right; c++) {
                out.add(m[top][c]);
            }
            for (int r = top + 1; r <= bottom; r++) {
                out.add(m[r][right]);
            }
            if (top < bottom && left < right) {
                for (int c = right - 1; c >= left; c--) {
                    out.add(m[bottom][c]);
                }
                for (int r = bottom - 1; r > top; r--) {
                    out.add(m[r][left]);
                }
            }
            top++;
            left++;
            bottom--;
            right--;
        }
        return out;
    }

    /** LeetCode 498, Diagonal Traverse. */
    public static int[] diagonalOrder(int[][] m) {
        int rows = m.length;
        int cols = m[0].length;
        int[] out = new int[rows * cols];
        int k = 0;
        for (int d = 0; d < rows + cols - 1; d++) {
            int first = Math.max(0, d - cols + 1);
            int last = Math.min(d, rows - 1);
            for (int i = 0; i <= last - first; i++) {
                int r = d % 2 == 0 ? last - i : first + i;
                out[k++] = m[r][d - r];
            }
        }
        return out;
    }

    /** LeetCode 329, Longest Increasing Path in a Matrix. Depth-first search with memoization. */
    public static int longestIncreasingPath(int[][] m) {
        int[][] memo = new int[m.length][m[0].length];
        int best = 0;
        for (int r = 0; r < m.length; r++) {
            for (int c = 0; c < m[0].length; c++) {
                best = Math.max(best, longestFrom(m, memo, r, c));
            }
        }
        return best;
    }

    private static int longestFrom(int[][] m, int[][] memo, int r, int c) {
        if (memo[r][c] == 0) {
            int best = 1;
            for (int[] s : STEPS) {
                int x = r + s[0];
                int y = c + s[1];
                if (x >= 0 && x < m.length && y >= 0 && y < m[0].length && m[x][y] > m[r][c]) {
                    best = Math.max(best, 1 + longestFrom(m, memo, x, y));
                }
            }
            memo[r][c] = best;
        }
        return memo[r][c];
    }
}
