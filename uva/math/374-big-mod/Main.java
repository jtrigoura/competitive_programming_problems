// UVa 374 - Big Mod
// Modular exponentiation by repeated squaring.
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
            long b = nextInt(), p = nextInt(), m = nextInt();
            long result = 1 % m;
            for (b %= m; p > 0; p /= 2) {
                if ((p & 1) == 1) result = result * b % m;
                b = b * b % m;
            }
            System.out.println(result);
        }
    }
}
