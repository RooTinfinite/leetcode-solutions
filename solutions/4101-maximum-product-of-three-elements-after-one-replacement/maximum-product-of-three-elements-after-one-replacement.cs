public class Solution {
    public long MaxProduct(int[] nums) {
        long mx = 0;
        long mx2 = 0;
        foreach (int x in nums) {
            long v = Math.Abs((long)x);
            if (v > mx) {
                mx2 = mx;
                mx = v;
            } else if (v > mx2) {
                mx2 = v;
            }
        }
        return mx * mx2 * 100000L;
    }
}