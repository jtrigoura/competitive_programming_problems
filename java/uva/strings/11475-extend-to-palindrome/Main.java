// UVa 11475 - Extend to Palindrome
// Use KMP to match the reversed string against the text. What matches at the end is the longest
// palindromic suffix.
import java.io.*;

public class Main {
    public static void main(String[] args) throws IOException {
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        StringBuilder out = new StringBuilder();
        String s;
        while ((s = br.readLine()) != null) {
            s = s.trim();
            if (s.isEmpty()) continue;
            int n = s.length();
            String p = new StringBuilder(s).reverse().toString();
            int[] fail = new int[n + 1];
            for (int i = 1, k = 0; i < n; i++) {
                while (k > 0 && p.charAt(i) != p.charAt(k)) k = fail[k];
                if (p.charAt(i) == p.charAt(k)) k++;
                fail[i + 1] = k;
            }
            int k = 0;
            for (int i = 0; i < n; i++) {
                while (k > 0 && s.charAt(i) != p.charAt(k)) k = fail[k];
                if (s.charAt(i) == p.charAt(k)) k++;
            }
            out.append(s).append(p, k, n).append('\n');
        }
        System.out.print(out);
    }
}
