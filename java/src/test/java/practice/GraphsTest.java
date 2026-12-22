package practice;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertNull;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.List;
import org.junit.jupiter.api.Test;
import practice.graphs.BridgesAndTunnels;
import practice.graphs.DisjointSet;
import practice.graphs.ForwardingEmails;
import practice.graphs.GridRegions;
import practice.graphs.KnightMoves;
import practice.graphs.MinimumSpanningTree;
import practice.graphs.NumberMaze;
import practice.graphs.WeightedGraph;
import practice.graphs.WordTransformation;

class GraphsTest {

    @Test
    void dijkstra() {
        WeightedGraph g = new WeightedGraph(4);
        g.connect(0, 1, 100);
        g.connect(0, 2, 20);
        g.connect(2, 1, 30);
        assertEquals(50, g.shortestPath(0, 1));
        assertEquals(WeightedGraph.UNREACHABLE, g.shortestPath(0, 3));
    }

    @Test
    void bridgesPreferIndoorsThenTotalTime() {
        BridgesAndTunnels b = new BridgesAndTunnels(4);
        b.connect(0, 1, 5, false);
        b.connect(0, 2, 40, true);
        b.connect(2, 1, 40, true);
        assertEquals(new BridgesAndTunnels.Cost(0, 80), b.solve(0, 1));
        assertNull(b.solve(0, 3));
    }

    @Test
    void numberMaze() {
        assertEquals(24, NumberMaze.cheapestPath(new int[][] {
            {0, 3, 1, 2, 9}, {7, 3, 4, 9, 9}, {1, 7, 5, 5, 3}, {2, 3, 4, 2, 5}}));
        assertEquals(15, NumberMaze.cheapestPath(new int[][] {{0, 1, 2, 3, 4, 5}}));
    }

    @Test
    void knightMoves() {
        assertEquals(2, KnightMoves.moves("e2", "e4"));
        assertEquals(6, KnightMoves.moves("a1", "h8"));
        assertEquals(0, KnightMoves.moves("f6", "f6"));
    }

    @Test
    void wordTransformation() {
        List<String> words = List.of("dip", "lip", "mad", "map", "maple", "may", "pad", "pip",
                "pod", "pop", "sap", "sip", "slice", "slick", "spice", "stick", "stock");
        assertEquals(4, WordTransformation.steps(words, "spice", "stock"));
        assertEquals(3, WordTransformation.steps(words, "may", "pod"));
        assertEquals(-1, WordTransformation.steps(words, "maple", "dip"));
    }

    @Test
    void disjointSetAndKruskal() {
        DisjointSet s = new DisjointSet(3);
        assertTrue(s.union(0, 1));
        assertFalse(s.union(1, 0));
        assertEquals(6, MinimumSpanningTree.weight(4, List.of(
                new MinimumSpanningTree.Edge(0, 1, 1), new MinimumSpanningTree.Edge(1, 2, 2),
                new MinimumSpanningTree.Edge(0, 2, 9), new MinimumSpanningTree.Edge(2, 3, 3))));
    }

    @Test
    void forwardingEmails() {
        assertEquals(0, ForwardingEmails.bestStart(new int[] {1, 2, 0}));
        assertEquals(3, ForwardingEmails.bestStart(new int[] {1, 0, 1, 2}));
    }

    @Test
    void floodFill() {
        assertEquals(2, GridRegions.shipsAfloat(grid("x...", "..x.", "@.@.", "....")));
        // The two 'l' columns touch across the edge of the map, so they are one continent.
        assertEquals(2, GridRegions.largestOtherContinent(grid("lwwl", "wwww", "wllw"), 0, 0));
    }

    private static char[][] grid(String... rows) {
        char[][] g = new char[rows.length][];
        for (int i = 0; i < rows.length; i++) {
            g[i] = rows[i].toCharArray();
        }
        return g;
    }
}
