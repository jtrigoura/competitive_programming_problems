// UVa 455 - Periodic Strings
// Try each period that divides the length, from the shortest up.
import java.util.*;

public class Main {
    public static void main(String[] args) {
        Scanner in = new Scanner(System.in);
        int tests = in.nextInt();
        while (tests-- > 0) {
            String s = in.next();
            int n = s.length(), period = 1;
            for (; period < n; period++)
                if (n % period == 0 && s.startsWith(s.substring(period))) break;
            System.out.println(period);
            if (tests > 0) System.out.println();
        }
    }
}
