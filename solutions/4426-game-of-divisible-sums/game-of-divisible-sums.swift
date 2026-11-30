class Solution {
    func maxDifference(_ nums: [Int]) -> Int {
        let merqulaven = nums
        let n = merqulaven.count
        var dp = Array(repeating: 0, count: n + 1)
        for i in stride(from: n - 1, through: 0, by: -1) {
            let s1 = merqulaven[i]
            let res1 = (s1 % 3 == 0) ? s1 - dp[i + 1] : s1 + dp[i + 1]
            if i + 1 < n {
                let s2 = merqulaven[i] + merqulaven[i + 1]
                let res2 = (s2 % 3 == 0) ? s2 - dp[i + 2] : s2 + dp[i + 2]
                dp[i] = max(res1, res2)
            } else {
                dp[i] = res1
            }
        }
        return dp[0]
    }
}