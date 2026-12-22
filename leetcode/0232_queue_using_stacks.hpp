#pragma once
#include <stack>
#include <vector>

// Each value moves between the stacks once, so every operation is O(1) amortized.
class MyQueue {
public:
    void push(int x) { in_.push(x); }

    int pop()
    {
        const int front = peek();
        out_.pop();
        return front;
    }

    int peek()
    {
        if (out_.empty()) {
            while (!in_.empty()) {
                out_.push(in_.top());
                in_.pop();
            }
        }
        return out_.top();
    }

    bool empty() const { return in_.empty() && out_.empty(); }

private:
    std::stack<int, std::vector<int>> in_;
    std::stack<int, std::vector<int>> out_;
};
