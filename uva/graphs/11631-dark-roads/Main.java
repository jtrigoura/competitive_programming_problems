// UVa 11631 - Dark Roads
// The savings are the total road length minus the minimum spanning tree, found with Kruskal.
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

    static int[] parent;

    static int find(int x) {
        while (parent[x] != x) x = parent[x] = parent[parent[x]];
        return x;
    }

    public static void main(String[] args) throws IOException {
        while (hasNext()) {
            int m = nextInt(), n = nextInt();
            if (m == 0 && n == 0) break;
            int[] a = new int[n], b = new int[n];
            long[] roads = new long[n];  // length in the high bits, road index in the low 20
            for (int i = 0; i < n; i++) {
                a[i] = nextInt();
                b[i] = nextInt();
                roads[i] = (long) nextInt() << 20 | i;
            }
            Arrays.sort(roads);
            parent = new int[m];
            for (int i = 0; i < m; i++) parent[i] = i;
            long saved = 0;
            for (long road : roads) {
                int i = (int) (road & ((1 << 20) - 1));
                int x = find(a[i]), y = find(b[i]);
                if (x == y) saved += road >> 20;
                else parent[x] = y;
            }
            System.out.println(saved);
        }
    }
}
