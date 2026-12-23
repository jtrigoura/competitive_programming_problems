// UVa 11624 - Fire!
// Multi-source BFS for the fire, then BFS for Joe, who may only enter a cell before the fire
// does.
import java.io.*;
import java.util.*;

public class Main {
    static final int[] DR = {1, -1, 0, 0}, DC = {0, 0, 1, -1};

    public static void main(String[] args) throws IOException {
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        int tests = Integer.parseInt(br.readLine().trim());
        while (tests-- > 0) {
            StringTokenizer st = new StringTokenizer(br.readLine());
            int rows = Integer.parseInt(st.nextToken()), cols = Integer.parseInt(st.nextToken());
            final int inf = Integer.MAX_VALUE;
            String[] g = new String[rows];
            int[][] fire = new int[rows][cols], joe = new int[rows][cols];
            Deque<int[]> q = new ArrayDeque<>(), start = new ArrayDeque<>();
            for (int r = 0; r < rows; r++) {
                g[r] = br.readLine();
                Arrays.fill(fire[r], inf);
                Arrays.fill(joe[r], inf);
                for (int c = 0; c < cols; c++) {
                    if (g[r].charAt(c) == 'F') {
                        fire[r][c] = 0;
                        q.add(new int[] {r, c});
                    } else if (g[r].charAt(c) == 'J') {
                        joe[r][c] = 0;
                        start.add(new int[] {r, c});
                    }
                }
            }
            while (!q.isEmpty()) {
                int[] cur = q.poll();
                for (int d = 0; d < 4; d++) {
                    int nr = cur[0] + DR[d], nc = cur[1] + DC[d];
                    if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) continue;
                    if (g[nr].charAt(nc) == '#' || fire[nr][nc] != inf) continue;
                    fire[nr][nc] = fire[cur[0]][cur[1]] + 1;
                    q.add(new int[] {nr, nc});
                }
            }
            int answer = -1;
            while (!start.isEmpty() && answer < 0) {
                int[] cur = start.poll();
                int time = joe[cur[0]][cur[1]] + 1;
                for (int d = 0; d < 4; d++) {
                    int nr = cur[0] + DR[d], nc = cur[1] + DC[d];
                    if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) {
                        answer = time;
                        break;
                    }
                    if (g[nr].charAt(nc) == '#' || joe[nr][nc] != inf || time >= fire[nr][nc]) continue;
                    joe[nr][nc] = time;
                    start.add(new int[] {nr, nc});
                }
            }
            System.out.println(answer < 0 ? "IMPOSSIBLE" : String.valueOf(answer));
        }
    }
}
