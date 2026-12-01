class Solution {
    function minCost($nums) {$n = count($nums);$allEqual = true;
        for ($i = 1; $i < $n; $i++) {
            if ($nums[$i] !== $nums[0]) {$allEqual = false;
                break;
            }
        }
        if ($allEqual) {
            return 0;
        }

        $ans = PHP_INT_MAX;
        $l = 0;
        while ($l <$n) {
            $r =$l;
            while ($r + 1 < $n &&$nums[$r + 1] ===$nums[$l]) {$r++;
            }
            if ($r >= 1 &&$l <= $n - 2) {$runLen = $r -$l + 1;
                $cost = ($n -$runLen) * $nums[$l];
                if ($cost <$ans) {
                    $ans =$cost;
                }
            }
            $l =$r + 1;
        }
        return $ans;
    }
}