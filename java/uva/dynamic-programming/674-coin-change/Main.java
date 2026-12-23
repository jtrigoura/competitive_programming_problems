// UVa 674 - Coin Change
// Count the ways with an unbounded knapsack, one coin type at a time.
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
        final int max = 7489;
        int[] ways = new int[max + 1];
        ways[0] = 1;
        for (int coin : new int[] {1, 5, 10, 25, 50})
            for (int v = coin; v <= max; v++) ways[v] += ways[v - coin];
        while (hasNext()) System.out.println(ways[nextInt()]);
    }
}
