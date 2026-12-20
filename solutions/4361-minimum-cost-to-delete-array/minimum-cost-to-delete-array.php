class Solution {
    function minCost($nums) {
        $n = count($nums);
        $res =$nums[0] + $nums[$n - 1];
        if ($n === 2) {
            return $res;
        }

        $ar = array_slice($nums, 1,$n - 2);
        sort($ar);

        $ans =$res;
        for ($i = 0; $i <$n - 3; $i += 2) {$res += $ar[$i] + $ar[$i + 1];
            if ($res <$ans) {
                $ans =$res;
            }
        }
        return $ans;
    }
}