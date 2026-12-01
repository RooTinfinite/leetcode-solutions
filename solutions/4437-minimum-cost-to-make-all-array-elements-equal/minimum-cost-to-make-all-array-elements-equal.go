func minCost(nums []int) int64 {
    n := len(nums)
    allEqual := true
    for i := 1; i < n; i++ {
        if nums[i] != nums[0] {
            allEqual = false
            break
        }
    }
    if allEqual {
        return 0
    }

    var ans int64 = math.MaxInt64
    l := 0
    for l < n {
        r := l
        for r+1 < n && nums[r+1] == nums[l] {
            r++
        }
        if r >= 1 && l <= n-2 {
            runLen := int64(r - l + 1)
            cost := (int64(n) - runLen) * int64(nums[l])
            if cost < ans {
                ans = cost
            }
        }
        l = r + 1
    }
    return ans
}