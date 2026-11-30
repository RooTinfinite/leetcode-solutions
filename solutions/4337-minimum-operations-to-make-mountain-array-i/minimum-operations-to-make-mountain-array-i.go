func minOperations(nums []int) int {
	n := len(nums)
	if n < 3 {
		return -1
	}

	maxNum := nums[0]
	for _, x := range nums[1:] {
		if x > maxNum {
			maxNum = x
		}
	}
	maxV := maxNum + n
	const inf int64 = 4_000_000_000_000_000_000

	abs64 := func(x int64) int64 {
		if x < 0 {
			return -x
		}
		return x
	}

	L := make([][]int64, n)
	R := make([][]int64, n)
	for i := 0; i < n; i++ {
		L[i] = make([]int64, maxV+1)
		R[i] = make([]int64, maxV+1)
		for v := 0; v <= maxV; v++ {
			L[i][v] = inf
			R[i][v] = inf
		}
	}

	for v := 1; v <= maxV; v++ {
		L[0][v] = abs64(int64(v) - int64(nums[0]))
	}
	for i := 1; i < n; i++ {
		prefMin := inf
		for v := 1; v <= maxV; v++ {
			if prefMin < inf {
				L[i][v] = abs64(int64(v)-int64(nums[i])) + prefMin
			}
			if L[i-1][v] < prefMin {
				prefMin = L[i-1][v]
			}
		}
	}

	for v := 1; v <= maxV; v++ {
		R[n-1][v] = abs64(int64(v) - int64(nums[n-1]))
	}
	for i := n - 2; i >= 0; i-- {
		prefMin := inf
		for v := 1; v <= maxV; v++ {
			if prefMin < inf {
				R[i][v] = abs64(int64(v)-int64(nums[i])) + prefMin
			}
			if R[i+1][v] < prefMin {
				prefMin = R[i+1][v]
			}
		}
	}

	ans := inf
	for p := 1; p < n-1; p++ {
		for v := 1; v <= maxV; v++ {
			if L[p][v] < inf && R[p][v] < inf {
				total := L[p][v] + R[p][v] - abs64(int64(v)-int64(nums[p]))
				if total < ans {
					ans = total
				}
			}
		}
	}

	if ans >= inf {
		return -1
	}
	return int(ans)
}