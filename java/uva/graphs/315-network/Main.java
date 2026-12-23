// UVa 315 - Network
// Count articulation points with Tarjan's low-link values.
import java.io.*;
import java.util.*;

public class Main {
    static List<List<Integer>> adj;
    static int[] num, low;
    static boolean[] critical;
    static int timer;

    static void dfs(int u, int parent) {
        num[u] = low[u] = ++timer;
        int children = 0;
        for (int v : adj.get(u)) {
            if (num[v] == 0) {
                children++;
                dfs(v, u);
                low[u] = Math.min(low[u], low[v]);
                if (parent != 0 && low[v] >= num[u]) critical[u] = true;
            } else if (v != parent) {
                low[u] = Math.min(low[u], num[v]);
            }
        }
        if (parent == 0 && children > 1) critical[u] = true;
    }

    public static void main(String[] args) throws IOException {
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        String line;
        while ((line = br.readLine()) != null) {
            int n = Integer.parseInt(line.trim());
            if (n == 0) break;
            adj = new ArrayList<>();
            for (int i = 0; i <= n; i++) adj.add(new ArrayList<>());
            num = new int[n + 1];
            low = new int[n + 1];
            critical = new boolean[n + 1];
            timer = 0;
            while ((line = br.readLine()) != null) {
                StringTokenizer st = new StringTokenizer(line);
                int u = st.hasMoreTokens() ? Integer.parseInt(st.nextToken()) : 0;
                if (u == 0) break;
                while (st.hasMoreTokens()) {
                    int v = Integer.parseInt(st.nextToken());
                    adj.get(u).add(v);
                    adj.get(v).add(u);
                }
            }
            int count = 0;
            for (int u = 1; u <= n; u++) if (num[u] == 0) dfs(u, 0);
            for (boolean c : critical) if (c) count++;
            System.out.println(count);
        }
    }
}
