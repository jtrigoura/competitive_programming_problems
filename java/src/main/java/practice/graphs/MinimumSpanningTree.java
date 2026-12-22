package practice.graphs;

import java.util.Comparator;
import java.util.List;

/** Kruskal's minimum spanning tree. */
public final class MinimumSpanningTree {

    /** A weighted edge. */
    public record Edge(int a, int b, int weight) {}

    private MinimumSpanningTree() {}

    /** Total weight of the minimum spanning tree (or forest). */
    public static long weight(int nodes, List<Edge> edges) {
        DisjointSet sets = new DisjointSet(nodes);
        long total = 0;
        for (Edge e : edges.stream().sorted(Comparator.comparingInt(Edge::weight)).toList()) {
            if (sets.union(e.a, e.b)) {
                total += e.weight;
            }
        }
        return total;
    }
}
