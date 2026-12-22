// UVa 10229 - Modular Fibonacci
// Raise the Fibonacci matrix to the n-th power, with every product taken modulo 2^m.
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

    static long[][] multiply(long[][] a, long[][] b, long mod) {
        long[][] c = new long[2][2];
        for (int i = 0; i < 2; i++)
            for (int j = 0; j < 2; j++) c[i][j] = (a[i][0] * b[0][j] + a[i][1] * b[1][j]) % mod;
        return c;
    }

    public static void main(String[] args) throws IOException {
        while (hasNext()) {
            int n = nextInt();
            long mod = 1L << nextInt();
            long[][] result = {{1, 0}, {0, 1}}, base = {{1, 1}, {1, 0}};
            for (; n > 0; n /= 2) {
                if ((n & 1) == 1) result = multiply(result, base, mod);
                base = multiply(base, base, mod);
            }
            System.out.println(result[0][1] % mod);
        }
    }
}
