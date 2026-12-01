class Solution {
    function earliestActivationTimes($n, $edges, $requiredSignals) {
        $adj = array_fill(0, $n, []);
        foreach ($edges as $edge) {
            $adj[$edge[0]][] = [$edge[1], $edge[2]];
        }

        $ans = array_fill(0, $n, -1);
        $seen = array_fill(0, $n, []);
        $pq = new SplMinHeap();
        $pq->insert([0, -1, 0]);

        while (!$pq->isEmpty()) {
            [$t, $u, $v] = $pq->extract();

            if ($ans[$v] !== -1) {
                continue;
            }
            if ($u !== -1) {
                $seen[$v][$u] = true;
            }
            if ($v === 0 || count($seen[$v]) >= $requiredSignals[$v]) {
                $ans[$v] = $t;
                foreach ($adj[$v] as [$nxt, $d]) {
                    if ($ans[$nxt] === -1) {
                        $pq->insert([$t + $d, $v, $nxt]);
                    }
                }
            }
        }

        return $ans;
    }
}