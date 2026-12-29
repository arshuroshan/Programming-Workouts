class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        vector<int> need(n, 0);
        for (const auto& e : edges) {
            need[e[1]] |= (1 << e[0]);
        }

        int total = 1 << n;
        vector<long long> dp(total, -1);
        dp[0] = 0;

        for (int mask = 0; mask < total; ++mask) {
            if (dp[mask] == -1) continue;
            int pos = __builtin_popcount(mask) + 1;
            for (int u = 0; u < n; ++u) {
                if (!(mask & (1 << u)) && ((mask & need[u]) == need[u])) {
                    int nmask = mask | (1 << u);
                    long long val = dp[mask] + 1LL * pos * score[u];
                    if (val > dp[nmask]) {
                        dp[nmask] = val;
                    }
                }
            }
        }

        return static_cast<int>(dp[total - 1]);
    }
};