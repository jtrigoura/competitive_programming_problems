// UVa 820 - Internet Bandwidth
// Maximum flow with Edmonds-Karp. Each link adds capacity in both directions.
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
        int n, tc = 0;
        while (hasNext() && (n = nextInt()) != 0) {
            int s = nextInt(), t = nextInt(), c = nextInt();
            int[][] cap = new int[n + 1][n + 1];
            while (c-- > 0) {
                int a = nextInt(), b = nextInt(), w = nextInt();
                cap[a][b] += w;
                cap[b][a] += w;
            }
            int flow = 0;
            while (true) {
                int[] parent = new int[n + 1];
                parent[s] = s;
                Deque<Integer> q = new ArrayDeque<>();
                q.add(s);
                while (!q.isEmpty() && parent[t] == 0) {
                    int u = q.poll();
                    for (int v = 1; v <= n; v++) {
                        if (parent[v] == 0 && cap[u][v] > 0) {
                            parent[v] = u;
                            q.add(v);
                        }
                    }
                }
                if (parent[t] == 0) break;
                int push = Integer.MAX_VALUE;
                for (int v = t; v != s; v = parent[v]) push = Math.min(push, cap[parent[v]][v]);
                for (int v = t; v != s; v = parent[v]) {
                    cap[parent[v]][v] -= push;
                    cap[v][parent[v]] += push;
                }
                flow += push;
            }
            System.out.println("Network " + ++tc);
            System.out.println("The bandwidth is " + flow + ".\n");
        }
    }
}
