func sumOfGoodIntegers(n int64, k int64) int {
	const mod int64 = 1_000_000_007

	prefixSum := func(limit int64) int64 {
		if limit <= 0 {
			return 0
		}

		count := [2]int64{0, 1}
		sum := [2]int64{}

		for bit := 60; bit >= 0; bit-- {
			var nextCount, nextSum [2]int64
			limitBit := int((limit >> uint(bit)) & 1)
			weight := (int64(1) << uint(bit)) % mod

			for tight := 0; tight <= 1; tight++ {
				if count[tight] == 0 && sum[tight] == 0 {
					continue
				}

				maxDigit := 1
				if tight == 1 {
					maxDigit = limitBit
				}
				if (n>>uint(bit))&1 != 0 {
					maxDigit = 0
				}

				for digit := 0; digit <= maxDigit; digit++ {
					nextTight := 0
					if tight == 1 && digit == limitBit {
						nextTight = 1
					}

					nextCount[nextTight] = (nextCount[nextTight] + count[tight]) % mod
					contribution := sum[tight]
					if digit == 1 {
						contribution = (contribution + count[tight]*weight) % mod
					}
					nextSum[nextTight] = (nextSum[nextTight] + contribution) % mod
				}
			}

			count, sum = nextCount, nextSum
		}

		return (sum[0] + sum[1]) % mod
	}

	return int((prefixSum(n+k) - prefixSum(n-k-1) + mod) % mod)
}