func countDominantElements(nums []int) int {
    ans := 0
    n := len(nums)
    for i, x := range nums {
        var sum int64 = 0
        var count int64 = 0
        if i > 0 {
            sum += int64(nums[i-1])
            count++
        }
        if i+1 < n {
            sum += int64(nums[i+1])
            count++
        }
        if count*int64(x) >= sum {
            ans++
        }
    }
    return ans
}