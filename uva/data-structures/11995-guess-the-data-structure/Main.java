// UVa 11995 - I Can Guess the Data Structure!
// Run all three structures side by side and drop each one as soon as it returns the wrong
// element.
import java.io.*;
import java.util.*;

public class Main {
    static final StreamTokenizer in = new StreamTokenizer(new BufferedReader(new InputStreamReader(System.in)));

    static boolean hasNext() throws IOException {
        boolean more = in.nextToken() != StreamTokenizer.TT_EOF;
        in.pushBack();
        return more;
    }

    static int nextInt() throws IOException {
        in.nextToken();
        return (int) in.nval;
    }

    public static void main(String[] args) throws IOException {
        while (hasNext()) {
            int n = nextInt();
            Deque<Integer> stack = new ArrayDeque<>();
            Deque<Integer> queue = new ArrayDeque<>();
            PriorityQueue<Integer> pq = new PriorityQueue<>(Collections.reverseOrder());
            boolean isStack = true, isQueue = true, isPq = true;
            while (n-- > 0) {
                int type = nextInt(), x = nextInt();
                if (type == 1) {
                    stack.push(x);
                    queue.add(x);
                    pq.add(x);
                } else if (stack.isEmpty()) {
                    isStack = isQueue = isPq = false;
                } else {
                    isStack &= stack.pop() == x;
                    isQueue &= queue.poll() == x;
                    isPq &= pq.poll() == x;
                }
            }
            int options = (isStack ? 1 : 0) + (isQueue ? 1 : 0) + (isPq ? 1 : 0);
            if (options == 0) System.out.println("impossible");
            else if (options > 1) System.out.println("not sure");
            else System.out.println(isStack ? "stack" : isQueue ? "queue" : "priority queue");
        }
    }
}
