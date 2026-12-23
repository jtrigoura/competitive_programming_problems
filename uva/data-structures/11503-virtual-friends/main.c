// UVa 11503 - Virtual Friends
// Union-find that keeps the size of each set, with a map from names to ids.
#include <stdio.h>
#include <string.h>

#define MAXN 200001
#define BUCKETS (1 << 19)  // power of two, more than twice the number of names

char names[MAXN][24];
int parent[MAXN], size[MAXN], count;
int table[BUCKETS];  // id + 1 of the name in each bucket, or 0 if it is empty

int find(int x) {
    while (parent[x] != x) x = parent[x] = parent[parent[x]];
    return x;
}

int getId(const char *name) {
    unsigned h = 2166136261u;
    for (const char *c = name; *c; c++) h = (h ^ (unsigned char)*c) * 16777619u;
    for (h %= BUCKETS; table[h]; h = (h + 1) % BUCKETS)
        if (strcmp(names[table[h] - 1], name) == 0) return table[h] - 1;
    strcpy(names[count], name);
    parent[count] = count;
    size[count] = 1;
    table[h] = ++count;
    return count - 1;
}

int main(void) {
    int tests;
    scanf("%d", &tests);
    while (tests--) {
        int f;
        scanf("%d", &f);
        count = 0;
        memset(table, 0, sizeof table);
        while (f--) {
            char a[24], b[24];
            scanf("%23s %23s", a, b);
            int x = find(getId(a)), y = find(getId(b));
            if (x != y) {
                if (size[x] < size[y]) {
                    int t = x;
                    x = y;
                    y = t;
                }
                parent[y] = x;
                size[x] += size[y];
            }
            printf("%d\n", size[x]);
        }
    }
    return 0;
}
