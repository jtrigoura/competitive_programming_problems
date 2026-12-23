// UVa 11292 - The Dragon of Loowater
// Greedy. Sort both lists and give each head the shortest knight who can still cut it.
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
            int[] head = new int[n], knight = new int[m];
            for (int i = 0; i < n; i++) head[i] = nextInt();
            for (int i = 0; i < m; i++) knight[i] = nextInt();
            Arrays.sort(head);
            Arrays.sort(knight);
            long cost = 0;
            int done = 0;
            for (int i = 0; i < m && done < n; i++) {
                if (knight[i] >= head[done]) {
                    cost += knight[i];
                    done++;
                }
            }
            System.out.println(done == n ? String.valueOf(cost) : "Loowater is doomed!");
        }
    }
}
