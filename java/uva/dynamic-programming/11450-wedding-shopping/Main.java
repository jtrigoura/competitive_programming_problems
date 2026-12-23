// UVa 11450 - Wedding Shopping
// Track which amounts of money left are reachable after buying each garment.
import java.io.*;

public class Main {
    static final StreamTokenizer in = new StreamTokenizer(new BufferedReader(new InputStreamReader(System.in)));

    static int nextInt() throws IOException {
        in.nextToken();
        return (int) in.nval;
    }

    public static void main(String[] args) throws IOException {
        int tests = nextInt();
        while (tests-- > 0) {
            int m = nextInt(), c = nextInt();
            boolean[] left = new boolean[m + 1];
            left[m] = true;
            while (c-- > 0) {
                boolean[] next = new boolean[m + 1];
                for (int k = nextInt(); k > 0; k--) {
                    int price = nextInt();
                    for (int v = price; v <= m; v++)
                        if (left[v]) next[v - price] = true;
                }
                left = next;
            }
            int v = 0;
            while (v <= m && !left[v]) v++;
            System.out.println(v > m ? "no solution" : String.valueOf(m - v));
        }
    }
}
