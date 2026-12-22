package practice.graphs;

import java.util.ArrayDeque;
import java.util.Deque;

/** Two flood fill problems: UVa 11953, Battleships, and UVa 11094, Continents. */
public final class GridRegions {

    private static final int[][] STEPS = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};

    private GridRegions() {}

    /** Counts ships that still have at least one undamaged ('x') cell. '@' is damaged. */
    public static int shipsAfloat(char[][] grid) {
        boolean[][] seen = new boolean[grid.length][grid[0].length];
        int ships = 0;
        for (int r = 0; r < grid.length; r++) {
            for (int c = 0; c < grid[0].length; c++) {
                if (grid[r][c] == 'x' && !seen[r][c]) {
                    fill(grid, seen, r, c, "x@", false);
                    ships++;
                }
            }
        }
        return ships;
    }

    /** Largest land region other than the one at (row, col). Columns wrap around the globe. */
    public static int largestOtherContinent(char[][] map, int row, int col) {
        String land = String.valueOf(map[row][col]);
        boolean[][] seen = new boolean[map.length][map[0].length];
        fill(map, seen, row, col, land, true);
        int best = 0;
        for (int r = 0; r < map.length; r++) {
            for (int c = 0; c < map[0].length; c++) {
                if (map[r][c] == land.charAt(0) && !seen[r][c]) {
                    best = Math.max(best, fill(map, seen, r, c, land, true));
                }
            }
        }
        return best;
    }

    private static int fill(char[][] grid, boolean[][] seen, int row, int col, String allowed, boolean wrap) {
        int cols = grid[0].length;
        Deque<int[]> stack = new ArrayDeque<>();
        stack.push(new int[] {row, col});
        seen[row][col] = true;
        int size = 0;
        while (!stack.isEmpty()) {
            int[] cell = stack.pop();
            size++;
            for (int[] s : STEPS) {
                int r = cell[0] + s[0];
                int c = cell[1] + s[1];
                if (wrap) {
                    c = Math.floorMod(c, cols);
                }
                if (r >= 0 && r < grid.length && c >= 0 && c < cols
                        && !seen[r][c] && allowed.indexOf(grid[r][c]) >= 0) {
                    seen[r][c] = true;
                    stack.push(new int[] {r, c});
                }
            }
        }
        return size;
    }
}
