// UVa 410 - Station Balance
// Greedy. Pad with empty specimens up to 2C, sort by mass, then pair the lightest with the
// heaviest.
import java.io.*;
import java.util.*;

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
        int tc = 0;
        while (hasNext()) {
            int c = nextInt(), s = nextInt();
            int[] mass = new int[2 * c];
            Integer[] order = new Integer[2 * c];
            double total = 0;
            for (int i = 0; i < 2 * c; i++) {
                if (i < s) mass[i] = nextInt();
                order[i] = i;
                total += mass[i];
            }
            Arrays.sort(order, (x, y) -> mass[x] != mass[y] ? mass[x] - mass[y] : x - y);
            int[][] chambers = new int[c][];
            for (int i = 0; i < c; i++) {
                int x = order[i], y = order[2 * c - 1 - i];
                chambers[i] = new int[] {Math.min(x, y), Math.max(x, y)};
            }
            Arrays.sort(chambers, (x, y) -> x[0] - y[0]);

            StringBuilder out = new StringBuilder("Set #" + ++tc + "\n");
            double avg = total / c, imbalance = 0;
            for (int i = 0; i < c; i++) {
                int x = chambers[i][0], y = chambers[i][1];
                out.append(" ").append(i).append(":");
                if (x < s) out.append(" ").append(mass[x]);
                if (y < s) out.append(" ").append(mass[y]);
                out.append("\n");
                imbalance += Math.abs(mass[x] + mass[y] - avg);
            }
            out.append(String.format("IMBALANCE = %.5f\n", imbalance));
            System.out.println(out);
        }
    }
}
