class Solution {
    func countDominantElements(_ nums: [Int]) -> Int {
        var ans = 0
        let n = nums.count
        for i in 0..<n {
            var sum = 0
            var count = 0
            if i > 0 {
                sum += nums[i - 1]
                count += 1
            }
            if i + 1 < n {
                sum += nums[i + 1]
                count += 1
            }
            if count * nums[i] >= sum {
                ans += 1
            }
        }
        return ans
    }
}