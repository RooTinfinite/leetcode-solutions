func maxProduct(nums []int) int64 {
	mx := 0
	mx2 := 0
	for _, x := range nums {
		if x < 0 {
			x = -x
		}
		if x > mx {
			mx2 = mx
			mx = x
		} else if x > mx2 {
			mx2 = x
		}
	}
	return int64(mx) * int64(mx2) * 100000
}