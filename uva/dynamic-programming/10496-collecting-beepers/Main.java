// UVa 10496 - Collecting Beepers
// Travelling salesman with a bitmask DP over the visited beepers and Manhattan distances.
import java.io.*;
import java.util.*;

public class Main {
    static final StreamTokenizer in = new StreamTokenizer(new BufferedReader(new InputStreamReader(System.in)));

    static int nextInt() throws IOException {
        in.nextToken();
        return (int) in.nval;
    }

    public static void main(String[] args) throws IOException {
        int tests = nextInt();
        while (tests-- > 0) {
            nextInt();  // the size of the world is not needed
            nextInt();
            int sx = nextInt(), sy = nextInt(), n = nextInt();
            int[] x = new int[n], y = new int[n], home = new int[n];
            for (int i = 0; i < n; i++) {
                x[i] = nextInt();
                y[i] = nextInt();
                home[i] = Math.abs(x[i] - sx) + Math.abs(y[i] - sy);
            }
            final int inf = 1000000000;
            int[][] dp = new int[1 << n][n];
            for (int[] row : dp) Arrays.fill(row, inf);
            for (int i = 0; i < n; i++) dp[1 << i][i] = home[i];
            for (int mask = 1; mask < (1 << n); mask++) {
                for (int i = 0; i < n; i++) {
                    if (dp[mask][i] == inf) continue;
                    for (int j = 0; j < n; j++) {
                        if ((mask >> j & 1) == 1) continue;
                        int next = mask | 1 << j;
                        int d = dp[mask][i] + Math.abs(x[i] - x[j]) + Math.abs(y[i] - y[j]);
                        dp[next][j] = Math.min(dp[next][j], d);
                    }
                }
            }
            int best = n > 0 ? inf : 0;
            for (int i = 0; i < n; i++) best = Math.min(best, dp[(1 << n) - 1][i] + home[i]);
            System.out.println("The shortest path has length " + best);
        }
    }
}
