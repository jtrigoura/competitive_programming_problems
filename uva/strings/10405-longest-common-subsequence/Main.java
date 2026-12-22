// UVa 10405 - Longest Common Subsequence
// Classic LCS table. Lines are read whole because they may contain spaces or be empty.
import java.io.*;

public class Main {
    public static void main(String[] args) throws IOException {
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        String a, b;
        while ((a = br.readLine()) != null && (b = br.readLine()) != null) {
            int[][] dp = new int[a.length() + 1][b.length() + 1];
            for (int i = 1; i <= a.length(); i++)
                for (int j = 1; j <= b.length(); j++)
                    dp[i][j] = a.charAt(i - 1) == b.charAt(j - 1)
                            ? dp[i - 1][j - 1] + 1
                            : Math.max(dp[i - 1][j], dp[i][j - 1]);
            System.out.println(dp[a.length()][b.length()]);
        }
    }
}
