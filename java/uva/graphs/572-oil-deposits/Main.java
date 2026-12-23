// UVa 572 - Oil Deposits
// Flood fill in eight directions, counting how many times a new fill starts.
import java.util.*;

public class Main {
    static int rows, cols;
    static char[][] grid;

    static void fill(int r, int c) {
        if (r < 0 || r >= rows || c < 0 || c >= cols || grid[r][c] != '@') return;
        grid[r][c] = '*';
        for (int dr = -1; dr <= 1; dr++)
            for (int dc = -1; dc <= 1; dc++) fill(r + dr, c + dc);
    }

    public static void main(String[] args) {
        Scanner in = new Scanner(System.in);
        while (in.hasNext()) {
            rows = in.nextInt();
            cols = in.nextInt();
            if (rows == 0) break;
            grid = new char[rows][];
            for (int r = 0; r < rows; r++) grid[r] = in.next().toCharArray();
            int deposits = 0;
            for (int r = 0; r < rows; r++) {
                for (int c = 0; c < cols; c++) {
                    if (grid[r][c] == '@') {
                        deposits++;
                        fill(r, c);
                    }
                }
            }
            System.out.println(deposits);
        }
    }
}
