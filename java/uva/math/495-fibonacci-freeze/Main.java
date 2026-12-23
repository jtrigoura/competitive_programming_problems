// UVa 495 - Fibonacci Freeze
// Precompute the first 5000 Fibonacci numbers with big integers. The C and C++ versions store 18
// digits per limb.
import java.io.*;
import java.math.BigInteger;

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
        BigInteger[] fib = new BigInteger[5001];
        fib[0] = BigInteger.ZERO;
        fib[1] = BigInteger.ONE;
        for (int i = 2; i <= 5000; i++) fib[i] = fib[i - 1].add(fib[i - 2]);
        while (hasNext()) {
            int n = nextInt();
            System.out.println("The Fibonacci number for " + n + " is " + fib[n]);
        }
    }
}
