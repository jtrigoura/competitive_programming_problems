import java.util.ArrayDeque;
import java.util.Deque;

// Each value moves between the stacks once, so every operation is O(1) amortized.
class MyQueue {
    private final Deque<Integer> in = new ArrayDeque<>();
    private final Deque<Integer> out = new ArrayDeque<>();

    void push(int x) {
        in.push(x);
    }

    int pop() {
        int front = peek();
        out.pop();
        return front;
    }

    int peek() {
        if (out.isEmpty())
            while (!in.isEmpty()) out.push(in.pop());
        return out.peek();
    }

    boolean empty() {
        return in.isEmpty() && out.isEmpty();
    }
}
