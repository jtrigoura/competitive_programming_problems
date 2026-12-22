package practice.graphs;

import java.util.ArrayDeque;
import java.util.Collection;
import java.util.HashMap;
import java.util.Map;
import java.util.Queue;

/** UVa 429, Word Transformation. Change one letter at a time, staying inside the dictionary. */
public final class WordTransformation {

    private WordTransformation() {}

    /** Number of steps from one word to another, or -1 when it cannot be done. */
    public static int steps(Collection<String> dictionary, String from, String to) {
        Map<String, Integer> distance = new HashMap<>();
        distance.put(from, 0);
        Queue<String> queue = new ArrayDeque<>();
        queue.add(from);
        while (!queue.isEmpty()) {
            String word = queue.remove();
            if (word.equals(to)) {
                return distance.get(word);
            }
            for (String next : dictionary) {
                if (!distance.containsKey(next) && differByOne(word, next)) {
                    distance.put(next, distance.get(word) + 1);
                    queue.add(next);
                }
            }
        }
        return -1;
    }

    private static boolean differByOne(String a, String b) {
        if (a.length() != b.length()) {
            return false;
        }
        int different = 0;
        for (int i = 0; i < a.length(); i++) {
            if (a.charAt(i) != b.charAt(i)) {
                different++;
            }
        }
        return different == 1;
    }
}
