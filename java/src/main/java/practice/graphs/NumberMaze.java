package practice.graphs;

import java.util.Arrays;
import java.util.PriorityQueue;

/** UVa 929, Number Maze. Cheapest path through a grid of costs, by Dijkstra. */
public final class NumberMaze {

    private NumberMaze() {}

    public static int cheapestPath(int[][] cost) {
        int rows = cost.length;
        int cols = cost[0].length;
        int[][] best = new int[rows][cols];
        for (int[] row : best) {
            Arrays.fill(row, Integer.MAX_VALUE);
        }
        best[0][0] = cost[0][0];
        PriorityQueue<int[]> queue = new PriorityQueue<>((a, b) -> Integer.compare(a[2], b[2]));
        queue.add(new int[] {0, 0, cost[0][0]});
        int[][] steps = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};
        while (true) {
            int[] s = queue.poll();
            if (s[0] == rows - 1 && s[1] == cols - 1) {
                return s[2];
            }
            if (s[2] > best[s[0]][s[1]]) {
                continue;
            }
            for (int[] step : steps) {
                int r = s[0] + step[0];
                int c = s[1] + step[1];
                if (r >= 0 && r < rows && c >= 0 && c < cols && s[2] + cost[r][c] < best[r][c]) {
                    best[r][c] = s[2] + cost[r][c];
                    queue.add(new int[] {r, c, best[r][c]});
                }
            }
        }
    }
}
