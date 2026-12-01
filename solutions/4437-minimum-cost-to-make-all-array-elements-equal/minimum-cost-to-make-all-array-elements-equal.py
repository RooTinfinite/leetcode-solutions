class Solution:
    def minCost(self, nums: List[int]) -> int:
        n = len(nums)
        if all(x == nums[0] for x in nums):
            return 0
        ans = float('inf')
        l = 0
        while l < n:
            r = l
            while r + 1 < n and nums[r + 1] == nums[l]:
                r += 1
            if r >= 1 and l <= n - 2:
                ans = min(ans, (n - (r - l + 1)) * nums[l])
            l = r + 1
        return ans