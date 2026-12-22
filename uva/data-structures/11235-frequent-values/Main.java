// UVa 11235 - Frequent Values
// The array is sorted, so equal values form runs. Handle the two partial runs directly and use a
// sparse table over the full runs between them.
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
        StringBuilder out = new StringBuilder();
        int n;
        while (hasNext() && (n = nextInt()) != 0) {
            int q = nextInt();
            int[] run = new int[n], start = new int[n + 1], len = new int[n];
            int runs = 0, prev = 0;
            for (int i = 0; i < n; i++) {
                int x = nextInt();
                if (i == 0 || x != prev) start[runs++] = i;
                len[runs - 1]++;
                run[i] = runs - 1;
                prev = x;
            }
            int levels = 32 - Integer.numberOfLeadingZeros(runs);
            int[][] best = new int[levels][];
            best[0] = len;
            for (int k = 1; k < levels; k++) {
                best[k] = new int[runs];
                for (int i = 0; i + (1 << k) <= runs; i++)
                    best[k][i] = Math.max(best[k - 1][i], best[k - 1][i + (1 << (k - 1))]);
            }
            while (q-- > 0) {
                int a = nextInt() - 1, b = nextInt() - 1;
                int ra = run[a], rb = run[b], ans;
                if (ra == rb) {
                    ans = b - a + 1;
                } else {
                    ans = Math.max(start[ra + 1] - a, b - start[rb] + 1);
                    int l = ra + 1, r = rb - 1;
                    if (l <= r) {
                        int k = 31 - Integer.numberOfLeadingZeros(r - l + 1);
                        ans = Math.max(ans, Math.max(best[k][l], best[k][r - (1 << k) + 1]));
                    }
                }
                out.append(ans).append('\n');
            }
        }
        System.out.print(out);
    }
}
