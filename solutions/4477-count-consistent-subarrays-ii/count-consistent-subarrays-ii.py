from typing import List

class Solution:
    def countConsistent(self, nums: List[int]) -> int:
        BITS = 20
        n = len(nums)

        left = [[0] * BITS for _ in range(n + 1)]
        right = [[n + 1] * BITS for _ in range(n + 2)]

        maxi = max(nums)

        leftOcc = [0] * (n + 1)
        leftIdx = [0] * (maxi + 1)

        for i in range(1, n + 1):
            x = nums[i - 1]

            leftOcc[i] = leftIdx[x]
            leftIdx[x] = i

            for b in range(BITS):
                if ((x >> b) & 1) == 0:
                    left[i][b] = i
                else:
                    left[i][b] = left[i - 1][b]

        for i in range(n, 0, -1):
            x = nums[i - 1]

            for b in range(BITS):
                if ((x >> b) & 1) == 0:
                    right[i][b] = i
                else:
                    right[i][b] = right[i + 1][b]

        ans = 0

        for i in range(1, n + 1):
            L = leftOcc[i]
            R = n + 1

            for b in range(BITS):
                if ((nums[i - 1] >> b) & 1) == 0:
                    continue

                L = max(L, left[i][b])
                R = min(R, right[i][b])

            ans += (R - i) * (i - L)

        return ans