// UVa 821 - Page Hopping
// Floyd-Warshall for all pairs, then average the distances between the pages in use.
import java.io.*;
import java.util.*;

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
        int tc = 0;
        while (hasNext()) {
            int a = nextInt(), b = nextInt();
            if (a == 0 && b == 0) break;
            final int size = 101, inf = 1000000;
            int[][] d = new int[size][size];
            for (int[] row : d) Arrays.fill(row, inf);
            boolean[] used = new boolean[size];
            while (a != 0 || b != 0) {
                d[a][b] = 1;
                used[a] = used[b] = true;
                a = nextInt();
                b = nextInt();
            }
            for (int k = 1; k < size; k++)
                for (int i = 1; i < size; i++)
                    for (int j = 1; j < size; j++) d[i][j] = Math.min(d[i][j], d[i][k] + d[k][j]);
            int total = 0, pairs = 0;
            for (int i = 1; i < size; i++) {
                for (int j = 1; j < size; j++) {
                    if (i != j && used[i] && used[j]) {
                        total += d[i][j];
                        pairs++;
                    }
                }
            }
            System.out.printf("Case %d: average length between pages = %.3f clicks%n", ++tc, (double) total / pairs);
        }
    }
}
