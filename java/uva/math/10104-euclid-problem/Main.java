// UVa 10104 - Euclid Problem
// Extended Euclid, which already gives the pair with the smallest |X| + |Y|.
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

    /** Returns {x, y, d} with a * x + b * y = d = gcd(a, b). */
    static int[] extendedGcd(int a, int b) {
        if (b == 0) return new int[] {1, 0, a};
        int[] r = extendedGcd(b, a % b);
        return new int[] {r[1], r[0] - a / b * r[1], r[2]};
    }

    public static void main(String[] args) throws IOException {
        while (hasNext()) {
            int a = nextInt(), b = nextInt();
            int[] r = extendedGcd(a, b);
            System.out.println(r[0] + " " + r[1] + " " + r[2]);
        }
    }
}
