package practice.dp;

import java.util.Arrays;
import java.util.BitSet;

/** UVa 10664, Luggage. Can the bags be split into two boots of equal weight? */
public final class Luggage {

    private Luggage() {}

    public static boolean canSplit(int... weights) {
        int total = Arrays.stream(weights).sum();
        if (total % 2 != 0) {
            return false;
        }
        int half = total / 2;
        BitSet reachable = new BitSet(half + 1);
        reachable.set(0);
        for (int w : weights) {
            // Go downwards so each bag is used at most once.
            for (int s = half; s >= w; s--) {
                if (reachable.get(s - w)) {
                    reachable.set(s);
                }
            }
        }
        return reachable.get(half);
    }
}
