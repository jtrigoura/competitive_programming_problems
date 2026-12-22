package practice.misc;

import java.util.Arrays;

/** Short UVa starter problems. */
public final class WarmUps {

    private WarmUps() {}

    /** UVa 11172, Relational Operator. */
    public static String compare(int a, int b) {
        return a > b ? ">" : a < b ? "<" : "=";
    }

    /** UVa 11727, Cost Cutting. The middle of three salaries. */
    public static int middle(int a, int b, int c) {
        int[] s = {a, b, c};
        Arrays.sort(s);
        return s[1];
    }

    /** UVa 11498, Division of Nlogonia. Which quadrant a house falls in, measured from the border. */
    public static String quadrant(int dx, int dy) {
        if (dx == 0 || dy == 0) {
            return "divisa";
        }
        return (dy > 0 ? "N" : "S") + (dx > 0 ? "E" : "O");
    }

    /** UVa 573, The Snail. Climbs by day, slides by night, and tires by a fixed amount each day. */
    public static String snail(int height, int climb, int slide, int fatiguePercent) {
        double position = 0;
        double today = climb;
        double tired = climb * fatiguePercent / 100.0;
        for (int day = 1; ; day++) {
            position += Math.max(today, 0);
            if (position > height) {
                return "success on day " + day;
            }
            position -= slide;
            if (position < 0) {
                return "failure on day " + day;
            }
            today -= tired;
        }
    }

    /**
     * UVa 10114, Loansome Car Buyer. The first month in which the car is worth more than the debt.
     *
     * @param depreciation the rate for each month from month 0. The last one keeps applying.
     */
    public static int monthsUnderwater(int months, double down, double loan, double[] depreciation) {
        double payment = loan / months;
        double value = (down + loan) * (1 - depreciation[0]);
        double owed = loan;
        int month = 0;
        while (owed >= value) {
            month++;
            owed -= payment;
            value *= 1 - depreciation[Math.min(month, depreciation.length - 1)];
        }
        return month;
    }
}
