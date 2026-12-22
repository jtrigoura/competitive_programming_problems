package practice.misc;

import java.time.LocalDate;
import java.time.format.DateTimeFormatter;
import java.util.Comparator;
import java.util.List;

/** Sort snakes by weight, then by date caught. From the FIU "Burn Your Brain" contest. */
public final class PythonSort {

    private static final DateTimeFormatter US_DATE = DateTimeFormatter.ofPattern("M/d/yyyy");

    /** A snake and the date it was caught, written as month/day/year. */
    public record Snake(int weight, String caught) {
        LocalDate date() {
            return LocalDate.parse(caught, US_DATE);
        }
    }

    private PythonSort() {}

    public static List<Snake> sort(List<Snake> snakes) {
        return snakes.stream()
                .sorted(Comparator.comparingInt(Snake::weight).thenComparing(Snake::date))
                .toList();
    }
}
