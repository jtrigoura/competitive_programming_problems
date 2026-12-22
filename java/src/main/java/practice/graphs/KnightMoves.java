package practice.graphs;

import java.util.ArrayDeque;
import java.util.Arrays;
import java.util.Queue;
import java.util.Scanner;

/** UVa 439, Knight Moves. Breadth-first search on a chessboard. */
public final class KnightMoves {

    private static final int[][] JUMPS =
            {{1, 2}, {2, 1}, {2, -1}, {1, -2}, {-1, -2}, {-2, -1}, {-2, 1}, {-1, 2}};

    private KnightMoves() {}

    /** Fewest knight moves between two squares such as "e2" and "e4". */
    public static int moves(String from, String to) {
        int start = square(from);
        int goal = square(to);
        int[] distance = new int[64];
        Arrays.fill(distance, -1);
        distance[start] = 0;
        Queue<Integer> queue = new ArrayDeque<>();
        queue.add(start);
        while (distance[goal] < 0) {
            int s = queue.remove();
            for (int[] j : JUMPS) {
                int file = s % 8 + j[0];
                int rank = s / 8 + j[1];
                if (file >= 0 && file < 8 && rank >= 0 && rank < 8 && distance[rank * 8 + file] < 0) {
                    distance[rank * 8 + file] = distance[s] + 1;
                    queue.add(rank * 8 + file);
                }
            }
        }
        return distance[goal];
    }

    private static int square(String name) {
        return (name.charAt(1) - '1') * 8 + name.charAt(0) - 'a';
    }

    public static void main(String[] args) {
        Scanner in = new Scanner(System.in);
        while (in.hasNext()) {
            String a = in.next();
            String b = in.next();
            System.out.println("To get from " + a + " to " + b + " takes " + moves(a, b) + " knight moves.");
        }
    }
}
