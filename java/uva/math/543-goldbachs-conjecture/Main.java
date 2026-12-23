// UVa 543 - Goldbach's Conjecture
// Sieve the primes, then take the smallest odd prime a for which n - a is also prime.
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
        final int max = 1000000;
        boolean[] composite = new boolean[max + 1];
        for (int i = 2; i * i <= max; i++)
            if (!composite[i])
                for (int j = i * i; j <= max; j += i) composite[j] = true;
        StringBuilder out = new StringBuilder();
        int n;
        while (hasNext() && (n = nextInt()) != 0) {
            int a = 3;
            while (a <= n / 2 && (composite[a] || composite[n - a])) a += 2;
            if (a <= n / 2) out.append(n + " = " + a + " + " + (n - a) + "\n");
            else out.append("Goldbach's conjecture is wrong.\n");
        }
        System.out.print(out);
    }
}
