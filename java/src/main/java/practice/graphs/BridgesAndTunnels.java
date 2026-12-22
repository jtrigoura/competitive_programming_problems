package practice.graphs;

import java.util.ArrayList;
import java.util.Arrays;
import java.util.Comparator;
import java.util.List;
import java.util.PriorityQueue;

/**
 * Walk between two buildings spending as little time outside as possible, and break ties by the
 * shortest total time. Dijkstra with a (outside, total) pair as the distance.
 */
public final class BridgesAndTunnels {

    private record Edge(int to, int time, boolean indoors) {}

    /** The cost of a walk. */
    public record Cost(int outside, int total) implements Comparable<Cost> {
        @Override
        public int compareTo(Cost o) {
            return Comparator.comparingInt(Cost::outside).thenComparingInt(Cost::total).compare(this, o);
        }
    }

    private record State(int node, Cost cost) {}

    private final List<List<Edge>> adjacency = new ArrayList<>();

    public BridgesAndTunnels(int buildings) {
        for (int i = 0; i < buildings; i++) {
            adjacency.add(new ArrayList<>());
        }
    }

    public void connect(int a, int b, int time, boolean indoors) {
        adjacency.get(a).add(new Edge(b, time, indoors));
        adjacency.get(b).add(new Edge(a, time, indoors));
    }

    /** The best walk, or null when there is none. */
    public Cost solve(int start, int end) {
        Cost[] best = new Cost[adjacency.size()];
        Arrays.fill(best, new Cost(Integer.MAX_VALUE, Integer.MAX_VALUE));
        PriorityQueue<State> queue = new PriorityQueue<>(Comparator.comparing(State::cost));
        best[start] = new Cost(0, 0);
        queue.add(new State(start, best[start]));
        while (!queue.isEmpty()) {
            State s = queue.poll();
            if (s.node == end) {
                return s.cost;
            }
            if (s.cost.compareTo(best[s.node]) > 0) {
                continue;
            }
            for (Edge e : adjacency.get(s.node)) {
                Cost next = new Cost(s.cost.outside + (e.indoors ? 0 : e.time), s.cost.total + e.time);
                if (next.compareTo(best[e.to]) < 0) {
                    best[e.to] = next;
                    queue.add(new State(e.to, next));
                }
            }
        }
        return null;
    }
}
