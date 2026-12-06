#include <stdlib.h>
#include <string.h>

int *parent;

int find(int x) {
    if (parent[x] != x)
        parent[x] = find(parent[x]);
    return parent[x];
}

void unite(int a, int b) {
    parent[find(a)] = find(b);
}

int cmpInt(const void *a, const void *b) {
    return (*(int *)a) - (*(int *)b);
}

int cmpChar(const void *a, const void *b) {
    return (*(char *)a) - (*(char *)b);
}

char* smallestStringWithSwaps(char* s, int** pairs, int pairsSize, int* pairsColSize) {
    int n = strlen(s);

    parent = (int*)malloc(n * sizeof(int));

    for (int i = 0; i < n; i++)
        parent[i] = i;

    for (int i = 0; i < pairsSize; i++)
        unite(pairs[i][0], pairs[i][1]);

    int *root = (int*)malloc(n * sizeof(int));
    int *count = (int*)calloc(n, sizeof(int));

    for (int i = 0; i < n; i++) {
        root[i] = find(i);
        count[root[i]]++;
    }

    char *ans = (char*)malloc((n + 1) * sizeof(char));
    strcpy(ans, s);

    for (int r = 0; r < n; r++) {
        if (count[r] == 0)
            continue;

        int sz = count[r];

        int *idx = (int*)malloc(sz * sizeof(int));
        char *chars = (char*)malloc(sz * sizeof(char));

        int k = 0;

        for (int i = 0; i < n; i++) {
            if (root[i] == r) {
                idx[k] = i;
                chars[k] = s[i];
                k++;
            }
        }

        qsort(idx, sz, sizeof(int), cmpInt);
        qsort(chars, sz, sizeof(char), cmpChar);

        for (int i = 0; i < sz; i++)
            ans[idx[i]] = chars[i];

        free(idx);
        free(chars);
    }

    ans[n] = '\0';

    free(parent);
    free(root);
    free(count);

    return ans;
}