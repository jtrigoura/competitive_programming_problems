// UVa 481 - What Goes Up
// Longest increasing subsequence in O(n log n), with parent links to rebuild the one that ends
// last.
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
        int[] a = new int[1024], tail = new int[1024], parent = new int[1024];
        int n = 0, len = 0, last = -1;
        while (hasNext()) {
            if (n == a.length) {
                a = Arrays.copyOf(a, 2 * n);
                tail = Arrays.copyOf(tail, 2 * n);
                parent = Arrays.copyOf(parent, 2 * n);
            }
            a[n] = nextInt();
            int lo = 0, hi = len;  // first k with a[tail[k]] >= a[n]
            while (lo < hi) {
                int mid = (lo + hi) / 2;
                if (a[tail[mid]] < a[n]) lo = mid + 1;
                else hi = mid;
            }
            parent[n] = lo > 0 ? tail[lo - 1] : -1;
            tail[lo] = n;
            if (lo == len) len++;
            if (lo + 1 == len) last = n;
            n++;
        }
        Deque<Integer> seq = new ArrayDeque<>();
        for (int i = last; i != -1; i = parent[i]) seq.push(a[i]);
        StringBuilder out = new StringBuilder();
        out.append(len).append("\n-\n");
        for (int v : seq) out.append(v).append('\n');
        System.out.print(out);
    }
}
