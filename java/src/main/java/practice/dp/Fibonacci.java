package practice.dp;

import java.math.BigInteger;

/** Large Fibonacci numbers by fast doubling, which needs O(log n) steps. */
public final class Fibonacci {

    private Fibonacci() {}

    public static BigInteger fib(int n) {
        if (n < 0) {
            throw new IllegalArgumentException("n must not be negative");
        }
        BigInteger a = BigInteger.ZERO; // F(k)
        BigInteger b = BigInteger.ONE;  // F(k + 1)
        for (int bit = Integer.highestOneBit(n); bit > 0; bit >>= 1) {
            BigInteger even = a.multiply(b.shiftLeft(1).subtract(a));
            BigInteger odd = a.multiply(a).add(b.multiply(b));
            boolean set = (n & bit) != 0;
            a = set ? odd : even;
            b = set ? even.add(odd) : odd;
        }
        return a;
    }
}
