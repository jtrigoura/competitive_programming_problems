// UVa 481 - What Goes Up
// Longest increasing subsequence in O(n log n), with parent links to rebuild the one that ends
// last.
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    // tail[k] = index ending the best run of length k + 1
    int *a = NULL, *tail = NULL, *parent = NULL;
    int n = 0, capacity = 0, length = 0, last = -1, x;
    while (scanf("%d", &x) == 1) {
        if (n == capacity) {
            capacity = capacity ? 2 * capacity : 1024;
            a = realloc(a, capacity * sizeof *a);
            tail = realloc(tail, capacity * sizeof *tail);
            parent = realloc(parent, capacity * sizeof *parent);
        }
        a[n] = x;
        int lo = 0, hi = length;  // first k with a[tail[k]] >= x
        while (lo < hi) {
            int mid = (lo + hi) / 2;
            if (a[tail[mid]] < x) lo = mid + 1;
            else hi = mid;
        }
        parent[n] = lo ? tail[lo - 1] : -1;
        tail[lo] = n;
        if (lo == length) length++;
        if (lo + 1 == length) last = n;
        n++;
    }
    int *seq = malloc((length + 1) * sizeof *seq);
    for (int i = last, k = length; i != -1; i = parent[i]) seq[--k] = a[i];
    printf("%d\n-\n", length);
    for (int i = 0; i < length; i++) printf("%d\n", seq[i]);
    free(a);
    free(tail);
    free(parent);
    free(seq);
    return 0;
}
