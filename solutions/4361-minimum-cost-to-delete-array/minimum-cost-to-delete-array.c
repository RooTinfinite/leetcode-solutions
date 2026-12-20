static int cmpLongLong(const void* a, const void* b) {
    long long x = *(const long long*)a;
    long long y = *(const long long*)b;
    if (x < y) return -1;
    if (x > y) return 1;
    return 0;
}

long long minCost(int* nums, int numsSize) {
    long long res = (long long)nums[0] + (long long)nums[numsSize - 1];
    if (numsSize == 2) {
        return res;
    }

    int innerLen = numsSize - 2;
    long long* ar = (long long*)malloc((size_t)innerLen * sizeof(long long));
    for (int i = 0; i < innerLen; i++) {
        ar[i] = (long long)nums[i + 1];
    }

    qsort(ar, (size_t)innerLen, sizeof(long long), cmpLongLong);

    long long ans = res;
    for (int i = 0; i < numsSize - 3; i += 2) {
        res += ar[i] + ar[i + 1];
        if (res < ans) {
            ans = res;
        }
    }

    free(ar);
    return ans;
}