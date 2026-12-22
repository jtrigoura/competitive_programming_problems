package practice.misc;

/** UVa 11742, Social Constraints. Counts seatings that satisfy every rule, by backtracking. */
public final class SocialConstraints {

    /**
     * A rule about two people. A positive distance means "at most this far apart". A negative one
     * means "at least this far apart".
     */
    public record Rule(int a, int b, int distance) {}

    private final Rule[] rules;
    private final int[] seat;

    private SocialConstraints(int people, Rule[] rules) {
        this.rules = rules;
        this.seat = new int[people];
    }

    public static int countSeatings(int people, Rule... rules) {
        return new SocialConstraints(people, rules).place(0, 0);
    }

    private int place(int person, int taken) {
        if (person == seat.length) {
            return 1;
        }
        int count = 0;
        for (int s = 0; s < seat.length; s++) {
            if ((taken & (1 << s)) == 0) {
                seat[person] = s;
                if (allowed(person)) {
                    count += place(person + 1, taken | (1 << s));
                }
            }
        }
        return count;
    }

    /** Checks the rules that this person completes. */
    private boolean allowed(int person) {
        for (Rule r : rules) {
            if (Math.max(r.a, r.b) == person) {
                int gap = Math.abs(seat[r.a] - seat[r.b]);
                if (r.distance > 0 ? gap > r.distance : gap < -r.distance) {
                    return false;
                }
            }
        }
        return true;
    }
}
