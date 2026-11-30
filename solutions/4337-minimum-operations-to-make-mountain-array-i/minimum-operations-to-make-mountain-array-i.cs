using System;

public class Solution {
    public int MinOperations(int[] nums) {
        int n = nums.Length;
        if (n < 3) return -1;

        int maxNum = nums[0];
        for (int i = 1; i < n; ++i) {
            if (nums[i] > maxNum) maxNum = nums[i];
        }
        int maxV = maxNum + n;
        const long Inf = 4_000_000_000_000_000_000L;

        long[,] L = new long[n, maxV + 1];
        long[,] R = new long[n, maxV + 1];

        for (int i = 0; i < n; ++i) {
            for (int v = 0; v <= maxV; ++v) {
                L[i, v] = Inf;
                R[i, v] = Inf;
            }
        }

        for (int v = 1; v <= maxV; ++v) {
            L[0, v] = Math.Abs((long)v - (long)nums[0]);
        }
        for (int i = 1; i < n; ++i) {
            long prefMin = Inf;
            for (int v = 1; v <= maxV; ++v) {
                if (prefMin < Inf) {
                    L[i, v] = Math.Abs((long)v - (long)nums[i]) + prefMin;
                }
                if (L[i - 1, v] < prefMin) {
                    prefMin = L[i - 1, v];
                }
            }
        }

        for (int v = 1; v <= maxV; ++v) {
            R[n - 1, v] = Math.Abs((long)v - (long)nums[n - 1]);
        }
        for (int i = n - 2; i >= 0; --i) {
            long prefMin = Inf;
            for (int v = 1; v <= maxV; ++v) {
                if (prefMin < Inf) {
                    R[i, v] = Math.Abs((long)v - (long)nums[i]) + prefMin;
                }
                if (R[i + 1, v] < prefMin) {
                    prefMin = R[i + 1, v];
                }
            }
        }

        long ans = Inf;
        for (int p = 1; p < n - 1; ++p) {
            for (int v = 1; v <= maxV; ++v) {
                if (L[p, v] < Inf && R[p, v] < Inf) {
                    long total = L[p, v] + R[p, v] - Math.Abs((long)v - (long)nums[p]);
                    if (total < ans) {
                        ans = total;
                    }
                }
            }
        }

        return ans >= Inf ? -1 : (int)ans;
    }
}