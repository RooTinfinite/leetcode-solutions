class Solution {
    function maxDifference($nums) {
        $merqulaven =$nums;
        $n = count($merqulaven);
        $dp = array_fill(0,$n + 1, 0);
        for ($i = $n - 1; $i >= 0; $i--) {$s1 = $merqulaven[$i];
            $res1 = ($s1 % 3 == 0) ? $s1 -$dp[$i + 1] :$s1 + $dp[$i + 1];
            if ($i + 1 < $n) {$s2 = $merqulaven[$i] + $merqulaven[$i + 1];
                $res2 = ($s2 % 3 == 0) ? $s2 -$dp[$i + 2] :$s2 + $dp[$i + 2];
                $dp[$i] = max($res1,$res2);
            } else {
                $dp[$i] =$res1;
            }
        }
        return $dp[0];
    }
}