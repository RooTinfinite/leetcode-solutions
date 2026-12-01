class Solution(object):
    def earliestActivationTimes(self, n, edges, requiredSignals):
        """
        :type n: int
        :type edges: List[List[int]]
        :type requiredSignals: List[int]
        :rtype: List[int]
        """
        adj = [[] for _ in range(n)]
        for u, v, d in edges:
            adj[u].append((v, d))

        ans = [-1] * n
        seen = [set() for _ in range(n)]
        pq = [(0, -1, 0)]

        while pq:
            t, u, v = heapq.heappop(pq)
            if ans[v] != -1:
                continue
            if u != -1:
                seen[v].add(u)
            if v == 0 or len(seen[v]) >= requiredSignals[v]:
                ans[v] = t
                for nxt, d in adj[v]:
                    if ans[nxt] == -1:
                        heapq.heappush(pq, (t + d, v, nxt))

        return ans