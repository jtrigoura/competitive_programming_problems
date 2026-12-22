package practice.math;

import java.util.Comparator;
import java.util.stream.Collectors;

/**
 * Codeforces 515C, Drazil and Factorial. Find the largest number with no 0 or 1 digits whose
 * digit factorials multiply to the same value.
 */
public final class DrazilFactorial {

    private static final String[] SPLIT = {"", "", "2", "3", "322", "5", "53", "7", "7222", "7332"};

    private DrazilFactorial() {}

    public static String largest(String digits) {
        return digits.chars()
                .mapToObj(c -> SPLIT[c - '0'])
                .flatMap(s -> s.chars().mapToObj(c -> (char) c))
                .sorted(Comparator.reverseOrder())
                .map(String::valueOf)
                .collect(Collectors.joining());
    }
}
