package practice.math;

/** UVa 369, Combinations. n choose k without overflowing on the way. */
public final class Combinations {

    private Combinations() {}

    public static long choose(int n, int k) {
        k = Math.min(k, n - k);
        long result = 1;
        for (int i = 1; i <= k; i++) {
            // result * (n - k + i) is always divisible by i at this point.
            result = Math.multiplyExact(result, n - k + i) / i;
        }
        return result;
    }
}
