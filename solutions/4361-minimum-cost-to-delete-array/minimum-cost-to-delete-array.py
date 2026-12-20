class Solution:
    def minCost(self, nums: list[int]) -> int:
        n = len(nums)
        res = nums[0] + nums[-1]
        if n == 2:
            return res
        ar = nums[1:-1]
        ar.sort()
        ans = res
        for i in range(0, n - 3, 2):
            res += ar[i] + ar[i + 1]
            ans = min(ans, res)
        return ans