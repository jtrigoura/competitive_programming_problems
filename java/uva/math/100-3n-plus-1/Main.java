// UVa 100 - The 3n + 1 problem
// Simulate each number in the range and remember the cycle lengths already computed.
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

    static final int MAX = 1000000;
    static final int[] memo = new int[MAX];

    static int cycle(long n) {
        if (n == 1) return 1;
        if (n < MAX && memo[(int) n] != 0) return memo[(int) n];
        int len = 1 + cycle(n % 2 == 1 ? 3 * n + 1 : n / 2);
        if (n < MAX) memo[(int) n] = len;
        return len;
    }

    public static void main(String[] args) throws IOException {
        while (hasNext()) {
            int i = nextInt(), j = nextInt(), best = 0;
            for (int n = Math.min(i, j); n <= Math.max(i, j); n++) best = Math.max(best, cycle(n));
            System.out.println(i + " " + j + " " + best);
        }
    }
}
