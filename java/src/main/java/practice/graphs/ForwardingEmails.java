package practice.graphs;

/**
 * UVa 12442, Forwarding Emails. Everyone forwards to exactly one person, so the graph is made of
 * cycles with tails. Walking each chain once gives O(n).
 */
public final class ForwardingEmails {

    private ForwardingEmails() {}

    /** {@code next[i]} is who person i forwards to. Returns the index of the best first person. */
    public static int bestStart(int[] next) {
        int n = next.length;
        int[] reach = new int[n];
        int[] seenAt = new int[n];
        int[] path = new int[n];
        for (int start = 0; start < n; start++) {
            int length = 0;
            int node = start;
            while (reach[node] == 0 && seenAt[node] == 0) {
                path[length++] = node;
                seenAt[node] = length;
                node = next[node];
            }
            int tail = length;
            if (reach[node] == 0) {
                int cycleStart = seenAt[node] - 1;
                for (int i = cycleStart; i < length; i++) {
                    reach[path[i]] = length - cycleStart;
                }
                tail = cycleStart;
            }
            for (int i = tail - 1; i >= 0; i--) {
                reach[path[i]] = reach[next[path[i]]] + 1;
            }
        }
        int best = 0;
        for (int i = 1; i < n; i++) {
            if (reach[i] > reach[best]) {
                best = i;
            }
        }
        return best;
    }
}
