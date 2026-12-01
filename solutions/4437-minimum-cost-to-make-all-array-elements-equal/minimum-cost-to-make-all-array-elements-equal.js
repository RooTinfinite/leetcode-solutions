var minCost = function(nums) {
    const n = nums.length;
    let allEqual = true;
    for (let i = 1; i < n; i++) {
        if (nums[i] !== nums[0]) {
            allEqual = false;
            break;
        }
    }
    if (allEqual) {
        return 0;
    }

    let ans = Infinity;
    let l = 0;
    while (l < n) {
        let r = l;
        while (r + 1 < n && nums[r + 1] === nums[l]) {
            r++;
        }
        if (r >= 1 && l <= n - 2) {
            const runLen = r - l + 1;
            const cost = (n - runLen) * nums[l];
            if (cost < ans) {
                ans = cost;
            }
        }
        l = r + 1;
    }
    return ans;
};