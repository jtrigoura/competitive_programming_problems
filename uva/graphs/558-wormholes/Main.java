// UVa 558 - Wormholes
// Bellman-Ford from star 0. If an edge still relaxes after n - 1 rounds, there is a negative
// cycle.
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
            int n = nextInt(), m = nextInt();
            int[] from = new int[m], to = new int[m], years = new int[m];
            for (int i = 0; i < m; i++) {
                from[i] = nextInt();
                to[i] = nextInt();
                years[i] = nextInt();
            }
            final int inf = 1000000000;
            int[] dist = new int[n];
            Arrays.fill(dist, inf);
            dist[0] = 0;
            boolean changed = true;
            for (int round = 0; round < n && changed; round++) {
                changed = false;
                for (int i = 0; i < m; i++) {
                    if (dist[from[i]] != inf && dist[from[i]] + years[i] < dist[to[i]]) {
                        dist[to[i]] = dist[from[i]] + years[i];
                        changed = true;
                    }
                }
            }
            System.out.println(changed ? "possible" : "not possible");
        }
    }
}
