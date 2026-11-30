#include <stdlib.h>

long long countConsistent(int* nums, int numsSize) {
    const int BITS = 20;

    if (numsSize <= 0) {
        return 0;
    }

    int n = numsSize;
    int maxi = nums[0];

    for (int i = 1; i < n; i++) {
        if (nums[i] > maxi) {
            maxi = nums[i];
        }
    }

    int* left = (int*)calloc((size_t)(n + 1) * BITS, sizeof(int));
    int* right = (int*)calloc((size_t)(n + 2) * BITS, sizeof(int));

    int* leftOcc = (int*)calloc(n + 1, sizeof(int));
    int* leftIdx = (int*)calloc(maxi + 1, sizeof(int));

    if (!left || !right || !leftOcc || !leftIdx) {
        free(left);
        free(right);
        free(leftOcc);
        free(leftIdx);
        return 0;
    }

    for (int b = 0; b < BITS; b++) {
        right[(n + 1) * BITS + b] = n + 1;
    }

    for (int i = 1; i <= n; i++) {
        int x = nums[i - 1];

        leftOcc[i] = leftIdx[x];
        leftIdx[x] = i;

        for (int b = 0; b < BITS; b++) {
            if (((x >> b) & 1) == 0) {
                left[i * BITS + b] = i;
            } else {
                left[i * BITS + b] = left[(i - 1) * BITS + b];
            }
        }
    }

    for (int i = n; i >= 1; i--) {
        int x = nums[i - 1];

        for (int b = 0; b < BITS; b++) {
            if (((x >> b) & 1) == 0) {
                right[i * BITS + b] = i;
            } else {
                right[i * BITS + b] = right[(i + 1) * BITS + b];
            }
        }
    }

    long long ans = 0;

    for (int i = 1; i <= n; i++) {
        int L = leftOcc[i];
        int R = n + 1;

        for (int b = 0; b < BITS; b++) {
            if (((nums[i - 1] >> b) & 1) == 0) {
                continue;
            }

            if (left[i * BITS + b] > L) {
                L = left[i * BITS + b];
            }

            if (right[i * BITS + b] < R) {
                R = right[i * BITS + b];
            }
        }

        ans += (long long)(R - i) * (i - L);
    }

    free(left);
    free(right);
    free(leftOcc);
    free(leftIdx);

    return ans;
}