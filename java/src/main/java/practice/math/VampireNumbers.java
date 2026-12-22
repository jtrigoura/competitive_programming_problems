package practice.math;

/** Finds numbers that are the product of two factors which together use exactly the same digits. */
public final class VampireNumbers {

    private VampireNumbers() {}

    public static boolean isVampire(int n) {
        for (int a = 2; (long) a * a <= n; a++) {
            if (n % a == 0 && digits(n) == digits(a) + digits(n / a)) {
                return true;
            }
        }
        return false;
    }

    /** The smallest vampire number that is at least n. */
    public static int nextVampire(int n) {
        while (!isVampire(n)) {
            n++;
        }
        return n;
    }

    /** Packs how often each digit occurs into 4 bits per digit. */
    private static long digits(int n) {
        long counts = 0;
        for (; n > 0; n /= 10) {
            counts += 1L << (4 * (n % 10));
        }
        return counts;
    }
}
