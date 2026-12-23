// UVa 750 - 8 Queens Chess Problem
// Backtracking one column at a time, skipping any branch that ignores the fixed queen.
import java.io.*;

public class Main {
    static final StreamTokenizer in = new StreamTokenizer(new BufferedReader(new InputStreamReader(System.in)));

    static int nextInt() throws IOException {
        in.nextToken();
        return (int) in.nval;
    }

    static final int[] row = new int[9];
    static int fixedRow, fixedCol, found;

    static boolean safe(int r, int c) {
        for (int p = 1; p < c; p++)
            if (row[p] == r || Math.abs(row[p] - r) == c - p) return false;
        return true;
    }

    static void place(int c) {
        if (c == 9) {
            StringBuilder sb = new StringBuilder(String.format("%2d     ", ++found));
            for (int i = 1; i <= 8; i++) sb.append(' ').append(row[i]);
            System.out.println(sb);
            return;
        }
        for (int r = 1; r <= 8; r++) {
            if (c == fixedCol && r != fixedRow) continue;
            if (safe(r, c)) {
                row[c] = r;
                place(c + 1);
            }
        }
    }

    public static void main(String[] args) throws IOException {
        int tests = nextInt();
        while (tests-- > 0) {
            fixedRow = nextInt();
            fixedCol = nextInt();
            found = 0;
            System.out.println("SOLN       COLUMN");
            System.out.println(" #      1 2 3 4 5 6 7 8\n");
            place(1);
            if (tests > 0) System.out.println();
        }
    }
}
