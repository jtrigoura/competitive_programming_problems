// UVa 11503 - Virtual Friends
// Union-find that keeps the size of each set, with a map from names to ids.
import java.io.*;
import java.util.*;

public class Main {
    static int[] parent, size;

    static int find(int x) {
        while (parent[x] != x) x = parent[x] = parent[parent[x]];
        return x;
    }

    static int id(Map<String, Integer> ids, String name) {
        Integer k = ids.get(name);
        if (k == null) {
            k = ids.size();
            ids.put(name, k);
            parent[k] = k;
            size[k] = 1;
        }
        return k;
    }

    public static void main(String[] args) throws IOException {
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        StringBuilder out = new StringBuilder();
        int tests = Integer.parseInt(br.readLine().trim());
        while (tests-- > 0) {
            int f = Integer.parseInt(br.readLine().trim());
            parent = new int[2 * f];
            size = new int[2 * f];
            Map<String, Integer> ids = new HashMap<>();
            while (f-- > 0) {
                StringTokenizer st = new StringTokenizer(br.readLine());
                int x = find(id(ids, st.nextToken())), y = find(id(ids, st.nextToken()));
                if (x != y) {
                    if (size[x] < size[y]) {
                        int tmp = x;
                        x = y;
                        y = tmp;
                    }
                    parent[y] = x;
                    size[x] += size[y];
                }
                out.append(size[x]).append('\n');
            }
        }
        System.out.print(out);
    }
}
