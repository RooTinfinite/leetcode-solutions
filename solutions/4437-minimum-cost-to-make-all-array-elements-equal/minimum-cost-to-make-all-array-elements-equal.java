class Solution {
    public long minCost(int[] nums) {
        int n = nums.length;
        boolean allEqual = true;
        for (int i = 1; i < n; i++) {
            if (nums[i] != nums[0]) {
                allEqual = false;
                break;
            }
        }
        if (allEqual) {
            return 0L;
        }

        long ans = Long.MAX_VALUE;
        int l = 0;
        while (l < n) {
            int r = l;
            while (r + 1 < n && nums[r + 1] == nums[l]) {
                r++;
            }
            if (r >= 1 && l <= n - 2) {
                long runLen = (long) r - l + 1;
                long cost = ((long) n - runLen) * (long) nums[l];
                if (cost < ans) {
                    ans = cost;
                }
            }
            l = r + 1;
        }
        return ans;
    }
}