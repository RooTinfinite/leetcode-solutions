type edgeItem struct {
    to int
    d  int64
}

type signalState struct {
    t int64
    u int
    v int
}

type minSignalHeap []signalState

func (h minSignalHeap) Len() int           { return len(h) }
func (h minSignalHeap) Less(i, j int) bool { return h[i].t < h[j].t }
func (h minSignalHeap) Swap(i, j int)      { h[i], h[j] = h[j], h[i] }
func (h *minSignalHeap) Push(x any)        { *h = append(*h, x.(signalState)) }
func (h *minSignalHeap) Pop() any {
    old := *h
    n := len(old)
    item := old[n-1]
    *h = old[:n-1]
    return item
}

func earliestActivationTimes(n int, edges [][]int, requiredSignals []int) []int64 {
    adj := make([][]edgeItem, n)
    for _, e := range edges {
        adj[e[0]] = append(adj[e[0]], edgeItem{to: e[1], d: int64(e[2])})
    }

    ans := make([]int64, n)
    seen := make([]map[int]struct{}, n)
    for i := 0; i < n; i++ {
        ans[i] = -1
        seen[i] = make(map[int]struct{})
    }

    pq := &minSignalHeap{{t: 0, u: -1, v: 0}}
    heap.Init(pq)

    for pq.Len() > 0 {
        cur := heap.Pop(pq).(signalState)
        t, u, v := cur.t, cur.u, cur.v

        if ans[v] != -1 {
            continue
        }
        if u != -1 {
            seen[v][u] = struct{}{}
        }
        if v == 0 || len(seen[v]) >= requiredSignals[v] {
            ans[v] = t
            for _, nxtEdge := range adj[v] {
                if ans[nxtEdge.to] == -1 {
                    heap.Push(pq, signalState{t: t + nxtEdge.d, u: v, v: nxtEdge.to})
                }
            }
        }
    }

    return ans
}