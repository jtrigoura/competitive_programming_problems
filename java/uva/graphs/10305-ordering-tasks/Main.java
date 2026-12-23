// UVa 10305 - Ordering Tasks
// Topological sort with Kahn's algorithm. Any valid order is accepted.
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
        while (hasNext()) {
            int n = nextInt(), m = nextInt();
            if (n == 0 && m == 0) break;
            List<List<Integer>> adj = new ArrayList<>();
            for (int i = 0; i <= n; i++) adj.add(new ArrayList<>());
            int[] indeg = new int[n + 1];
            while (m-- > 0) {
                int a = nextInt(), b = nextInt();
                adj.get(a).add(b);
                indeg[b]++;
            }
            Deque<Integer> ready = new ArrayDeque<>();
            for (int u = 1; u <= n; u++) if (indeg[u] == 0) ready.add(u);
            StringJoiner order = new StringJoiner(" ");
            while (!ready.isEmpty()) {
                int u = ready.poll();
                order.add(String.valueOf(u));
                for (int v : adj.get(u)) if (--indeg[v] == 0) ready.add(v);
            }
            System.out.println(order);
        }
    }
}
