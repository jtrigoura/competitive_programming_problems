package practice.math;

/** UVa 10018, Reverse and Add. Add a number to its reverse until it is a palindrome. */
public final class ReverseAndAdd {

    /** How many additions it took and the palindrome reached. */
    public record Result(int steps, long palindrome) {}

    private ReverseAndAdd() {}

    public static Result solve(long n) {
        int steps = 0;
        while (n != reverse(n)) {
            if (++steps > 1000) {
                throw new IllegalArgumentException("No palindrome after 1000 steps");
            }
            n = Math.addExact(n, reverse(n));
        }
        return new Result(steps, n);
    }

    static long reverse(long n) {
        long r = 0;
        for (; n > 0; n /= 10) {
            r = Math.addExact(Math.multiplyExact(r, 10), n % 10);
        }
        return r;
    }
}
