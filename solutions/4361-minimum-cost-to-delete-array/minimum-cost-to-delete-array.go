func minCost(nums []int) int64 {
    n := len(nums)
    res := int64(nums[0]) + int64(nums[n-1])
    if n == 2 {
        return res
    }

    ar := make([]int64, n-2)
    for i := 1; i <= n-2; i++ {
        ar[i-1] = int64(nums[i])
    }
    sort.Slice(ar, func(i, j int) bool {
        return ar[i] < ar[j]
    })

    ans := res
    for i := 0; i < n-3; i += 2 {
        res += ar[i] + ar[i+1]
        if res < ans {
            ans = res
        }
    }
    return ans
}