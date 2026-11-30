class Solution {
    function minRange($a, $b, $c) {
        $s = [[$a, $b, $c]];
        $r = max($a, $b, $c) - min($a, $b, $c);

        for ($i = 0; $i < 4; ++$i) {
            $nxt = [];
            foreach ($s as $x) {
                $m = [
                    [$x[1] + $x[2], $x[1], $x[2]],
                    [$x[0], $x[0] + $x[2], $x[2]],
                    [$x[0] + $x[1], $x[0], $x[1]],
                ];

                foreach ($m as $y) {
                    $u = max($y[0], $y[1], $y[2]);
                    $v = min($y[0], $y[1], $y[2]);
                    $r = min($r, $u - $v);
                    $nxt[] = $y;
                }
            }
            $s = $nxt;
        }

        return $r;
    }
}