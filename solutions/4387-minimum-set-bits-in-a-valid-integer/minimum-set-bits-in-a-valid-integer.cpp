class Solution {
public:
    int minSetBits(vector<int>& nums, int k) {
        int n = nums.size();
        vector<vector<int>>pre(n+1, vector<int>(18));

        vector<int>and_cnt(1<<18);

        for(int i=1;i<=n;i++) {
            int cur = 0;
            for(int j=0;j<18;j++) {
                if(nums[i-1]&(1<<j)) pre[i][j]++;
                pre[i][j] += pre[i-1][j];

                if(i >= k and pre[i][j] - pre[i-k][j] == k) {
                    cur |= 1<<j;
                } 
            }

            if(i < k) continue;

            if(cur == 0) {
                return -1;
            }

            and_cnt[cur]++;
        }

        vector<int>dp(1<<18);
        for(int mask=0;mask<(1<<18);mask++) {
            dp[mask] = and_cnt[mask];
        }
        
        for(int i=0;i<18;i++) {
            for(int mask=0;mask<(1<<18);mask++) {
                if(mask&(1<<i)) {
                    dp[mask] += dp[mask^(1<<i)];
                }
            }
        }

        int ans = 18;
        for(int mask=0;mask<(1<<18);mask++) {
            if(dp[mask^((1<<18)-1)] == 0) {
                ans = min(ans, __builtin_popcount(mask));
            }
        }

        return ans;
    }
};