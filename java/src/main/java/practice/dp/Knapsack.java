package practice.dp;

import java.util.ArrayList;
import java.util.Collections;
import java.util.List;

/** 0/1 knapsack that also reports which items to take. */
public final class Knapsack {

    /** The best total value and the item indexes that give it. */
    public record Result(int value, List<Integer> items) {}

    private Knapsack() {}

    public static Result solve(int[] value, int[] weight, int capacity) {
        int n = value.length;
        int[][] best = new int[n + 1][capacity + 1];
        for (int i = 1; i <= n; i++) {
            for (int w = 0; w <= capacity; w++) {
                best[i][w] = best[i - 1][w];
                if (weight[i - 1] <= w) {
                    best[i][w] = Math.max(best[i][w], value[i - 1] + best[i - 1][w - weight[i - 1]]);
                }
            }
        }
        List<Integer> items = new ArrayList<>();
        for (int i = n, w = capacity; i > 0; i--) {
            if (best[i][w] != best[i - 1][w]) {
                items.add(i - 1);
                w -= weight[i - 1];
            }
        }
        Collections.reverse(items);
        return new Result(best[n][capacity], items);
    }
}
