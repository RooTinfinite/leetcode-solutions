var minOperations = function(nums) {
    const n = nums.length;
    if (n < 3) return -1;

    let maxNum = nums[0];
    for (let i = 1; i < n; ++i) {
        if (nums[i] > maxNum) maxNum = nums[i];
    }
    const maxV = maxNum + n;
    const INF = 4e18;

    const L = Array.from({ length: n }, () => new Array(maxV + 1).fill(INF));
    const R = Array.from({ length: n }, () => new Array(maxV + 1).fill(INF));

    for (let v = 1; v <= maxV; ++v) {
        L[0][v] = Math.abs(v - nums[0]);
    }
    for (let i = 1; i < n; ++i) {
        let prefMin = INF;
        for (let v = 1; v <= maxV; ++v) {
            if (prefMin < INF) {
                L[i][v] = Math.abs(v - nums[i]) + prefMin;
            }
            if (L[i - 1][v] < prefMin) {
                prefMin = L[i - 1][v];
            }
        }
    }

    for (let v = 1; v <= maxV; ++v) {
        R[n - 1][v] = Math.abs(v - nums[n - 1]);
    }
    for (let i = n - 2; i >= 0; --i) {
        let prefMin = INF;
        for (let v = 1; v <= maxV; ++v) {
            if (prefMin < INF) {
                R[i][v] = Math.abs(v - nums[i]) + prefMin;
            }
            if (R[i + 1][v] < prefMin) {
                prefMin = R[i + 1][v];
            }
        }
    }

    let ans = INF;
    for (let p = 1; p < n - 1; ++p) {
        for (let v = 1; v <= maxV; ++v) {
            if (L[p][v] < INF && R[p][v] < INF) {
                const total = L[p][v] + R[p][v] - Math.abs(v - nums[p]);
                if (total < ans) {
                    ans = total;
                }
            }
        }
    }

    return ans >= INF ? -1 : ans;
};