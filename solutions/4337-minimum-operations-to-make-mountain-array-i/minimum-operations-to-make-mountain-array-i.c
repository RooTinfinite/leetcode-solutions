static long long ll_abs(long long x) {
    return x < 0 ? -x : x;
}

int minOperations(int* nums, int numsSize) {
    int n = numsSize;
    if (n < 3) return -1;

    int max_num = nums[0];
    for (int i = 1; i < n; ++i) {
        if (nums[i] > max_num) max_num = nums[i];
    }
    int max_v = max_num + n;
    const long long INF = (long long)4e18;

    long long* L = (long long*)malloc((size_t)n * (size_t)(max_v + 1) * sizeof(long long));
    long long* R = (long long*)malloc((size_t)n * (size_t)(max_v + 1) * sizeof(long long));

    for (int i = 0; i < n; ++i) {
        for (int v = 0; v <= max_v; ++v) {
            L[(size_t)i * (size_t)(max_v + 1) + (size_t)v] = INF;
            R[(size_t)i * (size_t)(max_v + 1) + (size_t)v] = INF;
        }
    }

    for (int v = 1; v <= max_v; ++v) {
        L[(size_t)0 * (size_t)(max_v + 1) + (size_t)v] = ll_abs((long long)v - (long long)nums[0]);
    }
    for (int i = 1; i < n; ++i) {
        long long pref_min = INF;
        for (int v = 1; v <= max_v; ++v) {
            if (pref_min < INF) {
                L[(size_t)i * (size_t)(max_v + 1) + (size_t)v] =
                    ll_abs((long long)v - (long long)nums[i]) + pref_min;
            }
            long long prev_v = L[(size_t)(i - 1) * (size_t)(max_v + 1) + (size_t)v];
            if (prev_v < pref_min) {
                pref_min = prev_v;
            }
        }
    }

    for (int v = 1; v <= max_v; ++v) {
        R[(size_t)(n - 1) * (size_t)(max_v + 1) + (size_t)v] = ll_abs((long long)v - (long long)nums[n - 1]);
    }
    for (int i = n - 2; i >= 0; --i) {
        long long pref_min = INF;
        for (int v = 1; v <= max_v; ++v) {
            if (pref_min < INF) {
                R[(size_t)i * (size_t)(max_v + 1) + (size_t)v] =
                    ll_abs((long long)v - (long long)nums[i]) + pref_min;
            }
            long long next_v = R[(size_t)(i + 1) * (size_t)(max_v + 1) + (size_t)v];
            if (next_v < pref_min) {
                pref_min = next_v;
            }
        }
    }

    long long ans = INF;
    for (int p = 1; p < n - 1; ++p) {
        for (int v = 1; v <= max_v; ++v) {
            long long lv = L[(size_t)p * (size_t)(max_v + 1) + (size_t)v];
            long long rv = R[(size_t)p * (size_t)(max_v + 1) + (size_t)v];
            if (lv < INF && rv < INF) {
                long long total = lv + rv - ll_abs((long long)v - (long long)nums[p]);
                if (total < ans) {
                    ans = total;
                }
            }
        }
    }

    free(L);
    free(R);
    return ans >= INF ? -1 : (int)ans;
}