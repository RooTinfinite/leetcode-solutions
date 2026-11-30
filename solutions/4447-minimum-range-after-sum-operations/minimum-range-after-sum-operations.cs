public class Solution {
    public int MinRange(int a, int b, int c) {
        var s = new List<long[]> { new long[] { a, b, c } };
        long r = Math.Max((long)a, Math.Max((long)b, (long)c)) -
                 Math.Min((long)a, Math.Min((long)b, (long)c));

        for (int i = 0; i < 4; ++i) {
            var nxt = new List<long[]>(s.Count * 3);
            foreach (var x in s) {
                long[][] m = {
                    new long[] { x[1] + x[2], x[1], x[2] },
                    new long[] { x[0], x[0] + x[2], x[2] },
                    new long[] { x[0] + x[1], x[0], x[1] }
                };

                foreach (var y in m) {
                    long u = Math.Max(y[0], Math.Max(y[1], y[2]));
                    long v = Math.Min(y[0], Math.Min(y[1], y[2]));
                    r = Math.Min(r, u - v);
                    nxt.Add(y);
                }
            }
            s = nxt;
        }

        return (int)r;
    }
}