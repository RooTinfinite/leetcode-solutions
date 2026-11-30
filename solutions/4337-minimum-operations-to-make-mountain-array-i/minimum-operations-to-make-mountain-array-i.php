class Solution {
    function minOperations($nums) {
        $n = count($nums);
        if ($n < 3) {
            return -1;
        }

        $maxV = max($nums) + $n;
        $inf = 4000000000000000000;

        $L = array_fill(0, $n, array_fill(0, $maxV + 1, $inf));
        $R = array_fill(0, $n, array_fill(0, $maxV + 1, $inf));

        for ($v = 1; $v <= $maxV; ++$v) {
            $L[0][$v] = abs($v - $nums[0]);
        }
        for ($i = 1; $i < $n; ++$i) {
            $prefMin = $inf;
            for ($v = 1; $v <= $maxV; ++$v) {
                if ($prefMin < $inf) {
                    $L[$i][$v] = abs($v - $nums[$i]) + $prefMin;
                }
                if ($L[$i - 1][$v] < $prefMin) {
                    $prefMin = $L[$i - 1][$v];
                }
            }
        }

        for ($v = 1; $v <= $maxV; ++$v) {
            $R[$n - 1][$v] = abs($v - $nums[$n - 1]);
        }
        for ($i = $n - 2; $i >= 0; --$i) {
            $prefMin = $inf;
            for ($v = 1; $v <= $maxV; ++$v) {
                if ($prefMin < $inf) {
                    $R[$i][$v] = abs($v - $nums[$i]) + $prefMin;
                }
                if ($R[$i + 1][$v] < $prefMin) {
                    $prefMin = $R[$i + 1][$v];
                }
            }
        }

        $ans = $inf;
        for ($p = 1; $p < $n - 1; ++$p) {
            for ($v = 1; $v <= $maxV; ++$v) {
                if ($L[$p][$v] < $inf && $R[$p][$v] < $inf) {
                    $total = $L[$p][$v] + $R[$p][$v] - abs($v - $nums[$p]);
                    if ($total < $ans) {
                        $ans = $total;
                    }
                }
            }
        }

        return $ans >= $inf ? -1 : $ans;
    }
}