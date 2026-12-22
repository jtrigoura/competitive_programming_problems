// UVa 10080 - Gopher II
// Bipartite matching between gophers and the holes they can reach in time, with augmenting paths.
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

    static double nextDouble() throws IOException {
        in.nextToken();
        return in.nval;
    }

    static boolean[][] reach;
    static int[] owner;
    static boolean[] tried;

    static boolean augment(int g) {
        for (int h = 0; h < owner.length; h++) {
            if (!reach[g][h] || tried[h]) continue;
            tried[h] = true;
            if (owner[h] < 0 || augment(owner[h])) {
                owner[h] = g;
                return true;
            }
        }
        return false;
    }

    static double[][] readPoints(int count) throws IOException {
        double[][] points = new double[count][2];
        for (double[] p : points) {
            p[0] = nextDouble();
            p[1] = nextDouble();
        }
        return points;
    }

    public static void main(String[] args) throws IOException {
        while (hasNext()) {
            int n = nextInt(), m = nextInt(), s = nextInt(), v = nextInt();
            double[][] gopher = readPoints(n), hole = readPoints(m);
            reach = new boolean[n][m];
            for (int i = 0; i < n; i++)
                for (int j = 0; j < m; j++)
                    reach[i][j] = Math.hypot(gopher[i][0] - hole[j][0], gopher[i][1] - hole[j][1]) <= s * v + 1e-9;
            owner = new int[m];
            Arrays.fill(owner, -1);
            int vulnerable = n;
            for (int i = 0; i < n; i++) {
                tried = new boolean[m];
                if (augment(i)) vulnerable--;
            }
            System.out.println(vulnerable);
        }
    }
}
