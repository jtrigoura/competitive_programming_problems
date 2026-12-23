// UVa 10003 - Cutting Sticks
// Interval DP. The cost of a piece is its length plus the cheapest way to split it at one of its
// cuts.
import java.io.*;

public class Main {
    static final StreamTokenizer in = new StreamTokenizer(new BufferedReader(new InputStreamReader(System.in)));

    static boolean hasNext() throws IOException {
        boolean more = in.nextToken() != StreamTokenizer.TT_EOF;
        in.pushBack();
        return more;
    }

    static int nextInt() throws IOException {
        in.nextToken();
        return (int) in.nval;
    }

    public static void main(String[] args) throws IOException {
        int length;
        while (hasNext() && (length = nextInt()) != 0) {
            int n = nextInt();
            int[] cut = new int[n + 2];
            for (int i = 1; i <= n; i++) cut[i] = nextInt();
            cut[n + 1] = length;
            int[][] cost = new int[n + 2][n + 2];
            for (int gap = 2; gap <= n + 1; gap++) {
                for (int l = 0; l + gap <= n + 1; l++) {
                    int r = l + gap, best = Integer.MAX_VALUE;
                    for (int k = l + 1; k < r; k++) best = Math.min(best, cost[l][k] + cost[k][r]);
                    cost[l][r] = best + cut[r] - cut[l];
                }
            }
            System.out.println("The minimum cutting is " + cost[0][n + 1] + ".");
        }
    }
}
