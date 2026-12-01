int countDominantElements(int* nums, int numsSize) {
    int ans = 0;
    for (int i = 0; i < numsSize; i++) {
        long long sum = 0;
        int count = 0;
        if (i > 0) {
            sum += nums[i - 1];
            count++;
        }
        if (i + 1 < numsSize) {
            sum += nums[i + 1];
            count++;
        }
        if ((long long)count * nums[i] >= sum) {
            ans++;
        }
    }
    return ans;
}