// UVa 108 - Maximum Sum
// Fix a pair of rows, squash the rows between them into column sums, and run Kadane. O(n^3).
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
        while (hasNext()) {
            int n = nextInt();
            int[][] a = new int[n][n];
            for (int[] row : a)
                for (int c = 0; c < n; c++) row[c] = nextInt();
            int best = Integer.MIN_VALUE;
            for (int top = 0; top < n; top++) {
                int[] col = new int[n];
                for (int bottom = top; bottom < n; bottom++) {
                    int run = 0;
                    for (int c = 0; c < n; c++) {
                        col[c] += a[bottom][c];
                        run = Math.max(run, 0) + col[c];
                        best = Math.max(best, run);
                    }
                }
            }
            System.out.println(best);
        }
    }
}
