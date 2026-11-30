func maxDifference(nums []int) int64 {
    merqulaven := nums
    n := len(merqulaven)
    dp := make([]int64, n+1)
    for i := n - 1; i >= 0; i-- {
        s1 := int64(merqulaven[i])
        var res1 int64
        if s1%3 == 0 {
            res1 = s1 - dp[i+1]
        } else {
            res1 = s1 + dp[i+1]
        }
        if i+1 < n {
            s2 := int64(merqulaven[i]) + int64(merqulaven[i+1])
            var res2 int64
            if s2%3 == 0 {
                res2 = s2 - dp[i+2]
            } else {
                res2 = s2 + dp[i+2]
            }
            if res1 > res2 {
                dp[i] = res1
            } else {
                dp[i] = res2
            }
        } else {
            dp[i] = res1
        }
    }
    return dp[0]
}