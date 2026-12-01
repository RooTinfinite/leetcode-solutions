long long minCost(int* nums, int numsSize) {
    int allEqual = 1;
    for (int i = 1; i < numsSize; i++) {
        if (nums[i] != nums[0]) {
            allEqual = 0;
            break;
        }
    }
    if (allEqual) {
        return 0;
    }

    long long ans = LLONG_MAX;
    int l = 0;
    while (l < numsSize) {
        int r = l;
        while (r + 1 < numsSize && nums[r + 1] == nums[l]) {
            r++;
        }
        if (r >= 1 && l <= numsSize - 2) {
            long long runLen = (long long)r - l + 1;
            long long cost = ((long long)numsSize - runLen) * (long long)nums[l];
            if (cost < ans) {
                ans = cost;
            }
        }
        l = r + 1;
    }
    return ans;
}