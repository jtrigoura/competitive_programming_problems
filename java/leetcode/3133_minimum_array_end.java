class MinimumArrayEnd {
    // Every element must contain the bits of x. Counting up in the zero bits of x gives the
    // smallest increasing array, so write n - 1 into those bits.
    static long minEnd(int n, int x) {
        long result = x;
        long remaining = n - 1;
        for (long bit = 1; remaining > 0; bit <<= 1) {
            if ((x & bit) != 0) continue;
            if ((remaining & 1) != 0) result |= bit;
            remaining >>= 1;
        }
        return result;
    }
}
