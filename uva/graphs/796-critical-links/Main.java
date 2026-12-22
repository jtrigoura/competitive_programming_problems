// UVa 796 - Critical Links
// Find bridges with Tarjan's low-link values, then print them in sorted order.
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

    static List<List<Integer>> adj;
    static List<int[]> bridges;
    static int[] num, low;
    static int timer;

    static void dfs(int u, int parent) {
        num[u] = low[u] = ++timer;
        for (int v : adj.get(u)) {
            if (num[v] == 0) {
                dfs(v, u);
                low[u] = Math.min(low[u], low[v]);
                if (low[v] > num[u]) bridges.add(new int[] {Math.min(u, v), Math.max(u, v)});
            } else if (v != parent) {
                low[u] = Math.min(low[u], num[v]);
            }
        }
    }

    public static void main(String[] args) throws IOException {
        in.whitespaceChars('(', ')');
        while (hasNext()) {
            int n = nextInt();
            adj = new ArrayList<>();
            for (int i = 0; i < n; i++) adj.add(new ArrayList<>());
            bridges = new ArrayList<>();
            num = new int[n];
            low = new int[n];
            timer = 0;
            for (int i = 0; i < n; i++) {
                int u = nextInt();
                for (int k = nextInt(); k > 0; k--) adj.get(u).add(nextInt());
            }
            for (int u = 0; u < n; u++) if (num[u] == 0) dfs(u, -1);
            bridges.sort((a, b) -> a[0] != b[0] ? a[0] - b[0] : a[1] - b[1]);
            System.out.println(bridges.size() + " critical links");
            for (int[] b : bridges) System.out.println(b[0] + " - " + b[1]);
            System.out.println();
        }
    }
}
