// UVa 12532 - Interval Product
// Only the sign matters, so keep a segment tree of -1, 0 and 1 with products in the inner nodes.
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
            int n = nextInt(), k = nextInt();
            int[] t = new int[2 * n];
            for (int i = 0; i < n; i++) t[n + i] = Integer.signum(nextInt());
            for (int i = n - 1; i > 0; i--) t[i] = t[2 * i] * t[2 * i + 1];
            StringBuilder out = new StringBuilder();
            while (k-- > 0) {
                in.nextToken();
                char c = in.sval.charAt(0);
                int a = nextInt(), b = nextInt();
                if (c == 'C') {
                    int p = a - 1 + n;
                    t[p] = Integer.signum(b);
                    for (p /= 2; p >= 1; p /= 2) t[p] = t[2 * p] * t[2 * p + 1];
                } else {
                    int res = 1;
                    for (int l = a - 1 + n, r = b + n; l < r; l /= 2, r /= 2) {
                        if ((l & 1) == 1) res *= t[l++];
                        if ((r & 1) == 1) res *= t[--r];
                    }
                    out.append(res > 0 ? '+' : res < 0 ? '-' : '0');
                }
            }
            System.out.println(out);
        }
    }
}
