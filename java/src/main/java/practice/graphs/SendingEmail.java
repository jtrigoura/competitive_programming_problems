package practice.graphs;

import java.util.Scanner;

/** UVa 10986, Sending email. Dijkstra on an undirected graph. */
public final class SendingEmail {

    private SendingEmail() {}

    public static void main(String[] args) {
        Scanner in = new Scanner(System.in);
        int cases = in.nextInt();
        for (int c = 1; c <= cases; c++) {
            WeightedGraph graph = new WeightedGraph(in.nextInt());
            int edges = in.nextInt();
            int start = in.nextInt();
            int end = in.nextInt();
            for (int i = 0; i < edges; i++) {
                graph.connect(in.nextInt(), in.nextInt(), in.nextInt());
            }
            long d = graph.shortestPath(start, end);
            System.out.println("Case #" + c + ": " + (d == WeightedGraph.UNREACHABLE ? "unreachable" : d));
        }
    }
}
