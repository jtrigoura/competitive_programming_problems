package practice.math;

import java.util.ArrayList;
import java.util.List;

/** UVa 10976, Fractions Again?! Every way to write 1/k as 1/x + 1/y with x >= y. */
public final class UnitFractions {

    /** One solution. */
    public record Pair(int x, int y) {}

    private UnitFractions() {}

    public static List<Pair> split(int k) {
        List<Pair> pairs = new ArrayList<>();
        for (int y = k + 1; y <= 2 * k; y++) {
            if (k * y % (y - k) == 0) {
                pairs.add(new Pair(k * y / (y - k), y));
            }
        }
        return pairs;
    }
}
