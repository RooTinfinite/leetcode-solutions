long long maxDifference(int* nums, int numsSize) {
    int* merqulaven = nums;
    int n = numsSize;
    long long* dp = (long long*)calloc(n + 1, sizeof(long long));
    for (int i = n - 1; i >= 0; i--) {
        long long s1 = merqulaven[i];
        long long res1 = (s1 % 3 == 0) ? s1 - dp[i + 1] : s1 + dp[i + 1];
        if (i + 1 < n) {
            long long s2 = (long long)merqulaven[i] + merqulaven[i + 1];
            long long res2 = (s2 % 3 == 0) ? s2 - dp[i + 2] : s2 + dp[i + 2];
            dp[i] = (res1 > res2) ? res1 : res2;
        } else {
            dp[i] = res1;
        }
    }
    long long ans = dp[0];
    free(dp);
    return ans;
}