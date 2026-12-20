class Solution {
    func minCost(_ nums: [Int]) -> Int {
        let n = nums.count
        var res = nums[0] + nums[n - 1]
        if n == 2 {
            return res
        }

        var ar = Array(nums[1..<(n - 1)])
        ar.sort()

        var ans = res
        var i = 0
        while i < n - 3 {
            res += ar[i] + ar[i + 1]
            if res < ans {
                ans = res
            }
            i += 2
        }
        return ans
    }
}