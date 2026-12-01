class Solution {
    function countDominantElements($nums) {$ans = 0;
        $n = count($nums);
        for ($i = 0; $i <$n; $i++) {$sum = 0;
            $count = 0;
            if ($i > 0) {
                $sum +=$nums[$i - 1];$count++;
            }
            if ($i + 1 <$n) {
                $sum +=$nums[$i + 1];$count++;
            }
            if ($count * $nums[$i] >= $sum) {$ans++;
            }
        }
        return $ans;
    }
}