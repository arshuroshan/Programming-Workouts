
class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = nums.size();

        vector<long long> sumNums(n + 1, 0);
        vector<long long> sumCost(n + 1, 0);

        for (int i = 0; i < n; i++) {
            sumNums[i + 1] = sumNums[i] + nums[i];
            sumCost[i + 1] = sumCost[i] + cost[i];
        }

        vector<long long> dp(n + 1, LLONG_MAX);
        dp[n] = 0;

        for (int i = n - 1; i >= 0; i--) {
            long long extra = 1LL * k * (sumCost[n] - sumCost[i]);

            for (int j = i; j < n; j++) {
                long long segmentCost =
                    sumNums[j + 1] * (sumCost[j + 1] - sumCost[i]);

                dp[i] = min(dp[i],
                            segmentCost + extra + dp[j + 1]);
            }
        }

        return dp[0];
    }
};
