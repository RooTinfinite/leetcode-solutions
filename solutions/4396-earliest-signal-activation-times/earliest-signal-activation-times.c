typedef struct {
    long long t;
    int u;
    int v;
} HeapNode;

typedef struct {
    int to;
    long long d;
} Edge;

typedef struct {
    Edge* data;
    int size;
    int cap;
} EdgeList;

static void pushEdge(EdgeList* list, int to, long long d) {
    if (list->size == list->cap) {
        list->cap = list->cap == 0 ? 4 : list->cap * 2;
        list->data = (Edge*)realloc(list->data, (size_t)list->cap * sizeof(Edge));
    }
    list->data[list->size].to = to;
    list->data[list->size].d = d;
    list->size++;
}

static void heapPush(HeapNode* heap, int* heapSize, HeapNode item) {
    int idx = (*heapSize)++;
    while (idx > 0) {
        int parent = (idx - 1) / 2;
        if (heap[parent].t <= item.t) {
            break;
        }
        heap[idx] = heap[parent];
        idx = parent;
    }
    heap[idx] = item;
}

static HeapNode heapPop(HeapNode* heap, int* heapSize) {
    HeapNode top = heap[0];
    HeapNode last = heap[--(*heapSize)];
    int idx = 0;
    while (idx * 2 + 1 < *heapSize) {
        int left = idx * 2 + 1;
        int right = left + 1;
        int smallest = left;
        if (right < *heapSize && heap[right].t < heap[left].t) {
            smallest = right;
        }
        if (last.t <= heap[smallest].t) {
            break;
        }
        heap[idx] = heap[smallest];
        idx = smallest;
    }
    if (*heapSize > 0) {
        heap[idx] = last;
    }
    return top;
}

long long* earliestActivationTimes(int n, int** edges, int edgesSize, int* edgesColSize, int* requiredSignals, int requiredSignalsSize, int* returnSize) {
    (void)edgesColSize;
    (void)requiredSignalsSize;

    EdgeList* adj = (EdgeList*)calloc((size_t)n, sizeof(EdgeList));
    for (int i = 0; i < edgesSize; i++) {
        int u = edges[i][0];
        int v = edges[i][1];
        long long d = edges[i][2];
        pushEdge(&adj[u], v, d);
    }

    long long* ans = (long long*)malloc((size_t)n * sizeof(long long));
    for (int i = 0; i < n; i++) {
        ans[i] = -1LL;
    }

    int* seenCount = (int*)calloc((size_t)n, sizeof(int));
    int* lastSender = (int*)malloc((size_t)n * sizeof(int));
    for (int i = 0; i < n; i++) {
        lastSender[i] = -2;
    }

    int cap = edgesSize + 4;
    HeapNode* heap = (HeapNode*)malloc((size_t)cap * sizeof(HeapNode));
    int heapSize = 0;
    HeapNode start = {0LL, -1, 0};
    heapPush(heap, &heapSize, start);

    while (heapSize > 0) {
        HeapNode cur = heapPop(heap, &heapSize);
        long long t = cur.t;
        int u = cur.u;
        int v = cur.v;

        if (ans[v] != -1LL) {
            continue;
        }
        if (u != -1 && u != lastSender[v]) {
            seenCount[v]++;
            lastSender[v] = u;
        }
        if (v == 0 || seenCount[v] >= requiredSignals[v]) {
            ans[v] = t;
            for (int i = 0; i < adj[v].size; i++) {
                int nxt = adj[v].data[i].to;
                long long d = adj[v].data[i].d;
                if (ans[nxt] == -1LL) {
                    if (heapSize == cap) {
                        cap *= 2;
                        heap = (HeapNode*)realloc(heap, (size_t)cap * sizeof(HeapNode));
                    }
                    HeapNode nextNode = {t + d, v, nxt};
                    heapPush(heap, &heapSize, nextNode);
                }
            }
        }
    }

    for (int i = 0; i < n; i++) {
        free(adj[i].data);
    }
    free(adj);
    free(seenCount);
    free(lastSender);
    free(heap);

    *returnSize = n;
    return ans;
}