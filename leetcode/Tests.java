import java.util.Arrays;

public class Tests {
    static int failures = 0;

    static void check(boolean condition, String name) {
        if (condition) return;
        System.out.println("FAILED " + name);
        failures++;
    }

    // Builds the list 1..size, removes a node, and returns what is left.
    static int[] removeNth(int size, int n) {
        ListNode head = null;
        for (int val = size; val >= 1; val--) head = new ListNode(val, head);
        head = RemoveNthFromEnd.removeNthFromEnd(head, n);
        int[] out = new int[size];
        int length = 0;
        for (; head != null; head = head.next) out[length++] = head.val;
        return Arrays.copyOf(out, length);
    }

    static long minEndBruteForce(int n, int x) {
        long value = x;
        while (--n > 0) {
            do value++;
            while ((value & x) != x);
        }
        return value;
    }

    public static void main(String[] args) {
        check(Arrays.equals(removeNth(5, 2), new int[] {1, 2, 3, 5}), "19: middle");
        check(Arrays.equals(removeNth(2, 2), new int[] {2}), "19: head");
        check(removeNth(1, 1).length == 0, "19: only node");

        MyQueue queue = new MyQueue();
        queue.push(1);
        queue.push(2);
        check(queue.peek() == 1 && queue.pop() == 1, "232: first in, first out");
        queue.push(3);
        check(queue.pop() == 2 && queue.pop() == 3 && queue.empty(), "232: push after pop");

        TreeNode four = new TreeNode(4, null, null), five = new TreeNode(5, null, null);
        TreeNode two = new TreeNode(2, four, five), three = new TreeNode(3, null, null);
        TreeNode one = new TreeNode(1, two, three);
        check(LowestCommonAncestor.lowestCommonAncestor(one, four, five) == two, "236: siblings");
        check(LowestCommonAncestor.lowestCommonAncestor(one, four, three) == one, "236: root");
        check(LowestCommonAncestor.lowestCommonAncestor(one, two, four) == two, "236: own ancestor");

        check(SubtreeOfAnotherTree.isSubtree(one, new TreeNode(2, four, five)), "572: subtree");
        check(!SubtreeOfAnotherTree.isSubtree(one, new TreeNode(2, four, null)), "572: partial match");

        int[][] image = {{1, 1, 1}, {1, 1, 0}, {1, 0, 1}};
        int[][] filled = {{2, 2, 2}, {2, 2, 0}, {2, 0, 1}};
        check(Arrays.deepEquals(FloodFill.floodFill(image, 1, 1, 2), filled), "733: fill");
        check(Arrays.deepEquals(FloodFill.floodFill(new int[][] {{0, 0}}, 0, 0, 0), new int[][] {{0, 0}}),
                "733: same color");

        check(DaysBetweenDates.daysBetweenDates("2019-06-29", "2019-06-30") == 1, "1360: next day");
        check(DaysBetweenDates.daysBetweenDates("2020-01-15", "2019-12-31") == 15, "1360: reversed");
        check(DaysBetweenDates.daysBetweenDates("2100-02-28", "2100-03-01") == 1, "1360: not a leap year");
        check(DaysBetweenDates.daysBetweenDates("2000-02-28", "2000-03-01") == 2, "1360: leap year");

        for (int x = 1; x <= 40; x++)
            for (int n = 1; n <= 40; n++)
                check(MinimumArrayEnd.minEnd(n, x) == minEndBruteForce(n, x), "3133: n=" + n + " x=" + x);

        System.out.println(failures == 0 ? "All tests passed" : "Some tests failed");
        System.exit(failures == 0 ? 0 : 1);
    }
}
