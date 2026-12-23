// UVa 481 - What Goes Up
// Longest increasing subsequence in O(n log n), with parent links to rebuild the one that ends
// last.
#include <bits/stdc++.h>
using namespace std;

int main() {
    vector<int> a, tail, parent;  // tail[k] = index ending the best run of length k + 1
    int x, last = -1;
    while (scanf("%d", &x) == 1) {
        int i = a.size();
        a.push_back(x);
        size_t k = lower_bound(tail.begin(), tail.end(), x,
                               [&](int idx, int v) { return a[idx] < v; }) - tail.begin();
        parent.push_back(k ? tail[k - 1] : -1);
        if (k == tail.size()) tail.push_back(i);
        else tail[k] = i;
        if (k + 1 == tail.size()) last = i;
    }
    vector<int> seq;
    for (int i = last; i != -1; i = parent[i]) seq.push_back(a[i]);
    printf("%d\n-\n", (int)seq.size());
    for (int i = (int)seq.size() - 1; i >= 0; i--) printf("%d\n", seq[i]);
}
