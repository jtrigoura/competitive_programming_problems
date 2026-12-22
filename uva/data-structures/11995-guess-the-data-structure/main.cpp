// UVa 11995 - I Can Guess the Data Structure!
// Run all three structures side by side and drop each one as soon as it returns the wrong
// element.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    while (cin >> n) {
        stack<int> st;
        queue<int> qu;
        priority_queue<int> pq;
        bool isStack = true, isQueue = true, isPq = true;
        while (n--) {
            int type, x;
            cin >> type >> x;
            if (type == 1) {
                st.push(x); qu.push(x); pq.push(x);
            } else if (st.empty()) {
                isStack = isQueue = isPq = false;
            } else {
                isStack = isStack && st.top() == x;
                isQueue = isQueue && qu.front() == x;
                isPq = isPq && pq.top() == x;
                st.pop(); qu.pop(); pq.pop();
            }
        }
        int options = isStack + isQueue + isPq;
        if (options == 0) puts("impossible");
        else if (options > 1) puts("not sure");
        else puts(isStack ? "stack" : isQueue ? "queue" : "priority queue");
    }
}
