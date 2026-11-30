class Solution {
    public int minRange(int a, int b, int c) {
        List<long[]> s = new ArrayList<>();
        s.add(new long[]{(long) a, (long) b, (long) c});

        long r = Math.max((long) a, Math.max((long) b, (long) c)) -
                 Math.min((long) a, Math.min((long) b, (long) c));

        for (int i = 0; i < 4; ++i) {
            List<long[]> nxt = new ArrayList<>();
            for (long[] x : s) {
                long[][] m = {
                    {x[1] + x[2], x[1], x[2]},
                    {x[0], x[0] + x[2], x[2]},
                    {x[0] + x[1], x[0], x[1]}
                };

                for (long[] y : m) {
                    long u = Math.max(y[0], Math.max(y[1], y[2]));
                    long v = Math.min(y[0], Math.min(y[1], y[2]));
                    r = Math.min(r, u - v);
                    nxt.add(y);
                }
            }
            s = nxt;
        }

        return (int) r;
    }
}