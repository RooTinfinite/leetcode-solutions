class Solution {
    func minOperations(_ nums: [Int]) -> Int {
        let n = nums.count
        if n < 3 {
            return -1
        }

        let maxV = (nums.max() ?? 0) + n
        let inf = 4_000_000_000_000_000_000

        var L = Array(repeating: Array(repeating: inf, count: maxV + 1), count: n)
        var R = Array(repeating: Array(repeating: inf, count: maxV + 1), count: n)

        for v in 1...maxV {
            L[0][v] = abs(v - nums[0])
        }
        if n > 1 {
            for i in 1..<n {
                var prefMin = inf
                for v in 1...maxV {
                    if prefMin < inf {
                        L[i][v] = abs(v - nums[i]) + prefMin
                    }
                    if L[i - 1][v] < prefMin {
                        prefMin = L[i - 1][v]
                    }
                }
            }
        }

        for v in 1...maxV {
            R[n - 1][v] = abs(v - nums[n - 1])
        }
        if n > 1 {
            for i in stride(from: n - 2, through: 0, by: -1) {
                var prefMin = inf
                for v in 1...maxV {
                    if prefMin < inf {
                        R[i][v] = abs(v - nums[i]) + prefMin
                    }
                    if R[i + 1][v] < prefMin {
                        prefMin = R[i + 1][v]
                    }
                }
            }
        }

        var ans = inf
        for p in 1..<(n - 1) {
            for v in 1...maxV {
                if L[p][v] < inf && R[p][v] < inf {
                    let total = L[p][v] + R[p][v] - abs(v - nums[p])
                    if total < ans {
                        ans = total
                    }
                }
            }
        }

        return ans >= inf ? -1 : ans
    }
}