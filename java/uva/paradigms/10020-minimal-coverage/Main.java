// UVa 10020 - Minimal Coverage
// Greedy interval covering. From the current point, always take the reachable segment that ends
// furthest right.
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
        StringBuilder out = new StringBuilder();
        while (tests-- > 0) {
            int m = nextInt();
            List<int[]> seg = new ArrayList<>(), chosen = new ArrayList<>();
            while (true) {
                int l = nextInt(), r = nextInt();
                if (l == 0 && r == 0) break;
                seg.add(new int[] {l, r});
            }
            seg.sort((a, b) -> a[0] != b[0] ? Integer.compare(a[0], b[0]) : Integer.compare(a[1], b[1]));
            int i = 0, covered = 0;
            while (covered < m) {
                int[] best = null;
                int reach = covered;
                for (; i < seg.size() && seg.get(i)[0] <= covered; i++) {
                    if (seg.get(i)[1] > reach) {
                        best = seg.get(i);
                        reach = best[1];
                    }
                }
                if (best == null) break;
                chosen.add(best);
                covered = reach;
            }
            if (covered < m) chosen.clear();
            out.append(chosen.size()).append('\n');
            for (int[] s : chosen) out.append(s[0]).append(' ').append(s[1]).append('\n');
            if (tests > 0) out.append('\n');
        }
        System.out.print(out);
    }
}
