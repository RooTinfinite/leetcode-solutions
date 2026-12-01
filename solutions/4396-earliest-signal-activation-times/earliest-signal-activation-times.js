var earliestActivationTimes = function(n, edges, requiredSignals) {
    const adj = Array.from({ length: n }, () => []);
    for (let i = 0; i < edges.length; i++) {
        const [u, v, d] = edges[i];
        adj[u].push([v, d]);
    }

    const ans = new Array(n).fill(-1);
    const seen = Array.from({ length: n }, () => new Set());
    const heap = [[0, -1, 0]];

    const push = (item) => {
        heap.push(item);
        let i = heap.length - 1;
        while (i > 0) {
            const p = (i - 1) >> 1;
            if (heap[p][0] <= heap[i][0]) break;
            [heap[p], heap[i]] = [heap[i], heap[p]];
            i = p;
        }
    };

    const pop = () => {
        const top = heap[0];
        const last = heap.pop();
        if (heap.length > 0) {
            heap[0] = last;
            let i = 0;
            const len = heap.length;
            while (true) {
                let s = i;
                const l = (i << 1) + 1;
                const r = l + 1;
                if (l < len && heap[l][0] < heap[s][0]) s = l;
                if (r < len && heap[r][0] < heap[s][0]) s = r;
                if (s === i) break;
                [heap[i], heap[s]] = [heap[s], heap[i]];
                i = s;
            }
        }
        return top;
    };

    while (heap.length > 0) {
        const [t, u, v] = pop();
        if (ans[v] !== -1) continue;
        if (u !== -1) seen[v].add(u);
        if (v === 0 || seen[v].size >= requiredSignals[v]) {
            ans[v] = t;
            for (let i = 0; i < adj[v].length; i++) {
                const [nxt, d] = adj[v][i];
                if (ans[nxt] === -1) {
                    push([t + d, v, nxt]);
                }
            }
        }
    }

    return ans;
};