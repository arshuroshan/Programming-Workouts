
class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();
        int cheapest = INT_MAX;

        vector<int> dp(budget + 1, 0);

        for (int i = 0; i < n; ++i) {
            int cost = items[i][1];
            int gain = 1;

            cheapest = min(cheapest, cost);

            for (int j = 0; j < n; ++j) {
                if (i != j && items[j][0] % items[i][0] == 0) {
                    ++gain;
                }
            }

            for (int b = budget; b >= cost; --b) {
                dp[b] = max(dp[b], dp[b - cost] + gain);
            }
        }

        int answer = 0;

        for (int b = 0; b <= budget; ++b) {
            answer = max(answer, dp[b] + (budget - b) / cheapest);
        }

        return answer;
    }
};
