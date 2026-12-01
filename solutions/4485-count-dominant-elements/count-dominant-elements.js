var countDominantElements = function(nums) {
    let ans = 0;
    const n = nums.length;
    for (let i = 0; i < n; i++) {
        let sum = 0;
        let count = 0;
        if (i > 0) {
            sum += nums[i - 1];
            count++;
        }
        if (i + 1 < n) {
            sum += nums[i + 1];
            count++;
        }
        if (count * nums[i] >= sum) {
            ans++;
        }
    }
    return ans;
};