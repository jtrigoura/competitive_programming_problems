// UVa 11402 - Ahoy, Pirates!
// Segment tree with lazy propagation. Pending operations are 0 = none, 1 = set, 2 = clear, 3 =
// flip.
import java.io.*;
import java.util.*;

public class Main {
    static final int[] sum = new int[1 << 21];
    static final byte[] lazy = new byte[1 << 21];
    static StringBuilder land;
    static BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
    static StringTokenizer tok = new StringTokenizer("");

    static String next() throws IOException {
        while (!tok.hasMoreTokens()) tok = new StringTokenizer(br.readLine());
        return tok.nextToken();
    }

    static int nextInt() throws IOException {
        return Integer.parseInt(next());
    }

    static void apply(int node, int len, int op) {
        if (op == 1) {
            sum[node] = len;
            lazy[node] = 1;
        } else if (op == 2) {
            sum[node] = 0;
            lazy[node] = 2;
        } else if (op == 3) {
            sum[node] = len - sum[node];
            lazy[node] = (byte) (3 - lazy[node]);
        }
    }

    static void push(int node, int l, int r) {
        if (l == r || lazy[node] == 0) return;
        int m = (l + r) / 2;
        apply(2 * node, m - l + 1, lazy[node]);
        apply(2 * node + 1, r - m, lazy[node]);
        lazy[node] = 0;
    }

    static void build(int node, int l, int r) {
        lazy[node] = 0;
        if (l == r) {
            sum[node] = land.charAt(l) - '0';
            return;
        }
        int m = (l + r) / 2;
        build(2 * node, l, m);
        build(2 * node + 1, m + 1, r);
        sum[node] = sum[2 * node] + sum[2 * node + 1];
    }

    static void update(int node, int l, int r, int a, int b, int op) {
        if (b < l || r < a) return;
        if (a <= l && r <= b) {
            apply(node, r - l + 1, op);
            return;
        }
        push(node, l, r);
        int m = (l + r) / 2;
        update(2 * node, l, m, a, b, op);
        update(2 * node + 1, m + 1, r, a, b, op);
        sum[node] = sum[2 * node] + sum[2 * node + 1];
    }

    static int query(int node, int l, int r, int a, int b) {
        if (b < l || r < a) return 0;
        if (a <= l && r <= b) return sum[node];
        push(node, l, r);
        int m = (l + r) / 2;
        return query(2 * node, l, m, a, b) + query(2 * node + 1, m + 1, r, a, b);
    }

    public static void main(String[] args) throws IOException {
        int tests = nextInt();
        StringBuilder out = new StringBuilder();
        for (int tc = 1; tc <= tests; tc++) {
            land = new StringBuilder();
            for (int m = nextInt(); m > 0; m--) {
                int times = nextInt();
                String s = next();
                while (times-- > 0) land.append(s);
            }
            int n = land.length(), asked = 0;
            build(1, 0, n - 1);
            out.append("Case ").append(tc).append(":\n");
            for (int q = nextInt(); q > 0; q--) {
                char c = next().charAt(0);
                int a = nextInt(), b = nextInt();
                if (c == 'S') {
                    asked++;
                    out.append("Q").append(asked).append(": ").append(query(1, 0, n - 1, a, b)).append("\n");
                } else {
                    update(1, 0, n - 1, a, b, c == 'F' ? 1 : c == 'E' ? 2 : 3);
                }
            }
        }
        System.out.print(out);
    }
}
