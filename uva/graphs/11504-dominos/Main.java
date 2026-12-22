// UVa 11504 - Dominos
// Order the tiles by DFS finish time, then knock them over from the last finished to the first.
// Every new start is a source component.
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
            int[] head = new int[n + 1], to = new int[m], link = new int[m];
            Arrays.fill(head, -1);
            for (int e = 0; e < m; e++) {
                int x = nextInt();
                to[e] = nextInt();
                link[e] = head[x];
                head[x] = e;
            }
            int[] order = new int[n], stack = new int[n + 1], edge = head.clone();
            boolean[] seen = new boolean[n + 1];
            int done = 0;
            for (int s = 1; s <= n; s++) {
                if (seen[s]) continue;
                int top = 0;
                stack[top++] = s;
                seen[s] = true;
                while (top > 0) {
                    int u = stack[top - 1], e = edge[u];
                    if (e == -1) {
                        order[done++] = u;
                        top--;
                        continue;
                    }
                    edge[u] = link[e];
                    if (!seen[to[e]]) {
                        seen[to[e]] = true;
                        stack[top++] = to[e];
                    }
                }
            }
            Arrays.fill(seen, false);
            int pushes = 0;
            for (int i = n - 1; i >= 0; i--) {
                if (seen[order[i]]) continue;
                pushes++;
                int top = 0;
                stack[top++] = order[i];
                seen[order[i]] = true;
                while (top > 0) {
                    int u = stack[--top];
                    for (int e = head[u]; e != -1; e = link[e]) {
                        if (!seen[to[e]]) {
                            seen[to[e]] = true;
                            stack[top++] = to[e];
                        }
                    }
                }
            }
            System.out.println(pushes);
        }
    }
}
