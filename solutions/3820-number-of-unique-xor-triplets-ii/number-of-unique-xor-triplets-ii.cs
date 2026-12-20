public class Solution {
    public int UniqueXorTriplets(int[] nums) {
        int n = nums.Length;
        int m = 0;
        foreach (int v in nums) {
            m = Math.Max(m, v);
        }
        int u = 1;
        while (u <= m) {
            u <<= 1;
        }
        bool[] s = new bool[u];
        for (int i = 0; i < n; i++) {
            for (int j = i; j < n; j++) {
                s[nums[i] ^ nums[j]] = true;
            }
        }
        bool[] t = new bool[u];
        for (int x = 0; x < u; x++) {
            if (!s[x]) {
                continue;
            }
            foreach (int v in nums) {
                t[x ^ v] = true;
            }
        }
        int ans = 0;
        foreach (bool b in t) {
            if (b) {
                ans++;
            }
        }
        return ans;
    }
}