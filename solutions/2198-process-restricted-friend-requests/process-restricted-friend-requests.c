// Union-find template
typedef struct {
    int* parent;
    int* size;
    int n;
    // Current number of connected components
    int setCount;
} UnionFind;

UnionFind* createUnionFind(int n) {
    UnionFind* uf = (UnionFind*)malloc(sizeof(UnionFind));
    uf->n = n;
    uf->setCount = n;
    uf->parent = (int*)malloc(n * sizeof(int));
    uf->size = (int*)malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) {
        uf->parent[i] = i;
        uf->size[i] = 1;
    }
    return uf;
}

int findset(UnionFind* uf, int x) {
    if (uf->parent[x] != x) {
        uf->parent[x] = findset(uf, uf->parent[x]);
    }
    return uf->parent[x];
}

bool unite(UnionFind* uf, int x, int y) {
    x = findset(uf, x);
    y = findset(uf, y);
    if (x == y) {
        return false;
    }
    if (uf->size[x] < uf->size[y]) {
        int temp = x;
        x = y;
        y = temp;
    }
    uf->parent[y] = x;
    uf->size[x] += uf->size[y];
    uf->setCount--;
    return true;
}

bool connected(UnionFind* uf, int x, int y) {
    x = findset(uf, x);
    y = findset(uf, y);
    return x == y;
}

void freeUnionFind(UnionFind* uf) {
    free(uf->parent);
    free(uf->size);
    free(uf);
}

bool* friendRequests(int n, int** restrictions, int restrictionsSize,
                     int* restrictionsColSize, int** requests, int requestsSize,
                     int* requestsColSize, int* returnSize) {
    UnionFind* uf = createUnionFind(n);
    bool* ans = (bool*)malloc(requestsSize * sizeof(bool));
    *returnSize = 0;

    for (int i = 0; i < requestsSize; i++) {
        int x = findset(uf, requests[i][0]), y = findset(uf, requests[i][1]);
        if (x != y) {
            bool check = true;
            for (int j = 0; j < restrictionsSize; j++) {
                int u = findset(uf, restrictions[j][0]),
                    v = findset(uf, restrictions[j][1]);
                if ((x == u && y == v) || (x == v && y == u)) {
                    check = false;
                    break;
                }
            }
            if (check) {
                ans[(*returnSize)++] = true;
                unite(uf, x, y);
            } else {
                ans[(*returnSize)++] = false;
            }
        } else {
            ans[(*returnSize)++] = true;
        }
    }

    freeUnionFind(uf);
    return ans;
}