class Solution {
    func minCost(_ nums: [Int]) -> Int {
        let n = nums.count
        var allEqual = true
        for i in 1..<n {
            if nums[i] != nums[0] {
                allEqual = false
                break
            }
        }
        if allEqual {
            return 0
        }

        var ans = Int.max
        var l = 0
        while l < n {
            var r = l
            while r + 1 < n && nums[r + 1] == nums[l] {
                r += 1
            }
            if r >= 1 && l <= n - 2 {
                let runLen = r - l + 1
                let cost = (n - runLen) * nums[l]
                if cost < ans {
                    ans = cost
                }
            }
            l = r + 1
        }
        return ans
    }
}