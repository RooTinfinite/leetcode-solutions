class Solution {
    func earliestActivationTimes(_ n: Int, _ edges: [[Int]], _ requiredSignals: [Int]) -> [Int] {
        var adj = [[(Int, Int)]](repeating: [], count: n)
        for edge in edges {
            adj[edge[0]].append((edge[1], edge[2]))
        }

        var ans = [Int](repeating: -1, count: n)
        var seen = [Set<Int>](repeating: [], count: n)
        var heap: [(Int, Int, Int)] = [(0, -1, 0)]

        func push(_ item: (Int, Int, Int)) {
            heap.append(item)
            var i = heap.count - 1
            while i > 0 {
                let p = (i - 1) / 2
                if heap[p].0 <= heap[i].0 { break }
                heap.swapAt(p, i)
                i = p
            }
        }

        func pop() -> (Int, Int, Int) {
            let top = heap[0]
            let last = heap.removeLast()
            if !heap.isEmpty {
                heap[0] = last
                var i = 0
                let count = heap.count
                while true {
                    var s = i
                    let l = i * 2 + 1
                    let r = l + 1
                    if l < count && heap[l].0 < heap[s].0 { s = l }
                    if r < count && heap[r].0 < heap[s].0 { s = r }
                    if s == i { break }
                    heap.swapAt(i, s)
                    i = s
                }
            }
            return top
        }

        while !heap.isEmpty {
            let (t, u, v) = pop()
            if ans[v] != -1 {
                continue
            }
            if u != -1 {
                seen[v].insert(u)
            }
            if v == 0 || seen[v].count >= requiredSignals[v] {
                ans[v] = t
                for (nxt, d) in adj[v] {
                    if ans[nxt] == -1 {
                        push((t + d, v, nxt))
                    }
                }
            }
        }

        return ans
    }
}