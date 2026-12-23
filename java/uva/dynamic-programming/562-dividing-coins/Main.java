// UVa 562 - Dividing Coins
// Subset sum. Find the reachable total closest to half of the money.
import java.io.*;

public class Main {
    static final StreamTokenizer in = new StreamTokenizer(new BufferedReader(new InputStreamReader(System.in)));

    static int nextInt() throws IOException {
        in.nextToken();
        return (int) in.nval;
    }

    public static void main(String[] args) throws IOException {
        int tests = nextInt();
        while (tests-- > 0) {
            int m = nextInt(), total = 0;
            boolean[] reach = new boolean[50001];
            reach[0] = true;
            while (m-- > 0) {
                int c = nextInt();
                for (int v = total; v >= 0; v--)
                    if (reach[v]) reach[v + c] = true;
                total += c;
            }
            int half = total / 2;
            while (!reach[half]) half--;
            System.out.println(total - 2 * half);
        }
    }
}
