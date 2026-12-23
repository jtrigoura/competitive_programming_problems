// UVa 10298 - Power Strings
// The KMP failure function gives the smallest period. It counts only if it divides the length.
import java.io.*;

public class Main {
    public static void main(String[] args) throws IOException {
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        String line;
        while ((line = br.readLine()) != null && !line.equals(".")) {
            char[] s = line.toCharArray();
            int n = s.length;
            int[] fail = new int[n + 1];
            for (int i = 1, k = 0; i < n; i++) {
                while (k > 0 && s[i] != s[k]) k = fail[k];
                if (s[i] == s[k]) k++;
                fail[i + 1] = k;
            }
            int period = n - fail[n];
            System.out.println(n % period == 0 ? n / period : 1);
        }
    }
}
