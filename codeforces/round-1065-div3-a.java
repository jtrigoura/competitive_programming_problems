// Codeforces Round 1065 (Div. 3), problem A.
// Chickens have 2 legs and cows have 4. Count the ways to get n legs in total.
import java.util.Scanner;

class Main {
    public static void main(String[] args) {
        Scanner in = new Scanner(System.in);
        int t = in.nextInt();
        while (t-- > 0) {
            int n = in.nextInt();
            // Pick 0 to n / 4 cows. Chickens fill the rest if n is even.
            System.out.println(n % 2 != 0 ? 0 : n / 4 + 1);
        }
    }
}
