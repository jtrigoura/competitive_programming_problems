package practice.graphs;

import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;
import java.util.PriorityQueue;

/** An undirected weighted graph with Dijkstra's shortest path. */
public final class WeightedGraph {

    public static final long UNREACHABLE = Long.MAX_VALUE;

    private record Edge(int to, int weight) {}

    private record State(int node, long distance) {}

    private final List<List<Edge>> adjacency = new ArrayList<>();

    public WeightedGraph(int nodes) {
        for (int i = 0; i < nodes; i++) {
            adjacency.add(new ArrayList<>());
        }
    }

    public void connect(int a, int b, int weight) {
        adjacency.get(a).add(new Edge(b, weight));
        adjacency.get(b).add(new Edge(a, weight));
    }

    /** Shortest distance from start to end, or {@link #UNREACHABLE}. O((V + E) log V). */
    public long shortestPath(int start, int end) {
        long[] best = new long[adjacency.size()];
        Arrays.fill(best, UNREACHABLE);
        best[start] = 0;
        PriorityQueue<State> queue = new PriorityQueue<>((x, y) -> Long.compare(x.distance, y.distance));
        queue.add(new State(start, 0));
        while (!queue.isEmpty()) {
            State s = queue.poll();
            if (s.node == end) {
                return s.distance;
            }
            if (s.distance > best[s.node]) {
                continue;
            }
            for (Edge e : adjacency.get(s.node)) {
                long d = s.distance + e.weight;
                if (d < best[e.to]) {
                    best[e.to] = d;
                    queue.add(new State(e.to, d));
                }
            }
        }
        return UNREACHABLE;
    }
}
