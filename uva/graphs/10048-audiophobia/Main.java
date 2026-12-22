// UVa 10048 - Audiophobia
// Minimax paths with a Floyd-Warshall that keeps the smallest possible loudest street.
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
        StringBuilder out = new StringBuilder();
        int tc = 0;
        while (hasNext()) {
            int c = nextInt(), s = nextInt(), q = nextInt();
            if (c == 0 && s == 0 && q == 0) break;
            final int inf = Integer.MAX_VALUE;
            int[][] d = new int[c + 1][c + 1];
            for (int[] row : d) Arrays.fill(row, inf);
            while (s-- > 0) {
                int a = nextInt(), b = nextInt(), w = nextInt();
                d[a][b] = d[b][a] = Math.min(d[a][b], w);
            }
            for (int k = 1; k <= c; k++)
                for (int i = 1; i <= c; i++)
                    for (int j = 1; j <= c; j++) d[i][j] = Math.min(d[i][j], Math.max(d[i][k], d[k][j]));
            if (tc > 0) out.append('\n');
            out.append("Case #").append(++tc).append('\n');
            while (q-- > 0) {
                int a = nextInt(), b = nextInt();
                out.append(d[a][b] == inf ? "no path" : String.valueOf(d[a][b])).append('\n');
            }
        }
        System.out.print(out);
    }
}
