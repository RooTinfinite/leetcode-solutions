class Solution(object):
    def countDominantElements(self, nums):
        """
        :type nums: List[int]
        :rtype: int
        """
        n = len(nums)
        ans = 0
        for i, x in enumerate(nums):
            nb_sum = 0
            count = 0
            if i > 0:
                nb_sum += nums[i - 1]
                count += 1
            if i + 1 < n:
                nb_sum += nums[i + 1]
                count += 1
            if count * x >= nb_sum:
                ans += 1
        return ans