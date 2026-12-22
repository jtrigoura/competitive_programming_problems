// UVa 10038 - Jolly Jumpers
// Mark every absolute difference in a boolean table, then check that 1..n-1 all appear.
import java.io.*;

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
            int n = nextInt();
            boolean[] seen = new boolean[n + 1];
            int prev = nextInt();
            for (int i = 1; i < n; i++) {
                int cur = nextInt();
                int d = Math.abs(cur - prev);
                if (d < n) seen[d] = true;
                prev = cur;
            }
            boolean jolly = true;
            for (int d = 1; d < n; d++) jolly &= seen[d];
            System.out.println(jolly ? "Jolly" : "Not jolly");
        }
    }
}
